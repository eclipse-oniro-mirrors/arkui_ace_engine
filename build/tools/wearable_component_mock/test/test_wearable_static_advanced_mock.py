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

import importlib.util
import json
import os
import re
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock as unittest_mock


ROOT = Path(__file__).resolve().parents[4]
MANIFEST = ROOT / "build" / "tools" / "wearable_component_mock" / "components.json"
MOCK_DIR = ROOT / "out" / "host_checks" / "wearable_static_mock" / "generated"
SCRIPT = ROOT / "build" / "tools" / "wearable_static_component_mock.py"
SPEC = importlib.util.spec_from_file_location("wearable_static_component_mock", SCRIPT)
MOCK = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(MOCK)
ADVANCED_MOCK_MODULES = MOCK.load_advanced_mock_modules()
OHOS_ROOT = Path(os.environ.get("OHOS_ROOT", ROOT.parents[2]))
NODE_HOME = Path(os.environ.get(
    "WEARABLE_TEST_NODE_HOME", OHOS_ROOT / "prebuilts/build-tools/common/nodejs/current"))
NODE = NODE_HOME / "bin" / "node"
NODE_MODULES = OHOS_ROOT / "prebuilts/build-tools/common/js-framework/node_modules"
GENERATOR_DIR = ROOT / "build/tools/wearable_component_mock"
GENERATOR_BUILD = ROOT / "build/tools/build_wearable_component_mock.py"


def manifest_modules():
    entries = json.loads(MANIFEST.read_text(encoding="utf-8"))
    return [
        Path(entry["path"]).name.removesuffix(".d.ets") + ".ets"
        for entry in entries
        if "output" in entry
    ]


def without_comments(text):
    text = re.sub(r"/\*.*?\*/", "", text, flags=re.S)
    return re.sub(r"//[^\n]*", "", text)


def exported_names(text):
    text = without_comments(text)
    names = set(re.findall(
        r"\bexport\s+(?:declare\s+)?(?:abstract\s+)?"
        r"(?:class|interface|enum|type|function|struct|const)\s+([A-Za-z_$][\w$]*)",
        text,
    ))
    for group in re.findall(r"\bexport\s*\{([^}]+)\}", text, flags=re.S):
        for item in group.split(","):
            item = item.strip()
            if not item:
                continue
            names.add(re.split(r"\s+as\s+", item)[-1].strip())
    return names


def declared_names(text):
    text = without_comments(text)
    names = set(re.findall(
        r"\b(?:export\s+)?(?:declare\s+)?(?:abstract\s+)?(?:class|struct|function|interface|enum)\s+"
        r"([A-Za-z_$][\w$]*)",
        text,
    ))
    for group in re.findall(r"\bexport\s*\{([^}]+)\}", text, flags=re.S):
        for item in group.split(","):
            item = item.strip()
            if item:
                names.add(re.split(r"\s+as\s+", item)[-1].strip())
    return names


def component_decorators(text):
    return dict(re.findall(
        r"(@ComponentV2|@Component)\s+(?:export\s+)?(?:declare\s+)?struct\s+([A-Za-z_$][\w$]*)",
        without_comments(text),
    ))


def matching_delimiter(text, opening, left, right):
    depth = 0
    for index in range(opening, len(text)):
        if text[index] == left:
            depth += 1
        elif text[index] == right:
            depth -= 1
            if depth == 0:
                return index
    raise AssertionError(f"Unmatched {left}{right}")


def split_parameters(text):
    parts = []
    start = 0
    depths = {"(": 0, "[": 0, "{": 0, "<": 0}
    pairs = {")": "(", "]": "[", "}": "{", ">": "<"}
    for index, char in enumerate(text):
        if char in depths:
            depths[char] += 1
        elif char in pairs:
            depths[pairs[char]] -= 1
        elif char == "," and all(depth == 0 for depth in depths.values()):
            parts.append(text[start:index])
            start = index + 1
    if text.strip() or parts:
        parts.append(text[start:])
    return parts


