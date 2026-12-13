#!/usr/bin/env python3
# Copyright (c) 2026 Huawei Device Co., Ltd.
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

import re
import subprocess
import sys
import unittest
from pathlib import Path


ROOT = Path(__file__).resolve().parents[4]
ENGINE = ROOT / "frameworks/bridge/declarative_frontend/engine/jsi/jsi_declarative_engine.cpp"
NATIVE_MOCK = (
    ROOT / "frameworks/bridge/declarative_frontend/engine/jsi/nativeModule/"
    "arkts_native_api_impl_bridge.cpp"
)


class WearablePreloadGuardTest(unittest.TestCase):
    @staticmethod
    def _body(source, opening):
        depth = 0
        for index in range(opening, len(source)):
            if source[index] == "{":
                depth += 1
            elif source[index] == "}":
                depth -= 1
                if depth == 0:
                    return source[opening + 1:index]
        raise AssertionError("unmatched function body")

    def test_preload_helper_returns_only_wearable_result(self):
        source = ENGINE.read_text(encoding="utf-8")
        signature = re.search(r"inline\s+(bool|void)\s+PreloadComponentMocks\s*\(", source)
        self.assertIsNotNone(signature, "PreloadComponentMocks definition not found")
        self.assertEqual(signature.group(1), "bool", "preload result must be returned")
        start = source.index("PreloadComponentMocks(", signature.start())
        brace = source.index("{", start)
        body = self._body(source, brace)
        self.assertIn("PreloadArkComponentMock(runtime)", body)
        self.assertIn("#ifdef ARKUI_WEARABLE", body)
        self.assertIn("return PreloadArkWearableComponentMock(runtime);", body)
        self.assertRegex(body, r"#else\s+return true;", "non-Wearable must preserve prior flow")

    def test_init_js_object_keeps_resource_tail_after_preload_failure(self):
        source = ENGINE.read_text(encoding="utf-8")
        header = ENGINE.with_suffix(".h").read_text(encoding="utf-8")
        self.assertRegex(header, r"void\s+InitAceModule\(\);")
        self.assertRegex(header, r"void\s+InitDynamicModuleForSharedRuntime\(\);")
        definition = re.search(r"void\s+JsiDeclarativeEngineInstance::InitAceModule\(\)", source)
        self.assertIsNotNone(definition, "InitAceModule keeps the master signature")
        ace_body = self._body(source, source.index("{", definition.end()))
        self.assertNotIn("return false;", ace_body)
        self.assertRegex(
            ace_body,
            r"if\s*\(\s*!\s*PreloadComponentMocks\(runtime_\)\s*\)\s*\{[^}]*\}\s*else\s*\{\s*"
            r"PreloadArkDynamicComponent\(runtime_\);",
            "a failed mock preload must only skip the dynamic component preload",
        )
        self.assertIn("PreloadUIContent(runtime_);", ace_body)

        outer = re.search(r"void\s+JsiDeclarativeEngineInstance::InitJsObject\(\)", source)
        self.assertIsNotNone(outer)
        outer_body = self._body(source, source.index("{", outer.end()))
        self.assertNotRegex(outer_body, r"!\s*InitAceModule\(\)", "InitJsObject must not exit on preload failure")
        self.assertNotRegex(
            outer_body,
            r"!\s*InitDynamicModuleForSharedRuntime\(\)",
            "InitJsObject must not exit on shared-runtime preload failure",
        )
        self.assertIn("InitAceModule();", outer_body)
        self.assertIn("InitDynamicModuleForSharedRuntime();", outer_body)
        tail = outer_body.index("currentConfigResourceData_ = JsonUtil::CreateArray(true);")
        self.assertNotIn("return;", outer_body[:tail], "the resource tail must always run")
        self.assertIn("LoadResourceConfiguration(", outer_body[tail:])
        self.assertIn("isEngineInstanceInitialized_ = true", outer_body[tail:])

    def test_all_four_callers_log_and_skip_dynamic_preload(self):
        source = ENGINE.read_text(encoding="utf-8")
        calls = list(re.finditer(r"PreloadComponentMocks\s*\(", source))
        self.assertEqual(len(calls), 5, "expected one definition and four callers")
        guarded = list(re.finditer(r"if\s*\(\s*!\s*PreloadComponentMocks\s*\(", source))
        self.assertEqual(len(guarded), 4, "every caller must check the Wearable preload result")
        for call in guarded:
            body = self._body(source, source.index("{", call.end()))
            self.assertIn("LOGE(", body, "failure must be diagnosable")
            self.assertIn("arkWearableComponentMock", body)
            self.assertNotIn("PreloadArkDynamicComponent", body, "dynamic preload must not run on failure")
        for signature in (
            "void JsiDeclarativeEngineInstance::PreloadAceModule(void* runtime)",
            "void JsiDeclarativeEngineInstance::PreloadAceModuleForCustomRuntime(void* runtime)",
        ):
            start = source.index(signature)
            body = self._body(source, source.index("{", start))
            self.assertIn("globalRuntime_ = nullptr", body, "entry points keep their cleanup path")
            self.assertIn("return;", body)
        self._assert_dynamic_blocked(source, guarded)

    def test_dynamic_inside_failure_body_is_rejected(self):
        source = ENGINE.read_text(encoding="utf-8")
        guarded = list(re.finditer(r"if\s*\(\s*!\s*PreloadComponentMocks\s*\(", source))
        opening = source.index("{", guarded[0].end())
        body = self._body(source, opening)
        return_statement = re.search(r"\breturn(?:\s+false)?\s*;", body)
        self.assertIsNotNone(return_statement)
        insert_at = opening + 1 + return_statement.start()
        mutated = source[:insert_at] + "PreloadArkDynamicComponent(runtime_);\n" + source[insert_at:]
        mutated_guarded = list(re.finditer(r"if\s*\(\s*!\s*PreloadComponentMocks\s*\(", mutated))
        with self.assertRaisesRegex(AssertionError, "inside the failure body"):
            self._assert_dynamic_blocked(mutated, mutated_guarded)

    def test_shared_runtime_marks_preloaded_only_after_success(self):
        source = ENGINE.read_text(encoding="utf-8")
        definition = re.search(r"void\s+JsiDeclarativeEngineInstance::InitDynamicModuleForSharedRuntime\(\)", source)
        self.assertIsNotNone(definition)
        opening = source.index("{", definition.end())
        body = self._body(source, opening)
        guard = re.search(r"if\s*\(\s*!\s*PreloadComponentMocks\s*\(", body)
        self.assertIsNotNone(guard)
        self.assertNotIn("isDynamicModulePreloaded_ = true", body[:guard.start()])
        failure_body = self._body(body, body.index("{", guard.end()))
        self.assertNotIn("isDynamicModulePreloaded_ = true", failure_body)
        self.assertIn("return;", failure_body)
        dynamic = body.index("PreloadArkDynamicComponent(runtime_);", guard.end())
        assignment = body.index("isDynamicModulePreloaded_ = true;", dynamic)
        self.assertLess(dynamic, assignment)

    def test_wearable_bootstrap_is_actually_evaluated(self):
        source = ENGINE.read_text(encoding="utf-8")
        definition = re.search(r"inline\s+bool\s+PreloadArkWearableComponentMock\s*\(", source)
        self.assertIsNotNone(definition)
        body = self._body(source, source.index("{", definition.end()))
        self.assertIn("runtime->EvaluateJsCode(", body)
        self.assertIn("_binary_arkWearableComponentMock_abc_start", body)
        self.assertIn("_binary_arkWearableComponentMock_abc_end", body)

    def test_native_discard_uses_finish_without_mounting(self):
        source = NATIVE_MOCK.read_text(encoding="utf-8")
        start = source.index("ArkUINativeModule::DiscardWearableMock(")
        body = self._body(source, source.index("{", start))
        self.assertIn("viewStack->Finish()", body)
        self.assertNotIn("viewStack->Pop(", body)

    def test_build_entry_rejects_missing_node(self):
        tool = ROOT / "build/tools/build_wearable_component_mock.py"
        result = subprocess.run(
            [
                sys.executable,
                "-I",
                str(tool),
                "--node-home",
                str(ROOT / "out/nonexistent-node"),
                "--node-modules",
                "unused",
                "--generator-dir",
                "unused",
                "--component-manifest",
                "unused",
                "--output",
                "unused",
                "--depfile",
                "unused",
                "--source-root",
                "unused",
                "--work-dir",
                "unused",
            ],
            capture_output=True,
            text=True,
            check=False,
        )
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("Node.js is required", result.stderr)

    def test_build_entry_rejects_invalid_arguments(self):
        tool = ROOT / "build/tools/build_wearable_component_mock.py"
        result = subprocess.run(
            [sys.executable, "-I", str(tool), "--unknown"],
            capture_output=True,
            text=True,
            check=False,
        )
        self.assertNotEqual(result.returncode, 0)
        self.assertIn("required", result.stderr)

    def _assert_dynamic_blocked(self, source, guarded):
        for index, call in enumerate(guarded):
            opening = source.index("{", call.end())
            body = self._body(source, opening)
            self.assertNotIn(
                "PreloadArkDynamicComponent", body, "dynamic preload inside the failure body"
            )
            closing = opening + len(body) + 1
            next_dynamic = source.index("PreloadArkDynamicComponent", closing)
            if index + 1 < len(guarded):
                self.assertLess(
                    next_dynamic,
                    guarded[index + 1].start(),
                    "dynamic preload must belong to the current caller",
                )
            previous_ark_component = source.rfind("PreloadArkComponent", 0, call.start())
            self.assertNotEqual(previous_ark_component, -1)
            self.assertEqual(
                source.find("PreloadArkDynamicComponent", previous_ark_component, call.start()),
                -1,
                "dynamic preload must not run before the guard",
            )


if __name__ == "__main__":
    unittest.main()
