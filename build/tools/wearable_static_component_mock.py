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

"""Wearable Static ArkTS mock generation, independent of the Dynamic mock."""

import argparse
import json
import shutil
from pathlib import Path


# Each entry is (declaration, component, call site): the body becomes one fixed warning.
# The *Impl entries are internal implementation entries and pass no call site.
NG_MOCKS = {
    "folderStack.ets": [
        ("export function FolderStackImpl(", "FolderStack", None),
        ("export function FolderStack(", "FolderStack", "FolderStack"),
    ],
    "calendarPicker.ets": [
        ("export function CalendarPickerImpl(", "CalendarPicker", None),
        ("export function CalendarPicker(", "CalendarPicker", "CalendarPicker"),
    ],
}

# Fixed log format shared with the Dynamic mocks; the component and call site are
# the only variable parts and never include arguments.
LOG_TAG = "[UnsupportedOnWearable]"
LOG_SUFFIX = "is not supported on Wearable devices"

# Residue markers rejected in preprocessed inputs: the current tag and the one an
# earlier in-place version of this tool could have left in the shared directory.
STALE_MOCK_TAGS = (LOG_TAG, "[WearableMock]")

ADVANCED_RETAINED_MODULES = [
    "@ohos.arkui.advanced.Dialog.ets",
    "@ohos.arkui.advanced.DialogV2.ets",
    "@ohos.arkui.advanced.DatePickerComponent.ets",
]


def load_advanced_mock_modules(manifest_path=None):
    manifest = manifest_path or Path(__file__).resolve().parent / "wearable_component_mock" / "components.json"
    entries = json.loads(manifest.read_text(encoding="utf-8"))
    if not isinstance(entries, list):
        raise ValueError(f"Component manifest must be a JSON array: {manifest}")
    modules = []
    for index, entry in enumerate(entries):
        if not isinstance(entry, dict):
            raise ValueError(f"Invalid manifest entry at index {index}: expected an object")
        declaration_path = entry.get("path")
        if not isinstance(declaration_path, str) or not declaration_path:
            raise ValueError(f"Manifest entry at index {index} requires a string path")
        if "output" in entry and not isinstance(entry["output"], str):
            raise ValueError(f"Manifest output at index {index} must be a string")
        if "output" not in entry:
            continue
        declaration = Path(declaration_path).name
        if not declaration.endswith(".d.ets"):
            raise ValueError(f"Unsupported advanced declaration path: {entry['path']}")
        modules.append(declaration.removesuffix(".d.ets") + ".ets")
    if len(modules) != 32 or len(set(modules)) != len(modules):
        raise ValueError(f"Expected exactly 32 unique advanced mocks, got {modules}")
    return modules


def find_matching_brace(text, opening):
    depth = 0
    index = opening
    state = "code"
    while index < len(text):
        char = text[index]
        next_char = text[index + 1] if index + 1 < len(text) else ""
        if state == "line_comment":
            if char == "\n":
                state = "code"
        elif state == "block_comment":
            if char == "*" and next_char == "/":
                state = "code"
                index += 1
        elif state in ("single_quote", "double_quote", "template"):
            if char == "\\":
                index += 1
            elif state == "single_quote" and char == "'":
                state = "code"
            elif state == "double_quote" and char == '"':
                state = "code"
            elif state == "template" and char == "`":
                state = "code"
        elif char == "/" and next_char == "/":
            state = "line_comment"
            index += 1
        elif char == "/" and next_char == "*":
            state = "block_comment"
            index += 1
        elif char == "'":
            state = "single_quote"
        elif char == '"':
            state = "double_quote"
        elif char == "`":
            state = "template"
        elif char == "{":
            depth += 1
        elif char == "}":
            depth -= 1
            if depth == 0:
                return index
        index += 1
    raise ValueError("Unmatched function body brace")


def find_parameter_list_end(text, opening_parenthesis):
    depth = 0
    index = opening_parenthesis
    while index < len(text):
        char = text[index]
        if char == "(":
            depth += 1
        elif char == ")":
            depth -= 1
            if depth == 0:
                return index
        index += 1
    raise ValueError("Unmatched parameter list parenthesis")


