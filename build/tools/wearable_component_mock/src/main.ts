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

import fs from 'fs';
import path from 'path';
import {
  createDeclarationSourceFile,
  findSourceRoot,
  generateKeyValue,
  resolveDeclarationPath,
  writeDepfile,
  writeTextFile
} from './common/commonUtils';
import { getSourceFileAssembly } from './declaration-node/sourceFileElementsAssembly';
import { generateContent } from './generate/generateContent';
import { generateBootstrap, generateLazyPayload } from './generate/generateLazy';
import { generateIndex, moduleFileName } from './generate/generateIndex';
import { ComponentKind, ComponentSpec, KeyValueTypes, ManifestEntry, ManifestOptions, MockBuffer } from './types';

const { createArtifact, createManifestPlan } = require('../manifest_plan.js');

const IDENTIFIER = /^[A-Za-z_$][A-Za-z0-9_$]*$/;

function inferComponentKind(filePath: string): ComponentKind {
  if (filePath.includes('@internal/component/ets')) {
    return 'global';
  }
  if (path.basename(filePath).startsWith('@ohos.arkui.UIContext')) {
    return 'ui-context';
  }
  return 'module';
}

function inferComponentName(filePath: string): string {
  let stem = path.basename(filePath);
  for (const suffix of ['.d.ets', '.d.ts']) {
    if (stem.endsWith(suffix)) {
      stem = stem.substring(0, stem.length - suffix.length);
      break;
    }
  }
  stem = stem.split('.').pop() || stem;
  if (filePath.includes('@internal/component/ets')) {
    return stem.split('_').map(part => part.charAt(0).toUpperCase() + part.substring(1)).join('');
  }
  return stem;
}

function normalizeManifestEntry(entry: string | ManifestEntry, sourceRoot: string): ComponentSpec {
  const filePath = typeof entry === 'string' ? entry : entry.path;
  if (!filePath) {
    throw new Error('Component declaration path is required');
  }
  const kind = typeof entry === 'string' ?
    inferComponentKind(filePath) : entry.kind || inferComponentKind(filePath);
  const component = typeof entry === 'string' ?
    inferComponentName(filePath) : entry.name || inferComponentName(filePath);
  if (!['global', 'module', 'ui-context'].includes(kind)) {
    throw new Error(`Unsupported component kind: ${kind}`);
  }
  if (!IDENTIFIER.test(component)) {
    throw new Error(`Invalid component name in manifest: ${component}`);
  }
  const options: ManifestOptions = typeof entry === 'string' ? {} : {
    skip: entry.skip,
    only: entry.only
  };
  return {
    kind,
    path: resolveDeclarationPath(filePath, sourceRoot),
    component,
    options,
    inferFromDeclaration: kind === 'global' && (typeof entry === 'string' || !entry.name)
  };
}

export function loadComponentManifest(manifestPath: string, sourceRoot: string): ComponentSpec[] {
  const manifest = JSON.parse(fs.readFileSync(manifestPath, 'utf8'));
  const plan = createManifestPlan(manifest);
  return manifest.map((entry: string | ManifestEntry, index: number) => {
    const spec = normalizeManifestEntry(entry, sourceRoot);
    spec.artifact = plan[index];
    return spec;
  });
}

function inferGlobalComponentName(mockBuffer: MockBuffer): string {
  const members = mockBuffer.contents.members;
  const candidates = Object.keys(members).map(key => members[key]).filter(record => {
    return record.type === KeyValueTypes.VARIABLE && record.typeText === `${record.key}Interface` &&
      members[record.typeText]?.type === KeyValueTypes.INTERFACE;
  });
  if (candidates.length !== 1) {
    throw new Error(`Cannot infer global component name from ${mockBuffer.rawFilePath}; specify "name" in manifest`);
  }
  return candidates[0].key;
}

export function initialTypeFile(spec: ComponentSpec): MockBuffer {
  const sourceFile = createDeclarationSourceFile(spec.path);
  const mockBuffer: MockBuffer = {
    rawFilePath: spec.path,
    sourceFile,
    contents: generateKeyValue('', KeyValueTypes.FILE),
    kind: spec.kind,
    component: spec.component,
    options: spec.options,
    artifact: spec.artifact
  };
  getSourceFileAssembly(sourceFile, mockBuffer);
  if (spec.inferFromDeclaration) {
    mockBuffer.component = inferGlobalComponentName(mockBuffer);
  }
  return mockBuffer;
}

export function generateMockBundle(
  specs: ComponentSpec[],
  sourceRoot: string,
  outputPath: string,
  depfilePath?: string
): string {
  const buffers = specs.map((spec, index) => {
    try {
      return initialTypeFile({
        ...spec,
        artifact: spec.artifact || createArtifact(spec.path, spec.kind, index)
      });
    } catch (error) {
      throw new Error(`${spec.path}: ${error instanceof Error ? error.message : error}`);
    }
  });
  const hasGlobal = specs.some(spec => spec.kind === 'global');
  const commonPath = hasGlobal ?
    path.join(sourceRoot, 'interface/sdk-js/api/@internal/component/ets/common.d.ts') : undefined;
  const commonBuffer = commonPath ? initialTypeFile({
    kind: 'global',
    path: commonPath,
    component: 'CommonMethod',
    options: {}
  }) : undefined;
  const lines = generateContent(buffers, commonBuffer);
  const content = lines.join('\n');
  writeTextFile(outputPath, content);
  writeDepfile(depfilePath, outputPath, specs.map(spec => spec.path), commonPath);
  return content;
}

