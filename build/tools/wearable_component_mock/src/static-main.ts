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
import { writeTextFile } from './common/commonUtils';
import { generateStaticModule, StaticModuleResult } from './generate/generateStatic';
import { ManifestEntry } from './types';

interface StaticManifestEntry extends ManifestEntry {
  output?: string;
}

interface PlannedModule {
  declarationPath: string;
  outputPath: string;
}

const EXPECTED_MODULES = 32;

function parseArguments(args: string[]): Map<string, string> {
  const supported = new Set(['--component-manifest', '--source-root', '--output-dir', '--depfile', '--output']);
  const result = new Map<string, string>();
  for (let index = 0; index < args.length; index += 2) {
    const option = args[index];
    const value = args[index + 1];
    if (!supported.has(option)) {
      throw new Error(`Unknown or positional argument "${option}"; expected --component-manifest, ` +
        `--source-root, --output-dir and optional --depfile`);
    }
    if (value === undefined || value.startsWith('--')) {
      throw new Error(`Missing value for ${option}`);
    }
    if (result.has(option)) {
      throw new Error(`Duplicate argument ${option}`);
    }
    result.set(option, value);
  }
  if (result.has('--output-dir') && result.has('--output')) {
    throw new Error('Use --output-dir only; --output is a legacy alias and cannot be combined with it');
  }
  return result;
}

function readManifest(manifestPath: string): StaticManifestEntry[] {
  let parsed: unknown;
  try {
    parsed = JSON.parse(fs.readFileSync(manifestPath, 'utf8'));
  } catch (error) {
    throw new Error(`Cannot read component manifest ${manifestPath}: ` +
      `${error instanceof Error ? error.message : String(error)}`);
  }
  if (!Array.isArray(parsed)) {
    throw new Error(`Component manifest must be a JSON array: ${manifestPath}`);
  }
  return parsed as StaticManifestEntry[];
}

function planModules(entries: StaticManifestEntry[], sourceRoot: string, outputDir: string): PlannedModule[] {
  const plans: PlannedModule[] = [];
  const declarations = new Map<string, number>();
  const outputs = new Map<string, number>();
  entries.forEach((entry, index) => {
    if (!entry || typeof entry !== 'object' || Array.isArray(entry)) {
      throw new Error(`Invalid manifest entry at index ${index}: expected an object`);
    }
    if (typeof entry.path !== 'string' || !entry.path) {
      throw new Error(`Manifest entry at index ${index} requires a non-empty string path`);
    }
    if (!Object.prototype.hasOwnProperty.call(entry, 'output')) {
      return;
    }
    if (typeof entry.output !== 'string' || !entry.output) {
      throw new Error(`Manifest output at index ${index} must be a non-empty string`);
    }
    const base = path.basename(entry.path);
    if (!base.endsWith('.d.ets') || base === '.d.ets') {
      throw new Error(`Unsupported advanced declaration at index ${index}: ${entry.path}; expected a .d.ets basename`);
    }
    const declarationName = `${base.substring(0, base.length - '.d.ets'.length)}.static.d.ets`;
    const outputName = `${base.substring(0, base.length - '.d.ets'.length)}.ets`;
    const declarationPath = path.resolve(sourceRoot, 'interface', 'sdk-js', 'api', declarationName);
    const outputPath = path.resolve(outputDir, outputName);
    if (declarations.has(declarationPath)) {
      throw new Error(`Duplicate Static declaration for manifest indexes ` +
        `${declarations.get(declarationPath)} and ${index}: ${declarationPath}`);
    }
    if (outputs.has(outputPath)) {
      throw new Error(`Duplicate mock output for manifest indexes ${outputs.get(outputPath)} and ${index}: ` +
        `${outputPath}`);
    }
    declarations.set(declarationPath, index);
    outputs.set(outputPath, index);
    plans.push({ declarationPath, outputPath });
  });
  if (plans.length !== EXPECTED_MODULES) {
    throw new Error(`Expected exactly ${EXPECTED_MODULES} manifest entries with output, found ${plans.length}`);
  }
  return plans;
}

function assertRegularInput(filePath: string): void {
  let stat: fs.Stats;
  try {
    stat = fs.lstatSync(filePath);
  } catch (error) {
    throw new Error(`Missing Static declaration: ${filePath}`);
  }
  if (stat.isSymbolicLink() || !stat.isFile()) {
    throw new Error(`Static declaration must be a regular non-symlink file: ${filePath}`);
  }
}

function existingStat(filePath: string): fs.Stats | undefined {
  try {
    return fs.lstatSync(filePath);
  } catch (error) {
    if ((error as NodeJS.ErrnoException).code === 'ENOENT') {
      return undefined;
    }
    throw error;
  }
}