def normalize_parameter(parameter):
    parameter = re.sub(r"@[A-Za-z_$][\w$]*(?:\([^)]*\))?", "", parameter)
    parameter = re.split(r"(?<![=!<>])=(?!=)", parameter, maxsplit=1)[0]
    return re.sub(r"\s+", " ", parameter).strip()


def public_method_signatures(body):
    members = set()
    methods = re.finditer(
        r"(?m)^[ \t]*(?P<prefix>(?:(?:public|private|protected|static|default|get|set|async)\s+)*)"
        r"(?P<name>constructor|[A-Za-z_$][\w$]*)\s*\(",
        body,
    )
    for method in methods:
        prefix = method.group("prefix")
        name = method.group("name")
        if "private" in prefix.split() or name in {"build", "super", "for", "if", "while", "switch", "catch", "return"}:
            continue
        parameters_open = method.end() - 1
        parameters_close = matching_delimiter(body, parameters_open, "(", ")")
        parameters = split_parameters(body[parameters_open + 1:parameters_close])
        normalized = [normalize_parameter(parameter) for parameter in parameters]
        normalized = [parameter for parameter in normalized if parameter]
        tail = body[parameters_close + 1:]
        returns = re.match(r"\s*:\s*([^;{]+)", tail, flags=re.S)
        return_type = re.sub(r"\s+", " ", returns.group(1)).strip() if returns else ""
        modifiers = " ".join(
            item for item in prefix.split() if item not in {"public"}
        )
        members.add(f"{name}({','.join(normalized)}):{return_type}:{modifiers}")
    return members


def member_depths(body):
    depths = [0] * len(body)
    paren_depths = [0] * len(body)
    depth = 0
    paren_depth = 0
    for index, char in enumerate(body):
        depths[index] = depth
        paren_depths[index] = paren_depth
        if char == "{":
            depth += 1
        elif char == "}":
            depth -= 1
        if char == "(":
            paren_depth += 1
        elif char == ")":
            paren_depth -= 1
    return depths, paren_depths


def public_field_signatures(body):
    members = set()
    depths, paren_depths = member_depths(body)
    field_pattern = re.compile(
        r"(?m)^[ \t]*(?P<prefix>(?:(?:@[A-Za-z_$][\w$]*(?:\([^)]*\))?|public|private|"
        r"protected|static|readonly|default)\s+)*)"
        r"(?P<name>[A-Za-z_$][\w$]*)\s*(?P<optional>\?)?\s*:\s*"
        r"(?P<type>(?:[^=;\n]|=(?=[>]))+?)(?:\s*=(?![>])[^\n]*)?;?(?=\n|$)"
    )
    multiline_field_pattern = re.compile(
        r"\s*(?P<prefix>(?:(?:@[A-Za-z_$][\w$]*(?:\([^)]*\))?|public|private|protected|static|readonly|default)\s+)*)"
        r"(?P<name>[A-Za-z_$][\w$]*)\s*(?P<optional>\?)?\s*:\s*"
        r"(?P<type>(?:[^=;]|=(?=[>]))+?)(?:\s*=(?![>]).*?)?;?\s*",
        flags=re.S,
    )
    skip_until = 0
    for match in field_pattern.finditer(body):
        if match.start() < skip_until:
            continue
        if match.group(0).count("(") > match.group(0).count(")"):
            semicolon = body.find(";", match.end())
            if semicolon != -1:
                extended = body[match.start():semicolon + 1]
                match = multiline_field_pattern.fullmatch(extended)
                skip_until = semicolon + 1
        if (not match or depths[match.start()] != 0 or paren_depths[match.start()] != 0 or
                "private" in match.group("prefix").split()):
            continue
        prefix = re.sub(r"\s+", " ", match.group("prefix")).strip()
        field_type = re.sub(r"\s+", " ", match.group("type")).strip().replace('"', "'")
        members.add(f"field {match.group('name')}{match.group('optional') or ''}:{field_type}:{prefix}")
    return members


