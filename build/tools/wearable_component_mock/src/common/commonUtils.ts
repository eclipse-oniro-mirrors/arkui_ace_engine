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
import ts from 'typescript';
import { KeyValue, KeyValueTypes, ManifestOptions, Members } from '../types';

// Only known declaration problems can be recovered. Never mask I/O, configuration or generator errors.
export class DeclarationError extends Error {}

// CLI runs collect a deduplicated report. Library calls do not keep state between builds.
let recoveries: Set<string> | undefined;

export function startGenerationReport(): void {
  recoveries = new Set();
}

export function recoverDeclaration(error: unknown, node: ts.Node | string, action: string): void {
  if (!(error instanceof DeclarationError) || process.env.WEARABLE_MOCK_STRICT === '1') {
    throw error;
  }
  let location: string;
  if (typeof node === 'string') {
    location = node;
  } else {
    const source = node.getSourceFile();
    const position = source.getLineAndCharacterOfPosition(node.getStart(source));
    location = `${source.fileName}:${position.line + 1}:${position.character + 1}`;
  }
  const reason = error.message.startsWith(location + ':') ? error.message : `${location}: ${error.message}`;
  const message = `[WearableMock][WARN] ${reason.replace(/;+$/, '')}; ${action}`;
  if (!recoveries?.has(message)) {
    recoveries?.add(message);
    console.warn(message);
  }
}

export function reportGeneration(frontend: string, generated?: number): void {
  if (recoveries?.size) {
    const status = generated === undefined ? 'failed' : `completed (${generated} entries)`;
    console.warn(`[WearableMock] ${frontend} generation ${status}, ` +
      `${recoveries.size} distinct recovery warnings`);
  }
  recoveries = undefined;
}

export function generateKeyValue(key: string, type: KeyValueTypes, parent?: KeyValue): KeyValue {
  return {
    key,
    type,
    members: Object.create(null),
    typeParameters: [],
    methodParams: [],
    sameName: [],
    exportNames: [],
    parent
  };
}

export function isDeclarationFile(fileName: string): boolean {
  return fileName.endsWith('.d.ts') || fileName.endsWith('.d.ets') || fileName.endsWith('.d.ats');
}

const STRUCT_DECLARATION = /\bstruct(?=\s+[A-Za-z_$][\w$]*\s*[\x7b<])/g;

// ArkTS component structs are parsed as classes after preserving their decorators.
export function normalizeArktsStructs(content: string): string {
  return content.replace(STRUCT_DECLARATION, 'class ');
}

export function removeArktsTwoContent(content: string): string {
  const staticBlock = /\/\*\*\*\s*if arkts (1\.2|static)\s*\*\/[\s\S]*?\/\*\*\*\s*endif\s*\*\//g;
  return normalizeArktsStructs(content.replace(staticBlock, ''));
}

export function createDeclarationSourceFile(filePath: string): ts.SourceFile {
  const content = fs.readFileSync(filePath, 'utf8');
  return ts.createSourceFile(filePath, removeArktsTwoContent(content), ts.ScriptTarget.Latest, true);
}

export function getParseDiagnostics(source: ts.SourceFile): ts.Diagnostic[] {
  return (source as ts.SourceFile & { parseDiagnostics?: ts.Diagnostic[] }).parseDiagnostics || [];
}

// A missing closing brace can report an error on the *next* declaration's first token.
// Reparse the selected statement in isolation only when the original parser recovered from errors.
export function validateDeclarationSyntax(statement: ts.Statement): void {
  const source = statement.getSourceFile();
  if (!getParseDiagnostics(source).length) {
    return;
  }
  const isolated = ts.createSourceFile(source.fileName, statement.getText(source), ts.ScriptTarget.Latest);
  const first = getParseDiagnostics(isolated)[0];
  if (first) {
    const offset = statement.getStart(source) + (first.start || 0);
    const location = source.getLineAndCharacterOfPosition(offset);
    throw new DeclarationError(`${source.fileName}:${location.line + 1}:${location.character + 1}: ` +
      ts.flattenDiagnosticMessageText(first.messageText, ' '));
  }
}

export function isArktsOne(node: ts.Node, sourceFile: ts.SourceFile): boolean {
  const jsDocNode = (node as ts.Node & { jsDoc?: ts.JSDoc[] }).jsDoc;
  if (!jsDocNode) {
    return true;
  }
  const staticTag = /\*\s*@since\s*.*(static|staticonly)\b/i;
  const dynamicTag = /\*\s*@since\s*.*(dynamic|dynamiconly)\b/i;
  for (const element of jsDocNode) {
    const text = sourceFile.text.substring(element.pos, element.end);
    if (text.includes('@arkts 1.2') || staticTag.test(text) && !dynamicTag.test(text)) {
      return false;
    }
  }
  return true;
}

export function validateComponentExports(filePath: string, names: Set<string>, required?: string[]): void {
  if (required === undefined) {
    const match = /^@ohos\.arkui\.advanced\.([\w$]+)(?:\.static)?\.d\.(?:ets|ats)$/.exec(path.basename(filePath));
    if (!match) {
      return;
    }
    required = [match[1]];
  }
  if (!Array.isArray(required) || !required.length || new Set(required).size !== required.length ||
      required.some(name => typeof name !== 'string' || !/^[A-Za-z_$][\w$]*$/.test(name))) {
    throw new Error(`${filePath}: requiredExports must contain unique component names`);
  }
  required.forEach(name => {
    if (!names.has(name)) {
      throw new Error(`${filePath}: missing exported component "${name}"`);
    }
  });
}