function prepareOutputDirectory(outputDir: string): void {
  const existing = existingStat(outputDir);
  if (existing) {
    if (existing.isSymbolicLink() || !existing.isDirectory()) {
      throw new Error(`Output directory must be a real non-symlink directory: ${outputDir}`);
    }
    return;
  }
  fs.mkdirSync(outputDir, { recursive: true });
  const stat = fs.lstatSync(outputDir);
  if (stat.isSymbolicLink() || !stat.isDirectory()) {
    throw new Error(`Could not create a real output directory: ${outputDir}`);
  }
}

function assertSafeDestination(filePath: string): void {
  const stat = existingStat(filePath);
  if (!stat) {
    return;
  }
  if (stat.isSymbolicLink() || !stat.isFile()) {
    throw new Error(`Refusing to overwrite non-regular or symlink destination: ${filePath}`);
  }
}

function escapeDepfilePath(filePath: string): string {
  return path.resolve(filePath).replace(/\\/g, '\\\\').replace(/ /g, '\\ ').replace(/#/g, '\\#').replace(/\$/g, '$$$$');
}

function writeDepfile(depfilePath: string, results: Array<{ result: StaticModuleResult; outputPath: string }>): void {
  const targets = results.map(item => escapeDepfilePath(item.outputPath));
  const dependencies = new Set<string>();
  results.forEach(item => item.result.dependencies.forEach(dependency => dependencies.add(dependency)));
  const inputs = Array.from(dependencies).sort().map(escapeDepfilePath);
  writeTextFile(depfilePath, `${targets.join(' ')}: ${inputs.join(' ')}\n`);
}

function removeFailedPublications(paths: string[]): string[] {
  const errors: string[] = [];
  paths.forEach(filePath => {
    try {
      const stat = existingStat(filePath);
      if (!stat) {
        return;
      }
      if (stat.isSymbolicLink() || stat.isFile()) {
        fs.unlinkSync(filePath);
      } else {
        errors.push(`not a removable file: ${filePath}`);
      }
    } catch (error) {
      errors.push(`${filePath}: ${error instanceof Error ? error.message : String(error)}`);
    }
  });
  return errors;
}

export function generateStaticMocks(
  manifestPath: string,
  sourceRoot: string,
  outputDir: string,
  depfilePath?: string
): StaticModuleResult[] {
  const resolvedManifest = path.resolve(manifestPath);
  const resolvedRoot = path.resolve(sourceRoot);
  const resolvedOutput = path.resolve(outputDir);
  const plans = planModules(readManifest(resolvedManifest), resolvedRoot, resolvedOutput);
  plans.forEach(plan => assertRegularInput(plan.declarationPath));
  prepareOutputDirectory(resolvedOutput);
  plans.forEach(plan => assertSafeDestination(plan.outputPath));
  if (depfilePath) {
    assertSafeDestination(path.resolve(depfilePath));
  }

  // Generate and validate every module before writing any of them.
  const generated = plans.map(plan => ({
    result: generateStaticModule(plan.declarationPath, resolvedRoot),
    outputPath: plan.outputPath
  }));
  try {
    generated.forEach(item => writeTextFile(item.outputPath, item.result.content));
    if (depfilePath) {
      writeDepfile(path.resolve(depfilePath), generated);
    }
  } catch (error) {
    const outputs = generated.map(item => item.outputPath);
    if (depfilePath) {
      outputs.push(path.resolve(depfilePath));
    }
    const cleanupErrors = removeFailedPublications(outputs);
    const cleanup = cleanupErrors.length ? `; cleanup errors: ${cleanupErrors.join('; ')}` : '';
    throw new Error(`Failed to publish generated Static modules; all declared outputs were invalidated: ` +
      `${error instanceof Error ? error.message : String(error)}${cleanup}`);
  }
  return generated.map(item => item.result);
}

export function main(): void {
  try {
    const args = parseArguments(process.argv.slice(2));
    const manifestPath = args.get('--component-manifest');
    const sourceRoot = args.get('--source-root');
    const outputDir = args.get('--output-dir') || args.get('--output');
    if (!manifestPath || !sourceRoot || !outputDir) {
      throw new Error('Required arguments: --component-manifest <path> --source-root <OpenHarmony-root> ' +
        '--output-dir <directory> [--depfile <path>]');
    }
    generateStaticMocks(manifestPath, sourceRoot, outputDir, args.get('--depfile'));
  } catch (error) {
    console.error(error instanceof Error ? error.message : String(error));
    process.exitCode = 1;
  }
}

if (require.main === module) {
  main();
}