def public_member_signatures(text):
    text = without_comments(text)
    result = {}
    exported = exported_names(text)
    containers = re.finditer(
        r"\b(?:export\s+)?(?:declare\s+)?(?:abstract\s+)?(class|struct|interface)\s+"
        r"([A-Za-z_$][\w$]*)[^;{]*\{",
        text,
    )
    for container in containers:
        owner = container.group(2)
        if owner not in exported:
            continue
        opening = container.end() - 1
        closing = matching_delimiter(text, opening, "{", "}")
        body = text[opening + 1:closing]
        members = public_method_signatures(body)
        members.update(public_field_signatures(body))
        result[owner] = members
    return result


def normalize_declaration(text):
    return re.sub(r"\s+", " ", text).strip().replace('"', "'")


def public_function_signatures(text):
    text = without_comments(text)
    result = {}
    pattern = re.compile(r"\bexport\s+(?:declare\s+)?function\s+([A-Za-z_$][\w$]*)\s*\(")
    for match in pattern.finditer(text):
        name = match.group(1)
        opening = match.end() - 1
        closing = matching_delimiter(text, opening, "(", ")")
        parameters = [
            normalize_parameter(parameter)
            for parameter in split_parameters(text[opening + 1:closing])
        ]
        parameters = [parameter for parameter in parameters if parameter]
        tail = text[closing + 1:]
        returns = re.match(r"\s*:\s*([^;{]+)", tail, flags=re.S)
        return_type = normalize_declaration(returns.group(1)) if returns else ""
        result.setdefault(name, []).append(f"({','.join(parameters)}):{return_type}")
    return {name: sorted(values) for name, values in result.items()}


def public_container_headers(text):
    text = without_comments(text)
    exported = exported_names(text)
    result = {}
    pattern = re.compile(
        r"\b(?:export\s+)?(?:declare\s+)?(?:abstract\s+)?(class|struct|interface)\s+"
        r"([A-Za-z_$][\w$]*)[^;{]*\{"
    )
    for match in pattern.finditer(text):
        name = match.group(2)
        if name not in exported:
            continue
        header = normalize_declaration(text[match.start():match.end() - 1])
        header = re.sub(r"^export\s+", "", header)
        header = re.sub(r"^declare\s+", "", header)
        result[name] = header
    return result


def public_type_aliases(text):
    text = without_comments(text)
    exported = exported_names(text)
    result = {}
    for match in re.finditer(r"\b(?:export\s+)?type\s+([A-Za-z_$][\w$]*)(\s*<[^=]+>)?\s*=", text):
        name = match.group(1)
        if name not in exported:
            continue
        end = text.find(";", match.end())
        if end == -1:
            raise AssertionError(f"Type alias {name} has no semicolon")
        generic = normalize_declaration(match.group(2) or "")
        result[name] = generic + "=" + normalize_declaration(text[match.end():end])
    return result


def public_enum_members(text):
    text = without_comments(text)
    exported = exported_names(text)
    result = {}
    for match in re.finditer(r"\b(?:export\s+)?enum\s+([A-Za-z_$][\w$]*)[^;{]*\{", text):
        name = match.group(1)
        if name not in exported:
            continue
        opening = match.end() - 1
        closing = matching_delimiter(text, opening, "{", "}")
        members = [
            normalize_declaration(member)
            for member in split_parameters(text[opening + 1:closing])
            if normalize_declaration(member)
        ]
        result[name] = members
    return result


def public_declaration_surface(text):
    return {
        "members": public_member_signatures(text),
        "functions": public_function_signatures(text),
        "headers": public_container_headers(text),
        "aliases": public_type_aliases(text),
        "enums": public_enum_members(text),
    }


def assert_invalid_manifest_entries(test_case, temp_dir):
    for invalid in [None, {}, {"path": 1}, {"path": "module.d.ets", "output": 1}]:
        entry_path = Path(temp_dir) / "invalid-entry.json"
        entry_path.write_text(json.dumps([invalid]), encoding="utf-8")
        with test_case.subTest(invalid=invalid):
            with test_case.assertRaisesRegex(ValueError, "index 0|path|output"):
                MOCK.load_advanced_mock_modules(entry_path)