// Never copy executable SDK initializers into a mock.
export function literalInitializer(declaration: ts.VariableDeclaration, source: ts.SourceFile): string | undefined {
  const value = declaration.initializer;
  if (!value) {
    if (!declaration.type) {
      throw new DeclarationError(`${source.fileName}: missing type for ${declaration.name.getText(source)}`);
    }
    return undefined;
  }
  if (ts.isNumericLiteral(value) || ts.isStringLiteral(value) || value.kind === ts.SyntaxKind.TrueKeyword ||
      value.kind === ts.SyntaxKind.FalseKeyword || (ts.isPrefixUnaryExpression(value) &&
      (value.operator === ts.SyntaxKind.MinusToken || value.operator === ts.SyntaxKind.PlusToken) &&
      ts.isNumericLiteral(value.operand))) {
    return value.getText(source);
  }
  throw new DeclarationError(`${source.fileName}: unsupported initializer for ${declaration.name.getText(source)}`);
}

export function decoratorName(decorator: ts.Decorator, source: ts.SourceFile): string {
  const expression = decorator.expression;
  return (ts.isCallExpression(expression) ? expression.expression : expression).getText(source);
}

export function hasModifier(node: ts.Node, kind: ts.SyntaxKind): boolean {
  return !!node.modifiers?.some(modifier => modifier.kind === kind);
}

export function getDeclarationName(node: ts.Node, sourceFile: ts.SourceFile): string {
  if (ts.isIdentifier(node) || ts.isStringLiteral(node) || ts.isNumericLiteral(node)) {
    return node.text;
  }
  return node.getText(sourceFile);
}

export function findSourceRoot(startPath = process.cwd()): string {
  let candidate = path.resolve(startPath);
  while (true) {
    if (fs.existsSync(path.join(candidate, 'interface', 'sdk-js', 'api'))) {
      return candidate;
    }
    const parent = path.dirname(candidate);
    if (parent === candidate) {
      throw new Error('Cannot find OpenHarmony root; pass --source-root explicitly');
    }
    candidate = parent;
  }
}

export function resolveDeclarationPath(declarationPath: string, sourceRoot: string): string {
  if (declarationPath.startsWith('//')) {
    return path.resolve(sourceRoot, declarationPath.substring(2));
  }
  return path.resolve(declarationPath);
}

export function skipSymbol(name: string, options: ManifestOptions): boolean {
  if (options.only && !options.only.includes(name)) {
    return true;
  }
  return !!options.skip?.includes(name);
}

export function moduleNameFromPath(filePath: string): string {
  let name = path.basename(filePath).split('.d.')[0];
  if (name.startsWith('@ohos.')) {
    name = name.substring('@ohos.'.length);
  }
  return name;
}

export function writeTextFile(filePath: string, content: string): void {
  fs.mkdirSync(path.dirname(filePath), { recursive: true });
  fs.writeFileSync(filePath, content, 'utf8');
}

// Only prune files owned by this generator. Output directories can also contain unrelated build products.
export function pruneGeneratedFiles(directory: string, pattern: RegExp, expected: Set<string>, marker: string): void {
  if (!fs.existsSync(directory) || !fs.lstatSync(directory).isDirectory()) {
    return;
  }
  for (const entry of fs.readdirSync(directory, { withFileTypes: true })) {
    if (!entry.isFile() || !pattern.test(entry.name) || expected.has(entry.name)) {
      continue;
    }
    const file = path.join(directory, entry.name);
    if (fs.readFileSync(file, 'utf8').split('\n').includes(marker)) {
      fs.unlinkSync(file);
    }
  }
}

export function writeDepfile(
  depfilePath: string | undefined,
  outputPath: string,
  declarationPaths: string[],
  commonPath?: string
): void {
  if (!depfilePath) {
    return;
  }
  const dependencies = commonPath ? [commonPath, ...declarationPaths] : declarationPaths;
  const output = path.relative(process.cwd(), path.resolve(outputPath)).replace(/ /g, '\\ ');
  const inputs = dependencies.map(item => path.resolve(item).replace(/ /g, '\\ '));
  writeTextFile(depfilePath, `${output}: ${inputs.join(' ')}\n`);
}

export function splitTopLevel(source: string, delimiter: string): string[] {
  const result: string[] = [];
  const pairs: Record<string, string> = { ')': '(', ']': '[', '}': '{', '>': '<' };
  const depths: Record<string, number> = { '(': 0, '[': 0, '{': 0, '<': 0 };
  let start = 0;
  for (let index = 0; index < source.length; index++) {
    const char = source[index];
    if (Object.prototype.hasOwnProperty.call(depths, char)) {
      depths[char]++;
    } else if (pairs[char] && depths[pairs[char]] > 0) {
      depths[pairs[char]]--;
    } else if (char === delimiter && Object.keys(depths).every(key => depths[key] === 0)) {
      result.push(source.substring(start, index));
      start = index + 1;
    }
  }
  result.push(source.substring(start));
  return result;
}

export function primaryReturnType(returnType: string): string {
  const candidates = splitTopLevel(returnType, '|').map(item => item.trim()).filter(item => {
    return item && item !== 'undefined' && item !== 'null';
  });
  return candidates[0] || 'undefined';
}

export function uniqueNames(members: Members): string[] {
  const names: string[] = [];
  Object.keys(members).forEach(key => {
    if (!names.includes(key)) {
      names.push(key);
    }
  });
  return names;
}