export interface LazyPayloadArtifact {
  index: number;
  requestName: string;
  outputName: string;
  installDir: string;
  abcPath: string;
  jsPath: string;
  content: string;
}

export interface MockArtifacts {
  bootstrap: string;
  payloads: LazyPayloadArtifact[];
}

function removeMockArtifacts(specs: ComponentSpec[], outputPath: string, depfilePath?: string): void {
  const files = [outputPath, path.join(path.dirname(outputPath), 'napi/index.js')];
  if (depfilePath) {
    files.push(depfilePath);
  }
  specs.forEach((spec, index) => {
    if (spec.kind !== 'module') {
      return;
    }
    const artifact = spec.artifact || createArtifact(spec.path, spec.kind, index);
    files.push(path.join(path.dirname(outputPath), artifact.jsPath));
    files.push(path.join(path.dirname(outputPath), `napi/${moduleFileName(artifact.requestName)}.js`));
  });
  const failures: string[] = [];
  files.forEach(file => {
    try {
      fs.rmSync(file, { force: true });
    } catch (error) {
      failures.push(file);
    }
  });
  if (failures.length > 0) {
    throw new Error(`Failed to remove incomplete Wearable mock outputs: ${failures.join(', ')}`);
  }
}

function writeLazyPayload(buffer: MockBuffer, outputDir: string): LazyPayloadArtifact {
  const artifact = buffer.artifact;
  if (!artifact) {
    throw new Error(`Missing lazy artifact for ${buffer.component}`);
  }
  const content = ((): string => {
    try {
      return generateLazyPayload(buffer);
    } catch (error) {
      throw new Error(`${buffer.rawFilePath}: ${error instanceof Error ? error.message : error}`);
    }
  })();
  writeTextFile(path.join(outputDir, artifact.jsPath), content);
  writeTextFile(path.join(outputDir, `napi/${moduleFileName(artifact.requestName)}.js`), content);
  return { ...artifact, content };
}

export function generateMockArtifacts(
  specs: ComponentSpec[],
  sourceRoot: string,
  outputPath: string,
  depfilePath?: string
): MockArtifacts {
  try {
  const buffers = specs.map((spec, index) => {
    return initialTypeFile({
      ...spec,
      artifact: spec.artifact || createArtifact(spec.path, spec.kind, index)
    });
  });
  const eagerBuffers = buffers.filter(buffer => buffer.kind !== 'module');
  const lazyBuffers = buffers.filter(buffer => buffer.kind === 'module');
  if (eagerBuffers.length === 0) {
    throw new Error('Global component declarations are required');
  }
  const hasGlobal = specs.some(spec => spec.kind === 'global');
  const commonPath = hasGlobal ?
    path.join(sourceRoot, 'interface/sdk-js/api/@internal/component/ets/common.d.ts') : undefined;
  const commonBuffer = commonPath ? initialTypeFile({
    kind: 'global',
    path: commonPath,
    component: 'CommonMethod',
    options: {}
  }) : undefined;
  const outputDir = path.dirname(outputPath);
  const bootstrap = generateBootstrap(eagerBuffers, commonBuffer);
  const indexLines = generateIndex(buffers);
  writeTextFile(outputPath, bootstrap);
  // Keep the Wiki-style registry separate: native NAPI loads each default-export ABC on demand.
  const indexPath = path.join(outputDir, 'napi/index.js');
  writeTextFile(indexPath, ['// Generated by wearable_component_mock. Do not edit.', ...indexLines, ''].join('\n'));
  const payloads = lazyBuffers.map(buffer => writeLazyPayload(buffer, outputDir));
  writeDepfile(depfilePath, outputPath, specs.map(spec => spec.path), commonPath);
  return { bootstrap, payloads };
  } catch (error) {
    removeMockArtifacts(specs, outputPath, depfilePath);
    throw error;
  }
}

function argumentMap(args: string[]): Map<string, string> {
  const result = new Map<string, string>();
  for (let index = 0; index < args.length; index += 2) {
    if (!args[index].startsWith('--') || index + 1 >= args.length) {
      throw new Error(`Invalid argument: ${args[index]}`);
    }
    result.set(args[index], args[index + 1]);
  }
  return result;
}

export function main(): void {
  try {
    const args = argumentMap(process.argv.slice(2));
    const manifestPath = args.get('--component-manifest');
    const outputPath = args.get('--output');
    if (!manifestPath || !outputPath) {
      throw new Error('--component-manifest and --output are required');
    }
    const sourceRoot = args.get('--source-root') || findSourceRoot();
    const specs = loadComponentManifest(manifestPath, sourceRoot);
    generateMockArtifacts(specs, sourceRoot, outputPath, args.get('--depfile'));
  } catch (error) {
    console.error(error instanceof Error ? error.message : error);
    process.exitCode = 1;
  }
}

if (require.main === module) {
  main();
}