def replace_void_body(text, declaration, component, call_site=None):
    occurrences = text.count(declaration)
    if occurrences != 1:
        raise ValueError(f"{declaration!r} must match exactly once, got {occurrences}")
    start = text.index(declaration)
    # Skip the whole parameter list so braces inside parameter types are not taken as the
    # body; the return type that follows is expected to be brace-free (void).
    parameters_end = find_parameter_list_end(text, start + len(declaration) - 1)
    opening = text.index("{", parameters_end + 1)
    closing = find_matching_brace(text, opening)
    line_start = text.rfind("\n", 0, start) + 1
    indent = text[line_start:start]
    body_indent = indent + "    "
    target = f"{component}.{call_site}" if call_site else component
    replacement = (
        "{\n"
        f"{body_indent}// Entry is short-circuited: style/content are not executed, so the\n"
        f"{body_indent}// framework helper imports of this file become unused.\n"
        f"{body_indent}console.warn('{LOG_TAG} {target} {LOG_SUFFIX}');\n"
        f"{indent}}}"
    )
    return text[:opening] + replacement + text[closing + 1 :]


def validate_ng_source_root(source_root):
    if source_root.is_symlink():
        raise ValueError(f"Preprocessed Static source must not be a symlink: {source_root}")
    if not source_root.is_dir():
        raise FileNotFoundError(f"Missing preprocessed Static sources: {source_root}")


def validate_ng_source_entries(source_root):
    for path in source_root.rglob("*"):
        if path.is_symlink():
            raise ValueError(f"Preprocessed Static source must not contain symlink: {path}")
        if path.is_dir():
            continue
        if not path.is_file():
            raise ValueError(f"Preprocessed Static input must be a regular file: {path}")
        if path.suffix == ".ets" and any(tag in path.read_text(encoding="utf-8") for tag in STALE_MOCK_TAGS):
            raise ValueError(f"Out-of-scope Wearable Mock input or stale preprocessing residue: {path}")


def validate_ng_output(source_root, output_root):
    if output_root.is_symlink():
        raise ValueError(f"Mock output root must not be a symlink: {output_root}")
    target_root = output_root / "arkui-preprocessed"
    if target_root.is_symlink():
        raise ValueError(f"Mock output must not be a symlink: {target_root}")
    source_resolved = source_root.resolve()
    target_resolved = target_root.resolve()
    if (target_resolved == source_resolved or source_resolved in target_resolved.parents or
            target_resolved in source_resolved.parents):
        raise ValueError(f"Mock source and output must be disjoint: {source_resolved}, {target_resolved}")
    return target_root


def prepare_ng_workspace(output_root, target_root):
    work_root = output_root / ".wearable_static_ng.tmp"
    backup_root = output_root / ".wearable_static_ng.backup"
    if backup_root.is_symlink():
        raise ValueError(f"Mock backup output must not be a symlink: {backup_root}")
    if not target_root.exists() and backup_root.exists():
        backup_root.replace(target_root)
    if backup_root.exists():
        if not backup_root.is_dir():
            raise ValueError(f"Mock backup output is not a directory: {backup_root}")
        shutil.rmtree(backup_root)
    if work_root.is_symlink():
        raise ValueError(f"Mock temporary output must not be a symlink: {work_root}")
    if work_root.exists():
        shutil.rmtree(work_root)
    work_root.mkdir(parents=True)
    return work_root, work_root / "arkui-preprocessed", backup_root


def transform_ng_copy(work_target):
    for file_name, replacements in NG_MOCKS.items():
        matches = list(work_target.rglob(file_name))
        if len(matches) != 1:
            raise ValueError(f"{file_name} must exist exactly once in the output copy, got {matches}")
        path = matches[0]
        original = path.read_text(encoding="utf-8")
        transformed = original
        for declaration, component, call_site in replacements:
            transformed = replace_void_body(transformed, declaration, component, call_site)
        if transformed != original:
            path.write_text(transformed, encoding="utf-8")


def publish_ng_copy(work_target, target_root, backup_root):
    if target_root.exists():
        if not target_root.is_dir():
            raise ValueError(f"Mock output is not a directory: {target_root}")
        target_root.replace(backup_root)
    try:
        work_target.replace(target_root)
    except Exception:
        if backup_root.exists() and not target_root.exists():
            backup_root.replace(target_root)
        raise
    if backup_root.exists():
        shutil.rmtree(backup_root)


def apply_ng_mock(project_root, output_root):
    source_root = project_root / "arkui-preprocessed"
    validate_ng_source_root(source_root)
    target_root = validate_ng_output(source_root, output_root)
    validate_ng_source_entries(source_root)
    work_root, work_target, backup_root = prepare_ng_workspace(output_root, target_root)
    try:
        shutil.copytree(source_root, work_target)
        transform_ng_copy(work_target)
        publish_ng_copy(work_target, target_root, backup_root)
    finally:
        if work_root.exists():
            shutil.rmtree(work_root)


