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

const fs = require('fs');
const path = require('path');

function inferKind(filePath) {
  if (filePath.includes('@internal/component/ets')) {
    return 'global';
  }
  if (path.basename(filePath).startsWith('@ohos.arkui.UIContext')) {
    return 'ui-context';
  }
  return 'module';
}

function moduleNameFromPath(filePath) {
  let name = path.basename(filePath).replace(/\.d\.(ts|ets)$/, '');
  if (name.startsWith('@ohos.')) {
    name = name.substring('@ohos.'.length);
  }
  return name;
}

function createArtifact(filePath, kind, index, output) {
  const requestName = kind === 'module' ? moduleNameFromPath(filePath) : `wearable.mock.${index}`;
  const parts = output ? output.split('/') : requestName.toLowerCase().split('.');
  const outputName = parts[parts.length - 1];
  const installDir = path.posix.join('etc/abc', ...parts.slice(0, -1));
  return {
    index,
    requestName,
    jsPath: `wearable_mock/js/${index}.js`,
    outputName,
    installDir,
    abcPath: path.posix.join(installDir, `${outputName}.abc`)
  };
}

function createManifestArtifact(entry, index) {
  if (entry === null || (typeof entry !== 'string' && typeof entry !== 'object')) {
    throw new Error(`Component declaration path is required at index ${index}`);
  }
  const filePath = typeof entry === 'string' ? entry : entry.path;
  if (!filePath) {
    throw new Error(`Component declaration path is required at index ${index}`);
  }
  const output = typeof entry === 'string' ? undefined : entry.output;
  if (output !== undefined && typeof output !== 'string') {
    throw new Error(`Invalid module output path for ${filePath}: expected a string`);
  }
  const kind = typeof entry === 'string' ? inferKind(filePath) : entry.kind || inferKind(filePath);
  // Object entries feed GN. Standalone string entries are also supported by the host generator.
  if (typeof entry !== 'string' && path.basename(filePath).startsWith('@ohos.arkui.advanced.') &&
      output === undefined) {
    throw new Error(`Missing output for advanced module ${filePath}`);
  }
  if (output !== undefined && kind !== 'module') {
    throw new Error(`Only modules can specify output: ${filePath}`);
  }
  return {
    ...createArtifact(filePath, kind, index, output),
    kind
  };
}

function validateModuleOutput(artifact, output) {
  const parts = typeof output === 'string' ? output.split('/') : [];
  if (output !== undefined && (typeof output !== 'string' || !output || path.posix.isAbsolute(output) ||
      parts.some(part => !part || part === '.' || part === '..'))) {
    throw new Error(`Invalid module output path for ${artifact.requestName}: ${output}`);
  }
  const expectedName = artifact.requestName.split('.').pop().toLowerCase();
  if (artifact.outputName !== expectedName) {
    throw new Error(
      `${artifact.requestName} outputName ${artifact.outputName} must equal ${expectedName}`
    );
  }
  const expectedOutput = `arkui/advanced/${expectedName}`;
  if (output !== undefined && output !== expectedOutput) {
    throw new Error(`${artifact.requestName} output ${output} must equal ${expectedOutput}`);
  }
}

function validateManifestPlan(entries, plan) {
  const requestNames = new Set();
  const installPaths = new Set();
  plan.forEach(artifact => {
    if (artifact.kind !== 'module') {
      return;
    }
    if (requestNames.has(artifact.requestName)) {
      throw new Error(`Duplicate module requestName: ${artifact.requestName}`);
    }
    requestNames.add(artifact.requestName);
    if (installPaths.has(artifact.abcPath)) {
      throw new Error(`Duplicate ABC install path: ${artifact.abcPath}`);
    }
    installPaths.add(artifact.abcPath);
    validateModuleOutput(artifact, entries[artifact.index].output);
  });
}

function selectsFrontend(entry, frontend, index) {
  const selected = entry?.frontend;
  if (selected === undefined) {
    return true;
  }
  if (!Array.isArray(selected) || !selected.length || new Set(selected).size !== selected.length ||
      selected.some(name => name !== 'dynamic' && name !== 'static')) {
    throw new Error(`Invalid frontend at manifest index ${index}: expected unique dynamic or static entries`);
  }
  return selected.includes(frontend);
}

function createManifestPlan(entries) {
  if (!Array.isArray(entries)) {
    throw new Error('Component manifest must be a JSON array');
  }
  // GN numbers payloads by their original position, even across Static-only entries.
  const plan = entries.flatMap((entry, index) =>
    selectsFrontend(entry, 'dynamic', index) ? [createManifestArtifact(entry, index)] : []);
  validateManifestPlan(entries, plan);
  return plan;
}

function readManifest(manifestPath) {
  return createManifestPlan(JSON.parse(fs.readFileSync(manifestPath, 'utf8')));
}

if (require.main === module) {
  const args = process.argv.slice(2);
  if (args.length !== 2 || args[0] !== '--component-manifest') {
    throw new Error('Usage: node manifest_plan.js --component-manifest <path>');
  }
  process.stdout.write(`${JSON.stringify(readManifest(args[1]), null, 2)}\n`);
}

module.exports = {
  selectsFrontend,
  createArtifact,
  createManifestPlan,
  readManifest
};
