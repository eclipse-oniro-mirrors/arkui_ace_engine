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

"""Compile the declaration generator and generate Wearable Dynamic mocks."""

import argparse
from pathlib import Path
import shutil
import subprocess


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--node-home', required=True)
    parser.add_argument('--node-modules', required=True)
    parser.add_argument('--generator-dir', required=True)
    parser.add_argument('--component-manifest', required=True)
    output = parser.add_mutually_exclusive_group(required=True)
    # Dynamic writes one bootstrap file; Static writes one directory of generated modules.
    output.add_argument('--output')
    output.add_argument('--output-dir')
    parser.add_argument('--depfile', required=True)
    parser.add_argument('--source-root', required=True)
    parser.add_argument('--work-dir', required=True)
    parser.add_argument('--entry', default='main.js', choices=['main.js', 'static-main.js'])
    options = parser.parse_args()

    node = Path(options.node_home) / 'bin/node'
    modules = Path(options.node_modules)
    generator = Path(options.generator_dir)
    work = Path(options.work_dir)
    compiler = modules / 'typescript/bin/tsc'
    for path, description in ((node, 'Node.js'), (compiler, 'TypeScript compiler')):
        if not path.is_file():
            raise FileNotFoundError(f'{description} is required: {path}')
    if not generator.is_dir():
        raise FileNotFoundError(f'Generator directory is required: {generator}')

    work.mkdir(parents=True, exist_ok=True)
    shutil.copytree(generator, work, dirs_exist_ok=True)
    node_modules = work / 'node_modules'
    if not node_modules.exists():
        node_modules.symlink_to(modules, target_is_directory=True)

    subprocess.run([str(node), str(compiler), '--project', str(work / 'tsconfig.json')], check=True)
    subprocess.run([
        str(node), str(work / 'dist' / options.entry),
        '--component-manifest', options.component_manifest,
        '--output' if options.output else '--output-dir', options.output or options.output_dir,
        '--depfile', options.depfile,
        '--source-root', options.source_root,
    ], check=True)


if __name__ == '__main__':
    main()
