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

export function generateKeyValue(key: string, type: KeyValueTypes, parent?: KeyValue): KeyValue {
  return {
    key,
    type,
    members: {},
    typeParameters: [],
    methodParams: [],
    sameName: [],
    exportNames: [],
    constructorParams: [],
    parent
  };
}

export function isDeclarationFile(fileName: string): boolean {
  return fileName.endsWith('.d.ts') || fileName.endsWith('.d.ets');
}

// ArkTS component structs are parsed as classes after preserving their decorators.
export function removeArktsTwoContent(content: string): string {
  const staticBlock = /\/\*\*\*\s*if arkts (1\.2|static)\s*\*\/[\s\S]*?\/\*\*\*\s*endif\s*\*\//g;
  return content.replace(/\bstruct\s+/g, ' class ').replace(staticBlock, '');
}

export function createDeclarationSourceFile(filePath: string): ts.SourceFile {
  const content = fs.readFileSync(filePath, 'utf8');
  return ts.createSourceFile(filePath, removeArktsTwoContent(content), ts.ScriptTarget.Latest, true);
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
