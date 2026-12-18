/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

'use strict';

const assert = require('assert');
const fs = require('fs');
const os = require('os');
const path = require('path');

assert(process.env.WEARABLE_STATIC_GENERATOR_ENTRY,
  'WEARABLE_STATIC_GENERATOR_ENTRY must point to dist/static-main.js');
assert(process.env.WEARABLE_STATIC_MANIFEST, 'WEARABLE_STATIC_MANIFEST must point to components.json');
assert(process.env.OHOS_ROOT, 'OHOS_ROOT must point to the OpenHarmony root');
const generator = require(process.env.WEARABLE_STATIC_GENERATOR_ENTRY);
const manifest = process.env.WEARABLE_STATIC_MANIFEST;
const sourceRoot = process.env.OHOS_ROOT;
const entries = JSON.parse(fs.readFileSync(manifest, 'utf8')).filter(entry => entry.output);
assert.strictEqual(entries.length, 32);

function outputNames() {
  return entries.map(entry => path.basename(entry.path).replace(/\.d\.ets$/, '.ets'));
}

function assertFailClosedWriteFailure(kind, output, depfile, originalWrite) {
  try {
    fs.writeFileSync = function (filePath, ...args) {
      const isModuleFailure = kind === 'module' &&
        path.basename(filePath) === '@ohos.arkui.advanced.ChipV2.ets';
      const isDepfileFailure = kind === 'depfile' && path.resolve(filePath) === depfile;
      if (isModuleFailure || isDepfileFailure) {
        throw new Error(`injected ${kind} write failure`);
      }
      return originalWrite.call(fs, filePath, ...args);
    };
    assert.throws(
      () => generator.generateStaticMocks(manifest, sourceRoot, output, depfile),
      /injected .* write failure/
    );
    for (const name of outputNames()) {
      assert.strictEqual(fs.existsSync(path.join(output, name)), false,
        `${kind}: failed publication must not leave ${name}`);
    }
    assert.strictEqual(fs.existsSync(depfile), false, `${kind}: stale depfile must be removed`);
  } finally {
    fs.writeFileSync = originalWrite;
  }
}

function runFailure(kind) {
  const temp = fs.mkdtempSync(path.join(os.tmpdir(), `wearable-static-${kind}-`));
  const output = path.join(temp, 'generated');
  const depfile = path.join(temp, 'generated.d');
  const originalWrite = fs.writeFileSync;
  try {
    fs.mkdirSync(output, { recursive: true });
    for (const name of outputNames()) {
      fs.writeFileSync(path.join(output, name), 'old output\n');
    }
    fs.writeFileSync(depfile, 'old depfile\n');

    assertFailClosedWriteFailure(kind, output, depfile, originalWrite);

    const result = generator.generateStaticMocks(manifest, sourceRoot, output, depfile);
    assert.strictEqual(result.length, 32);
    for (const name of outputNames()) {
      assert.notStrictEqual(fs.readFileSync(path.join(output, name), 'utf8'), 'old output\n');
    }
    assert.strictEqual(fs.existsSync(depfile), true);
    console.log(`ok - ${kind} write failure removes all outputs and retry succeeds`);
  } finally {
    fs.writeFileSync = originalWrite;
    fs.rmSync(temp, { recursive: true, force: true });
  }
}

runFailure('module');
runFailure('depfile');
console.log('# PASS - generated Static publication failures are fail closed');
