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

import concurrent.futures
import hashlib
import importlib.util
import os
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock


SCRIPT_PATH = Path(__file__).parents[2] / "wearable_static_component_mock.py"
BUILD_PATH = (
    Path(__file__).resolve().parents[4]
    / "frameworks/bridge/arkts_frontend/koala_projects/arkoala-arkts/BUILD.gn"
)
SPEC = importlib.util.spec_from_file_location("wearable_static_component_mock", SCRIPT_PATH)
MOCK = importlib.util.module_from_spec(SPEC)
SPEC.loader.exec_module(MOCK)
ADVANCED_MOCK_MODULES = MOCK.load_advanced_mock_modules()


def ng_log(component, call_site=None):
    target = f"{component}.{call_site}" if call_site else component
    return f"console.warn('{MOCK.LOG_TAG} {target} {MOCK.LOG_SUFFIX}');"


def tree_digest(root):
    digest = hashlib.sha256()
    for path in sorted(root.rglob("*")):
        if path.is_file():
            digest.update(path.relative_to(root).as_posix().encode())
            digest.update(path.read_bytes())
    return digest.hexdigest()


class WearableStaticComponentMockTest(unittest.TestCase):
    @staticmethod
    def _append_text(path, text):
        with path.open("a", encoding="utf-8") as stream:
            stream.write(text)

    @staticmethod
    def _write_minimal_sources(root):
        component_dir = root / "arkui-preprocessed" / "arkui" / "component"
        component_dir.mkdir(parents=True)
        (component_dir / "folderStack.ets").write_text(
            "export function FolderStackImpl(style): void { NodeAttach(() => ArkFolderStackPeer.create()) }\n"
            "export function FolderStack(style): void { NodeAttach(() => ArkFolderStackPeer.create()) }\n",
            encoding="utf-8",
        )
        (component_dir / "calendarPicker.ets").write_text(
            "export function CalendarPickerImpl(style): void { ArkCalendarPickerPeer.create() }\n"
            "export function CalendarPicker(style): void { ArkCalendarPickerPeer.create() }\n",
            encoding="utf-8",
        )

    @staticmethod
    def _write_ng_transform_sources(root):
        component_dir = root / "arkui-preprocessed" / "arkui" / "component"
        component_dir.mkdir(parents=True)
        (component_dir / "folderStack.ets").write_text(
            "export function FolderStackImpl(style, content_): void {\n"
            "    NodeAttach(() => ArkFolderStackPeer.create(), () => {\n"
            "        style?.()\n"
            "        content_?.()\n"
            "    })\n"
            "}\n"
            "export function FolderStack(style, content_): void {\n"
            "    NodeAttach(() => ArkFolderStackPeer.create(), () => {\n"
            "        style?.()\n"
            "        content_?.()\n"
            "    })\n"
            "}\n",
            encoding="utf-8",
        )
        (component_dir / "calendarPicker.ets").write_text(
            "export function CalendarPickerImpl(style): void {\n"
            "    ArkCalendarPickerPeer.create()\n"
            "}\n"
            "export function CalendarPicker(style): void {\n"
            "    ArkCalendarPickerPeer.create()\n"
            "}\n"
            "class CalendarPickerDialog {\n"
            "    public static show(options?: CalendarDialogOptions): void {\n"
            "        CalendarPickerDialog.show_serialize(options)\n"
            "    }\n"
            "}\n",
            encoding="utf-8",
        )
        ui_path = root / "arkui-preprocessed" / "arkui" / "@ohos.arkui.UIContext.ets"
        ui_path.write_text(
            "class UIContext {\n"
            "    public showDatePickerDialog(options: DatePickerDialogOptions): void {\n"
            "        DialogExtender.showDatePickerDialog(options)\n"
            "    }\n"
            "}\n",
            encoding="utf-8",
        )
        return ui_path

    @staticmethod
    def _write_special_entry(kind, component, outside):
        if kind == "directory":
            (component / "linked-dir").symlink_to(outside, target_is_directory=True)
        elif kind == "file":
            (component / "linked.txt").symlink_to(outside / "secret.txt")
        elif kind == "cycle":
            (component / "loop").symlink_to(component, target_is_directory=True)
        else:
            os.mkfifo(component / "special.fifo")

    def test_ng_mock_transforms_only_four_functions_in_an_output_copy(self):
        with tempfile.TemporaryDirectory() as temp_dir:
            root = Path(temp_dir)
            ui_path = self._write_ng_transform_sources(root)
            original_ui = ui_path.read_bytes()
            source_digest = tree_digest(root / "arkui-preprocessed")
            output = root / "wearable-output"

            MOCK.apply_ng_mock(root, output)

            self.assertEqual(tree_digest(root / "arkui-preprocessed"), source_digest)
            self.assertEqual(ui_path.read_bytes(), original_ui)
            target_dir = output / "arkui-preprocessed" / "arkui" / "component"
            folder_stack = (target_dir / "folderStack.ets").read_text(encoding="utf-8")
            self.assertNotIn("NodeAttach", folder_stack)
            self.assertNotIn("ArkFolderStackPeer.create", folder_stack)
            self.assertNotIn("style?.()", folder_stack)
            self.assertNotIn("content_?.()", folder_stack)
            self.assertEqual(folder_stack.count("console.warn"), 2)
            self.assertNotIn("console.error", folder_stack)
            self.assertIn(ng_log("FolderStack"), folder_stack)
            self.assertIn(ng_log("FolderStack", "FolderStack"), folder_stack)
            self.assertNotIn("FolderStackImpl is not supported", folder_stack)

            calendar_picker = (target_dir / "calendarPicker.ets").read_text(encoding="utf-8")
            self.assertNotIn("ArkCalendarPickerPeer.create", calendar_picker)
            self.assertEqual(calendar_picker.count("console.warn"), 2)
            self.assertNotIn("console.error", calendar_picker)
            self.assertIn(ng_log("CalendarPicker"), calendar_picker)
            self.assertIn(ng_log("CalendarPicker", "CalendarPicker"), calendar_picker)
            self.assertNotIn("CalendarPickerImpl is not supported", calendar_picker)
            self.assertIn("CalendarPickerDialog.show_serialize(options)", calendar_picker)
            self.assertNotIn("CalendarPickerDialog.show ", calendar_picker)
            target_ui = output / "arkui-preprocessed" / "arkui" / "@ohos.arkui.UIContext.ets"
            self.assertEqual(target_ui.read_bytes(), original_ui)

    def test_ng_mock_is_idempotent_and_parallel_outputs_match(self):
        with tempfile.TemporaryDirectory() as temp_dir:
            root = Path(temp_dir)
            self._write_minimal_sources(root)
            source_digest = tree_digest(root / "arkui-preprocessed")
            output_a = root / "out-a"
            output_b = root / "out-b"
            MOCK.apply_ng_mock(root, output_a)
            MOCK.apply_ng_mock(root, output_a)
            with concurrent.futures.ThreadPoolExecutor(max_workers=2) as executor:
                executor.submit(MOCK.apply_ng_mock, root, output_a).result()
                executor.submit(MOCK.apply_ng_mock, root, output_b).result()
            self.assertEqual(tree_digest(output_a), tree_digest(output_b))
            self.assertEqual(tree_digest(root / "arkui-preprocessed"), source_digest)
            stale = output_a / "arkui-preprocessed" / "stale.ets"
            stale.write_text("stale", encoding="utf-8")
            MOCK.apply_ng_mock(root, output_a)
            self.assertFalse(stale.exists(), "tool-owned output must not retain stale sources")

    def test_duplicate_declaration_fails_closed(self):
        source = "export function FolderStack(style): void {}\nexport function FolderStack(style): void {}\n"
        with self.assertRaisesRegex(ValueError, "exactly once"):
            MOCK.replace_void_body(source, "export function FolderStack(", "FolderStack", "FolderStack")

    def test_replace_void_body_skips_braces_in_parameter_types(self):
        source = (
            "export function FolderStack(style: { width: number } | undefined, content_?: () => void): void {\n"
            "    NodeAttach(() => remember(() => 1))\n"
            "}\n"
        )
        transformed = MOCK.replace_void_body(source, "export function FolderStack(", "FolderStack", "FolderStack")
        self.assertIn("style: { width: number } | undefined", transformed)
        self.assertIn(ng_log("FolderStack", "FolderStack"), transformed)
        self.assertNotIn("NodeAttach", transformed)
        self.assertNotIn("remember", transformed)

    def test_missing_input_fails_with_source_path(self):
        with tempfile.TemporaryDirectory() as temp_dir:
            with self.assertRaisesRegex(FileNotFoundError, "arkui-preprocessed"):
                MOCK.apply_ng_mock(Path(temp_dir), Path(temp_dir) / "out")

    def test_gn_rebases_all_preprocessed_compiler_inputs_to_output_copy(self):
        build = BUILD_PATH.read_text(encoding="utf-8")
        self.assertIn('candidate = "$wearable_static_ng_dir/$path"', build)
        self.assertIn("filter_exclude(wearable_arkui_files, [ candidate ])", build)
        self.assertNotIn("inputs = arkui_files", build)
        self.assertNotIn("inputs = [ \"$target_out_dir/arkoala_process.stamp\" ]", build)
        self.assertIn("outputs = wearable_arkui_files +", build)
        self.assertIn("files = wearable_arkui_files", build)
        self.assertIn("paths_values = wearable_arkui_path_values", build)
        self.assertIn("in_puts = wearable_arkui_files", build)
        self.assertIn(
            'string_replace(path, "arkui-preprocessed", '
            '"$wearable_static_ng_dir/arkui-preprocessed")',
            build,
        )

    def test_ng_mock_rejects_output_that_contains_source_tree(self):
        with tempfile.TemporaryDirectory() as temp_dir:
            output = Path(temp_dir) / "output"
            project = output / "arkui-preprocessed" / "nested-project"
            self._write_minimal_sources(project)
            source = project / "arkui-preprocessed"
            source_digest = tree_digest(source)
            with self.assertRaisesRegex(ValueError, "disjoint"):
                MOCK.apply_ng_mock(project, output)
            self.assertEqual(tree_digest(source), source_digest)

    def test_ng_mock_failure_preserves_last_complete_output(self):
        with tempfile.TemporaryDirectory() as temp_dir:
            project = Path(temp_dir) / "project"
            self._write_minimal_sources(project)
            output = Path(temp_dir) / "output"
            MOCK.apply_ng_mock(project, output)
            output_digest = tree_digest(output)
            calendar = project / "arkui-preprocessed" / "arkui" / "component" / "calendarPicker.ets"
            self._append_text(calendar, "export function CalendarPicker(style): void {}\n")
            with self.assertRaisesRegex(ValueError, "exactly once"):
                MOCK.apply_ng_mock(project, output)
            self.assertEqual(tree_digest(output), output_digest)

    def test_ng_mock_rejects_stale_out_of_scope_mock_input(self):
        for tag in MOCK.STALE_MOCK_TAGS:
            with self.subTest(tag=tag):
                self._assert_stale_tag_rejected(tag)

    def test_ng_cli_invalidates_old_stamp_before_failed_retry(self):
        with tempfile.TemporaryDirectory() as temp_dir:
            root = Path(temp_dir)
            stamp = root / "target-out" / "wearable_static_ng_mock.stamp"
            stamp.parent.mkdir(parents=True)
            stamp.write_text("old success\n", encoding="utf-8")
            result = subprocess.run(
                [
                    sys.executable,
                    "-I",
                    str(SCRIPT_PATH),
                    "ng",
                    "--project-root",
                    str(root / "missing-project"),
                    "--output-dir",
                    str(root / "output"),
                    "--stamp",
                    str(stamp),
                ],
                capture_output=True,
                text=True,
                check=False,
            )
            self.assertNotEqual(result.returncode, 0)
            self.assertIn("Missing preprocessed Static sources", result.stderr)
            self.assertFalse(stamp.exists(), "failed retry must not retain an old success stamp")

    def test_ng_mock_publication_failure_restores_previous_output(self):
        with tempfile.TemporaryDirectory() as temp_dir:
            project = Path(temp_dir) / "project"
            self._write_minimal_sources(project)
            output = Path(temp_dir) / "output"
            MOCK.apply_ng_mock(project, output)
            output_digest = tree_digest(output)
            original_replace = Path.replace

            def injected_replace(path, target):
                if path.parent.name == ".wearable_static_ng.tmp":
                    raise OSError("injected final promotion failure")
                return original_replace(path, target)

            with mock.patch.object(Path, "replace", new=injected_replace):
                with self.assertRaisesRegex(OSError, "injected final promotion"):
                    MOCK.apply_ng_mock(project, output)
            self.assertEqual(tree_digest(output), output_digest)
            self.assertFalse((output / ".wearable_static_ng.tmp").exists())
            self.assertFalse((output / ".wearable_static_ng.backup").exists())

    def test_ng_does_not_load_advanced_manifest_or_keep_stamp_on_early_failure(self):
        script = SCRIPT_PATH.read_text(encoding="utf-8")
        self.assertNotIn("ADVANCED_MOCK_MODULES = load_advanced_mock_modules()", script)
        with tempfile.TemporaryDirectory() as temp_dir:
            root = Path(temp_dir)
            stamp = root / "target-out" / "wearable_static_ng_mock.stamp"
            stamp.parent.mkdir(parents=True)
            stamp.write_text("old success\n", encoding="utf-8")
            argv = [
                "wearable_static_component_mock.py", "ng",
                "--project-root", str(root / "missing"),
                "--output-dir", str(root / "output"), "--stamp", str(stamp),
            ]
            self._assert_ng_early_failure(argv)
            self.assertFalse(stamp.exists())

    def test_ng_mock_rejects_nested_symlinks_and_special_entries(self):
        for kind in ("directory", "file", "cycle", "fifo"):
            with self.subTest(kind=kind), tempfile.TemporaryDirectory() as temp_dir:
                self._assert_special_entry_rejected(kind, Path(temp_dir))

    def test_advanced_staging_keeps_flat_module_names(self):
        with tempfile.TemporaryDirectory() as temp_dir:
            root = Path(temp_dir)
            source = root / "source"
            output = root / "target_gen" / "wearable_static_advanced"
            (source / "wearable_mock").mkdir(parents=True)
            for module in MOCK.ADVANCED_RETAINED_MODULES:
                (source / module).write_text(f"// real {module}\n", encoding="utf-8")
            for module in ADVANCED_MOCK_MODULES:
                (source / "wearable_mock" / module).write_text(f"// mock {module}\n", encoding="utf-8")

            MOCK.stage_advanced_mock(source, output)

            self.assertEqual(
                sorted(path.name for path in output.iterdir()),
                sorted(MOCK.ADVANCED_RETAINED_MODULES + ADVANCED_MOCK_MODULES),
            )
            for module in ADVANCED_MOCK_MODULES:
                self.assertEqual((output / module).read_text(encoding="utf-8"), f"// mock {module}\n")

    def _assert_stale_tag_rejected(self, tag):
        with tempfile.TemporaryDirectory() as temp_dir:
            project = Path(temp_dir) / "project"
            self._write_minimal_sources(project)
            calendar = project / "arkui-preprocessed" / "arkui" / "component" / "calendarPicker.ets"
            original = calendar.read_text(encoding="utf-8")
            self._append_text(calendar, f"// {tag} CalendarPickerDialog.show\n")
            with self.assertRaisesRegex(ValueError, "Out-of-scope Wearable Mock input"):
                MOCK.apply_ng_mock(project, Path(temp_dir) / "output")
            calendar.write_text(original, encoding="utf-8")

    def _assert_special_entry_rejected(self, kind, root):
        project = root / "project"
        self._write_minimal_sources(project)
        component = project / "arkui-preprocessed" / "arkui" / "component"
        outside = root / "outside"
        outside.mkdir()
        (outside / "secret.txt").write_text("must-not-copy", encoding="utf-8")
        self._write_special_entry(kind, component, outside)
        with self.assertRaisesRegex(ValueError, "symlink|regular"):
            MOCK.apply_ng_mock(project, root / "output")

    def _assert_ng_early_failure(self, argv):
        with mock.patch.object(MOCK, "load_advanced_mock_modules") as loader:
            with mock.patch.object(sys, "argv", argv):
                with self.assertRaises(FileNotFoundError):
                    MOCK.main()
        loader.assert_not_called()


if __name__ == "__main__":
    unittest.main()
