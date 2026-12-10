#!/usr/bin/env python
# -*- coding: utf-8 -*-
# Copyright (c) 2025 Huawei Device Co., Ltd.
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

import os
import glob
import shutil
from pathlib import Path

class Config:
    def __init__(self):
        self.inputDir = "./src"
        self.outputDir = "./ets"
        self.include = ["./src/**/*"]
        self.exclude = []
        self.baseUrl = "."
        self.fileExtension = None
        self.memoTypeImport = None

class BraceCounter:
    def __init__(self):
        self.reset()

    def reset(self):
        self.count = 0

    def update(self, text):
        for i in range(0, len(text)):
            if text[i] == "{":
                self.count += 1
            elif text[i] == "}":
                self.count -= 1
                if self.count <= 0:
                    return i
        return -1

memoImport = "@koalaui/runtime/annotations"

def convert_memo(text: str, memo_import: str, memo_type_import: str) -> str:
    replacements = {
        "/** @memo */": "@memo",
        "/** @memo:intrinsic */": "@memo_intrinsic",
        "/** @memo:stable */": "@memo_stable",
        "/** @memo:entry */": "@memo_entry",
        "/** @skip:memo */": "@memo_skip"
    }
    result = text
    for k, v in replacements.items():
        result = result.replace(k, v)
    # if result == text:
    #     return result
    if memo_type_import:
        result = f'import {{ __memo_id_type, __memo_context_type }} from "{memo_type_import}"\n' + result
    return f'import {{ memo, memo_intrinsic, memo_entry, memo_stable, memo_skip }} from "{memo_import}"\n' + result

def get_matching_files(patterns, root_dir):
    matched = set()
    for pattern in patterns:
        # 把pattern相对路径转成绝对路径glob匹配
        full_pattern = os.path.join(root_dir, os.path.relpath(pattern, start=root_dir))
        files = glob.glob(full_pattern, recursive=True)
        for f in files:
            if os.path.isfile(f):
                matched.add(os.path.abspath(f))
    return matched


def get_matching_files_in_root(patterns, input_dir, root_dir):
    """
    Match include/exclude glob patterns for files inside an extra input root.

    Patterns are written relative to the primary input tree (e.g.
    "./arkui-ohos/**/*.ets"). The primary input prefix (e.g. "./arkui-ohos")
    is stripped and the remainder is matched inside root_dir, so files from
    out-of-tree roots follow the same include/exclude rules as primary files.
    """
    prefix = os.path.relpath(input_dir, os.path.abspath(".")).replace("\\", "/")
    prefixes = [f"./{prefix}/", f"{prefix}/"]
    matched = set()
    for pattern in patterns:
        pattern = str(pattern).replace("\\", "/")
        sub_pattern = None
        for candidate in prefixes:
            if pattern.startswith(candidate):
                sub_pattern = pattern[len(candidate):]
                break
        if sub_pattern is None:
            continue
        files = glob.glob(os.path.join(root_dir, sub_pattern), recursive=True)
        for f in files:
            if os.path.isfile(f):
                matched.add(os.path.abspath(f))
    return matched


def collect_input_files(scan_root, all_files):
    """
    Accumulate files under scan_root into all_files, keyed by scan-root-relative path.

    Extracted from main() so the collection loop nesting stays within the
    supported function depth.
    """
    for root, _, files in os.walk(scan_root):
        for file in files:
            full_path = os.path.join(root, file)
            rel_path = os.path.relpath(full_path, scan_root)
            if rel_path in all_files:
                print(f"Warning: {rel_path} found in multiple input roots, using {full_path}")
            all_files[rel_path] = (full_path, rel_path)


def main(options: Config, extra_input_roots=None):
    extra_roots = [os.path.abspath(root) for root in (extra_input_roots or [])]
    os.chdir(options.baseUrl)
    input_dir = os.path.abspath(options.inputDir)
    output_dir = os.path.abspath(options.outputDir)
    if os.path.exists(output_dir):
        shutil.rmtree(output_dir)

    # 收集全部输入根（主根 + 额外 out 镜像根）的文件，路径相对各自根。
    # 额外根只包含不部署进主根的生成物，rel_path 按构造不冲突；
    # 若主根残留同名旧文件，额外根（更新）优先并告警。
    all_files = {}
    for scan_root in [input_dir] + extra_roots:
        collect_input_files(scan_root, all_files)

    include_files = get_matching_files(options.include, ".")
    exclude_files = get_matching_files(options.exclude, ".")
    for scan_root in extra_roots:
        include_files |= get_matching_files_in_root(options.include, input_dir, scan_root)
        exclude_files |= get_matching_files_in_root(options.exclude, input_dir, scan_root)

    os.makedirs(output_dir, exist_ok=True)

    for full_path, rel_path in all_files.values():
        abs_path = os.path.abspath(full_path)

        # 判断是否include且不在exclude里；不匹配则提前跳过，避免循环体嵌套过深
        if abs_path not in include_files or abs_path in exclude_files:
            print(f"Skipped (not in include or excluded): {rel_path}")
            continue

        with open(full_path, "r", encoding="utf-8") as f:
            text = f.read()
        new_text = convert_memo(text, memoImport, options.memoTypeImport)

        output_file = os.path.join(output_dir, rel_path)
        if options.fileExtension:
            base, _ = os.path.splitext(output_file)
            output_file = base + options.fileExtension

        if os.path.exists(output_file):
            with open(output_file, "r", encoding="utf-8") as f:
                old_text = f.read()
            if old_text == new_text:
                # 内容没变不写文件
                continue

        print(f"Writing to: {output_file}")
        os.makedirs(os.path.dirname(output_file), exist_ok=True)
        with open(output_file, "w", encoding="utf-8") as f:
            f.write(new_text)

if __name__ == "__main__":
    import sys
    import json

    stamp_path = os.path.abspath(sys.argv[3]) if len(sys.argv) >= 4 else None

    if len(sys.argv) >= 3:
        base_url_path = os.path.abspath(sys.argv[1])
        config_path = os.path.abspath(sys.argv[2])
        # Extra input roots (out-of-tree deployment mirrors) after the stamp.
        extra_input_roots = sys.argv[4:]
        with open(config_path, "r", encoding="utf-8") as f:
            config_data = json.load(f)
        config = Config()
        config.baseUrl = base_url_path
        for k, v in config_data.items():
            setattr(config, k, v)
        main(config, extra_input_roots)
    elif len(sys.argv) == 2:
        base_url_path = os.path.abspath(sys.argv[1])
        config = Config()
        config.baseUrl = base_url_path
        main(config)
    else:
        main(Config())

    # Create the stamp file so GN sees the declared output exists.
    # Only reached if main() completed without raising.
    if stamp_path:
        Path(stamp_path).parent.mkdir(parents=True, exist_ok=True)
        Path(stamp_path).touch()