class WearableStaticAdvancedMockTest(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        global MOCK_DIR
        cls.generation_temp = tempfile.TemporaryDirectory()
        work = Path(cls.generation_temp.name) / "generator"
        output = Path(cls.generation_temp.name) / "generated"
        depfile = Path(cls.generation_temp.name) / "generated.d"
        result = subprocess.run(
            [
                sys.executable, "-I", str(GENERATOR_BUILD),
                "--node-home", str(NODE_HOME),
                "--node-modules", str(NODE_MODULES),
                "--generator-dir", str(GENERATOR_DIR),
                "--component-manifest", str(MANIFEST),
                "--output-dir", str(output),
                "--depfile", str(depfile),
                "--source-root", str(OHOS_ROOT),
                "--work-dir", str(work),
                "--entry", "static-main.js",
            ],
            capture_output=True,
            text=True,
            check=False,
        )
        if result.returncode != 0:
            raise AssertionError(f"Static generator setup failed:\n{result.stdout}\n{result.stderr}")
        MOCK_DIR = output
        cls.generator_entry = work / "dist" / "static-main.js"

    @classmethod
    def tearDownClass(cls):
        cls.generation_temp.cleanup()

    @classmethod
    def run_static_generator(cls, output_dir, manifest=MANIFEST):
        return subprocess.run(
            [
                str(NODE), str(cls.generator_entry),
                "--component-manifest", str(manifest),
                "--source-root", str(OHOS_ROOT),
                "--output-dir", str(output_dir),
            ],
            capture_output=True,
            text=True,
            check=False,
        )

    def test_manifest_drives_exactly_32_existing_facades(self):
        expected = manifest_modules()
        self.assertEqual(len(expected), 32)
        self.assertEqual(len(set(expected)), 32)
        self.assertEqual(sorted(ADVANCED_MOCK_MODULES), sorted(expected))
        actual = sorted(path.name for path in MOCK_DIR.glob("@ohos.arkui.advanced.*.ets"))
        self.assertEqual(actual, sorted(expected))

    def test_generator_is_deterministic_and_rejects_invalid_inputs(self):
        with tempfile.TemporaryDirectory() as temp_dir:
            root = Path(temp_dir)
            output_a = root / "out-a"
            output_b = root / "out-b"
            result_a = self.run_static_generator(output_a)
            result_b = self.run_static_generator(output_b)
            self.assertEqual(result_a.returncode, 0, result_a.stdout + result_a.stderr)
            self.assertEqual(result_b.returncode, 0, result_b.stdout + result_b.stderr)
            names_a = sorted(path.name for path in output_a.iterdir())
            self.assertEqual(names_a, sorted(path.name for path in output_b.iterdir()))
            for name in names_a:
                self.assertEqual((output_a / name).read_bytes(), (output_b / name).read_bytes())

            advanced = [entry for entry in json.loads(MANIFEST.read_text()) if "output" in entry]
            missing_entries = [dict(entry) for entry in advanced]
            missing_entries[0]["path"] = "//interface/sdk-js/api/Missing.d.ets"
            invalid_manifests = {
                "missing": missing_entries,
                "duplicate": [advanced[0], advanced[0]],
            }
            for kind, entries in invalid_manifests.items():
                with self.subTest(kind=kind):
                    manifest = root / f"{kind}.json"
                    manifest.write_text(json.dumps(entries), encoding="utf-8")
                    result = self.run_static_generator(root / f"out-{kind}", manifest)
                    self.assertNotEqual(result.returncode, 0)
                    diagnostic = (result.stdout + result.stderr).lower()
                    self.assertIn(kind if kind == "missing" else "duplicate", diagnostic)

    def test_public_exports_and_component_decorators_match_declarations(self):
        declaration_root = OHOS_ROOT / "interface" / "sdk-js" / "api"
        for module in manifest_modules():
            with self.subTest(module=module):
                declaration = declaration_root / (module.removesuffix(".ets") + ".static.d.ets")
                facade = MOCK_DIR / module
                self.assertTrue(declaration.is_file(), declaration)
                self.assertTrue(facade.is_file(), facade)
                declaration_text = declaration.read_text(encoding="utf-8")
                facade_text = facade.read_text(encoding="utf-8")
                self.assertEqual(exported_names(facade_text), exported_names(declaration_text))
                self.assertEqual(component_decorators(facade_text), component_decorators(declaration_text))
                self.assertEqual(public_declaration_surface(facade_text), public_declaration_surface(declaration_text))
                if module in {
                    "@ohos.arkui.advanced.Chip.ets", "@ohos.arkui.advanced.Popup.ets",
                    "@ohos.arkui.advanced.PopupV2.ets", "@ohos.arkui.advanced.SelectionMenu.ets",
                }:
                    component_name = module.removesuffix(".ets").split(".")[-1]
                    self.assertIn(component_name, public_function_signatures(declaration_text))

    def test_signature_mutation_is_detected(self):
        declaration_root = OHOS_ROOT / "interface" / "sdk-js" / "api"
        module = "@ohos.arkui.advanced.TreeViewV2.ets"
        declaration = (declaration_root / "@ohos.arkui.advanced.TreeViewV2.static.d.ets").read_text(encoding="utf-8")
        facade = (MOCK_DIR / module).read_text(encoding="utf-8")
        mutated = facade.replace("refreshNode(parentId: int", "refreshNode(parentId: string", 1)
        self.assertNotEqual(mutated, facade)
        self.assertNotEqual(public_member_signatures(mutated), public_member_signatures(declaration))

    def test_export_list_container_mutation_is_detected(self):
        declaration_root = OHOS_ROOT / "interface" / "sdk-js" / "api"
        declaration = (declaration_root / "@ohos.arkui.advanced.SegmentButton.static.d.ets").read_text(encoding="utf-8")
        facade = (MOCK_DIR / "@ohos.arkui.advanced.SegmentButton.ets").read_text(encoding="utf-8")
        self.assertIn("SegmentButtonOptions", public_member_signatures(declaration))
        self.assertIn("SegmentButtonOptions", public_member_signatures(facade))
        mutated = facade.replace("buttons: SegmentButtonItemOptionsArray;", "buttons: string;", 1)
        self.assertNotEqual(mutated, facade)
        self.assertNotEqual(public_member_signatures(mutated), public_member_signatures(declaration))
        self.assertIn("ItemRestriction", public_type_aliases(declaration))
        self.assertIn("ItemRestriction", public_type_aliases(facade))
        mutated_alias = facade.replace("type ItemRestriction<T> = Array<T>;", "type ItemRestriction<T> = string;", 1)
        self.assertNotEqual(mutated_alias, facade)
        self.assertNotEqual(public_declaration_surface(mutated_alias), public_declaration_surface(declaration))

    def test_public_builder_signature_mutation_is_detected(self):
        declaration_root = OHOS_ROOT / "interface" / "sdk-js" / "api"
        declaration = (declaration_root / "@ohos.arkui.advanced.Popup.static.d.ets").read_text(encoding="utf-8")
        facade = (MOCK_DIR / "@ohos.arkui.advanced.Popup.ets").read_text(encoding="utf-8")
        self.assertIn("Popup", public_function_signatures(declaration))
        mutated = facade.replace("options: PopupOptions", "options: string", 1)
        self.assertNotEqual(mutated, facade)
        self.assertNotEqual(public_declaration_surface(mutated), public_declaration_surface(declaration))

    def test_facades_use_fixed_logs_without_real_lifecycle_or_sensitive_data(self):
        forbidden = [
            "@ohos.hilog", "@ohos.resourceManager", "@ohos.deviceInfo", "@ohos.accessibility",
            "@kit.AbilityKit", "@ohos.app.ability", "NodeAttach(", "ArkFolderStackPeer",
            "aboutToAppear", "aboutToDisappear", "JSON.stringify", "undefined as ", "null as ",
        ]
        for path in MOCK_DIR.glob("@ohos.arkui.advanced.*.ets"):
            with self.subTest(module=path.name):
                text = path.read_text(encoding="utf-8")
                self.assertIn("[UnsupportedOnWearable]", text)
                self.assertNotIn("[WearableMock]", text)
                for token in forbidden:
                    self.assertNotIn(token, text)
                self.assertNotRegex(text, r"this\.(?:on[A-Z]\w*|\$\w+)\s*\(")
                self.assertNotRegex(text, r"@Builder\s+(?:public\s+)?build\s*\(")
                self.assertNotIn("console.error", text)
                component = path.name.removesuffix(".ets").split(".")[-1]
                declared = declared_names(text) | {component}
                self.assertNotRegex(text, r"\.build is not supported")
                self.assertNotRegex(text, r"Inert[A-Za-z0-9_$]*\.")
                logs = re.findall(r"console\.warn\(([^\n]*)\)", text)
                self.assertTrue(logs, f"{path.name}: no warning log")
                for argument in logs:
                    match = re.fullmatch(
                        r"'\[UnsupportedOnWearable\] (?P<target>[A-Za-z0-9_$]+(?:\.(?:get )?[A-Za-z0-9_$]+)*) "
                        r"is not supported on Wearable devices'",
                        argument,
                    )
                    self.assertIsNotNone(match, f"{path.name}: unexpected log {argument}")
                    owner = match.group("target").split(".")[0]
                    self.assertIn(owner, declared, f"{path.name}: log names {owner}, not a declaration")
                    self.assertNotIn("+", argument)
                    self.assertNotIn("options", argument)

    def test_generated_sources_avoid_native_and_unsupported_runtime_constructs(self):
        for path in MOCK_DIR.glob("@ohos.arkui.advanced.*.ets"):
            with self.subTest(module=path.name):
                text = path.read_text(encoding="utf-8")
                self.assertNotIn("new TabsController", text)
                self.assertNotIn("implements TabsController", text)
                self.assertNotIn(" as unknown", text)
                self.assertNotRegex(text, r"@Builder\s+(?:public\s+)?build\s*\(")
                self.assertNotIn("undefined as ", text)
                self.assertNotIn("null as ", text)
                self.assertNotIn("__WearableMockDiscriminant", text)
                self.assertIsNone(
                    re.search(r"\(\s*[A-Za-z_$][\w$]*\s+as\s+[A-Z]", text),
                    f"{path.name}: ArkTS checks `as` at runtime; existing values must not be cast",
                )

    def test_staging_is_complete_idempotent_and_fail_closed(self):
        with tempfile.TemporaryDirectory() as temp_dir:
            root = Path(temp_dir)
            source = root / "source"
            output = root / "target_gen" / "wearable_static_advanced"
            (source / "wearable_mock").mkdir(parents=True)
            for module in MOCK.ADVANCED_RETAINED_MODULES:
                (source / module).write_text(f"// retained {module}\n", encoding="utf-8")
            for module in ADVANCED_MOCK_MODULES:
                (source / "wearable_mock" / module).write_text(f"// mock {module}\n", encoding="utf-8")

            MOCK.stage_advanced_mock(source, output)
            self.assertEqual(
                sorted(path.name for path in output.iterdir()),
                sorted(MOCK.ADVANCED_RETAINED_MODULES + ADVANCED_MOCK_MODULES),
            )
            stale = output / "stale.ets"
            stale.write_text("stale", encoding="utf-8")
            MOCK.stage_advanced_mock(source, output)
            self.assertFalse(stale.exists())

            extra = source / "wearable_mock" / "@ohos.arkui.advanced.Extra.ets"
            extra.write_text("extra", encoding="utf-8")
            with self.assertRaisesRegex(ValueError, "Extra"):
                MOCK.stage_advanced_mock(source, output)
            extra.unlink()
            missing = source / "wearable_mock" / ADVANCED_MOCK_MODULES[0]
            missing.unlink()
            with self.assertRaisesRegex(ValueError, re.escape(ADVANCED_MOCK_MODULES[0])):
                MOCK.stage_advanced_mock(source, output)

    def test_staging_rejects_misdirection_symlinks_and_special_entries(self):
        with tempfile.TemporaryDirectory() as temp_dir:
            root = Path(temp_dir)
            source = root / "source"
            output = root / "target_gen" / "wearable_static_advanced"
            (source / "wearable_mock").mkdir(parents=True)
            for module in MOCK.ADVANCED_RETAINED_MODULES:
                (source / module).write_text(f"// retained {module}\n", encoding="utf-8")
            for module in ADVANCED_MOCK_MODULES:
                (source / "wearable_mock" / module).write_text(f"// mock {module}\n", encoding="utf-8")

            with self.assertRaisesRegex(ValueError, "disjoint"):
                MOCK.stage_advanced_mock(source, source)
            for module in MOCK.ADVANCED_RETAINED_MODULES + ADVANCED_MOCK_MODULES:
                path = (source / module if module in MOCK.ADVANCED_RETAINED_MODULES
                         else source / "wearable_mock" / module)
                self.assertTrue(path.exists(), f"misdirected cleanup must not delete {path}")
            with self.assertRaisesRegex(ValueError, "Unexpected advanced staging directory"):
                MOCK.stage_advanced_mock(source, root / "output")

            MOCK.stage_advanced_mock(source, output)
            outside = root / "outside.ets"
            outside.write_text("must-not-change", encoding="utf-8")
            destination = output / ADVANCED_MOCK_MODULES[0]
            destination.unlink()
            destination.symlink_to(outside)
            with self.assertRaisesRegex(ValueError, "symlink"):
                MOCK.stage_advanced_mock(source, output)
            self.assertEqual(outside.read_text(encoding="utf-8"), "must-not-change")
            destination.unlink()
            MOCK.stage_advanced_mock(source, output)
            fifo = output / "stale-fifo"
            os.mkfifo(fifo)
            with self.assertRaisesRegex(ValueError, "special staging entry"):
                MOCK.stage_advanced_mock(source, output)

    def test_cli_rejects_output_root_symlink(self):
        with tempfile.TemporaryDirectory() as temp_dir:
            root = Path(temp_dir)
            source = root / "source"
            (source / "wearable_mock").mkdir(parents=True)
            for module in MOCK.ADVANCED_RETAINED_MODULES:
                (source / module).write_text(f"// retained {module}\n", encoding="utf-8")
            for module in ADVANCED_MOCK_MODULES:
                (source / "wearable_mock" / module).write_text(f"// mock {module}\n", encoding="utf-8")
            actual = root / "actual" / "wearable_static_advanced"
            actual.mkdir(parents=True)
            link = root / "link" / "wearable_static_advanced"
            link.parent.mkdir()
            link.symlink_to(actual, target_is_directory=True)
            argv = [
                str(SCRIPT), "stage-advanced", "--source-dir", str(source),
                "--output-dir", str(link),
            ]
            with unittest_mock.patch.object(sys, "argv", argv):
                with self.assertRaisesRegex(ValueError, "symlink"):
                    MOCK.main()

    def test_manifest_rejects_duplicate_and_malformed_entries(self):
        entries = json.loads(MANIFEST.read_text(encoding="utf-8"))
        with tempfile.TemporaryDirectory() as temp_dir:
            duplicate = Path(temp_dir) / "duplicate.json"
            duplicate.write_text(json.dumps(entries + [entries[2]]), encoding="utf-8")
            with self.assertRaisesRegex(ValueError, "exactly 32 unique"):
                MOCK.load_advanced_mock_modules(duplicate)
            malformed = Path(temp_dir) / "malformed.json"
            malformed.write_text("[", encoding="utf-8")
            with self.assertRaises(json.JSONDecodeError):
                MOCK.load_advanced_mock_modules(malformed)
            assert_invalid_manifest_entries(self, Path(temp_dir))


if __name__ == "__main__":
    unittest.main()