def copy_if_changed(source, destination):
    if source.is_symlink() or not source.is_file():
        raise ValueError(f"Mock input must be a regular file: {source}")
    if destination.is_symlink():
        raise ValueError(f"Refusing to write through staging symlink: {destination}")
    if destination.exists() and not destination.is_file():
        raise ValueError(f"Staging destination is not a regular file: {destination}")
    if destination.exists() and source.read_bytes() == destination.read_bytes():
        return
    destination.parent.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(source, destination)


def validate_staging_output(source_dir, output_dir):
    source_resolved = source_dir.resolve()
    output_resolved = output_dir.resolve()
    if output_dir.is_symlink():
        raise ValueError(f"Staging output must not be a symlink: {output_dir}")
    if (source_resolved == output_resolved or source_resolved in output_resolved.parents or
            output_resolved in source_resolved.parents):
        raise ValueError(f"Staging source and output must be disjoint: {source_dir}, {output_dir}")
    if output_dir.name != "wearable_static_advanced":
        raise ValueError(f"Unexpected advanced staging directory: {output_dir}")
    return output_resolved


def resolve_advanced_inputs(source_dir, output_dir, mock_dir):
    retained = list(ADVANCED_RETAINED_MODULES)
    mocks = load_advanced_mock_modules()
    if len(set(retained + mocks)) != len(retained) + len(mocks):
        raise ValueError("Retained and mock modules must be unique and disjoint")
    mock_source = mock_dir if mock_dir is not None else source_dir / "wearable_mock"
    if mock_source.is_symlink() or not mock_source.is_dir():
        raise ValueError(f"Mock source must be a real directory: {mock_source}")
    mock_resolved = mock_source.resolve()
    output_resolved = output_dir.resolve()
    if (mock_resolved == output_resolved or mock_resolved in output_resolved.parents or
            output_resolved in mock_resolved.parents):
        raise ValueError(f"Mock source and staging output must be disjoint: {mock_source}, {output_dir}")
    actual_mocks = set(path.name for path in mock_source.glob("@ohos.arkui.advanced.*.ets"))
    expected_mocks = set(mocks)
    missing = sorted(expected_mocks - actual_mocks)
    unexpected = sorted(actual_mocks - expected_mocks)
    if missing or unexpected:
        raise ValueError(f"Advanced mock set mismatch; missing={missing}, unexpected={unexpected}")
    for module in retained:
        if not (source_dir / module).is_file():
            raise FileNotFoundError(f"Missing retained module: {source_dir / module}")
    return retained, mocks, mock_source


def clean_advanced_staging(output_dir, expected_output):
    output_dir.mkdir(parents=True, exist_ok=True)
    for path in output_dir.iterdir():
        if path.is_symlink() or not path.is_file():
            raise ValueError(f"Unexpected symlink or special staging entry: {path}")
        if path.name not in expected_output:
            path.unlink()


def stage_advanced_mock(source_dir, output_dir, mock_dir=None):
    validate_staging_output(source_dir, output_dir)
    retained, mocks, mock_source = resolve_advanced_inputs(source_dir, output_dir, mock_dir)
    clean_advanced_staging(output_dir, set(retained + mocks))
    for module in retained:
        copy_if_changed(source_dir / module, output_dir / module)
    for module in mocks:
        copy_if_changed(mock_source / module, output_dir / module)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    subparsers = parser.add_subparsers(dest="command", required=True)

    ng_parser = subparsers.add_parser("ng")
    ng_parser.add_argument("--project-root", type=Path, required=True)
    ng_parser.add_argument("--output-dir", type=Path, required=True)
    ng_parser.add_argument("--stamp", type=Path, required=True)

    advanced_parser = subparsers.add_parser("stage-advanced")
    advanced_parser.add_argument("--source-dir", type=Path, required=True)
    advanced_parser.add_argument("--output-dir", type=Path, required=True)
    advanced_parser.add_argument("--mock-dir", type=Path)

    args = parser.parse_args()
    if args.command == "ng":
        stamp = args.stamp.absolute()
        if stamp.is_symlink() or (stamp.exists() and not stamp.is_file()):
            raise ValueError(f"Mock stamp must be a regular non-symlink file: {stamp}")
        if stamp.exists():
            stamp.unlink()
        apply_ng_mock(args.project_root.absolute(), args.output_dir.absolute())
        stamp.parent.mkdir(parents=True, exist_ok=True)
        stamp.touch()
    else:
        stage_advanced_mock(
            args.source_dir.resolve(),
            args.output_dir.absolute(),
            args.mock_dir.absolute() if args.mock_dir else None,
        )


if __name__ == "__main__":
    main()
