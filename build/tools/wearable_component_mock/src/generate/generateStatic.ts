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
import { getParseDiagnostics, validatePublicSpecifier } from './static/astUtils';
import { emitAdapters } from './static/adapters';
import { collectExportedNames, loadContext, validateMainStatements } from './static/context';
import { emitClass, emitEnum, emitExportList, emitFunction, emitTypeDeclaration, sortClasses } from './static/emit';
import { emitImports } from './static/imports';
import { DeclarationContext, GeneratorContext, StaticModuleResult } from './static/types';

const GENERATED_COPYRIGHT = `/*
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
 */`;

function createContext(declarationPath: string, sourceRoot: string, componentName: string): GeneratorContext {
  const ctx = {
    declarationPath,
    sourceRoot,
    componentName,
    contexts: new Map<string, DeclarationContext>(),
    dependencies: new Set<string>(),
    adapters: new Map(),
    additionalImports: new Map<string, Set<string>>(),
    importedNames: new Set<string>(),
    exportedNames: new Set<string>()
  } as GeneratorContext;
  ctx.main = loadContext(ctx, declarationPath, true);
  validateMainStatements(ctx);
  collectExportedNames(ctx);
  ctx.main.imports.forEach((binding, name) => {
    ctx.importedNames.add(name);
    validatePublicSpecifier(binding.moduleSpecifier);
  });
  return ctx;
}

function generate(ctx: GeneratorContext): StaticModuleResult {
  const statements = ctx.main.sourceFile.statements;
  const interfacesAndTypes = statements.filter(statement => {
    return ts.isInterfaceDeclaration(statement) || ts.isTypeAliasDeclaration(statement);
  }) as Array<ts.InterfaceDeclaration | ts.TypeAliasDeclaration>;
  const enums = statements.filter(ts.isEnumDeclaration);
  const classes = sortClasses(ctx, statements.filter(ts.isClassDeclaration));
  const functions = statements.filter(ts.isFunctionDeclaration);
  const exportLists = statements.filter(ts.isExportDeclaration);
  const body: string[] = [];
  interfacesAndTypes.forEach(declaration => body.push(emitTypeDeclaration(ctx, declaration)));
  enums.forEach(declaration => body.push(emitEnum(ctx, declaration)));
  classes.forEach(declaration => body.push(emitClass(ctx, declaration)));
  functions.forEach(declaration => body.push(emitFunction(ctx, declaration)));
  const adapterText = emitAdapters(ctx);
  const imports = emitImports(ctx);
  exportLists.forEach(declaration => body.push(emitExportList(ctx, declaration)));
  const content = [
    "'use static';",
    '',
    GENERATED_COPYRIGHT,
    '',
    '// Generated from the public Static ArkTS declaration. Do not edit.',
    imports,
    adapterText,
    body.join('\n\n'),
    ''
  ].filter(section => section !== '').join('\n');
  validateGeneratedSyntax(ctx, content);
  return {
    content,
    declarationPath: ctx.declarationPath,
    dependencies: Array.from(ctx.dependencies).sort()
  };
}

function validateGeneratedSyntax(ctx: GeneratorContext, content: string): void {
  if (/undefined\s+as\s|null\s+as\s/.test(content)) {
    throw new Error(`${ctx.declarationPath}: generated an unsafe undefined/null assertion`);
  }
  const parsed = ts.createSourceFile(`${ctx.declarationPath}.generated.ets`,
    content.replace(/\bstruct\s+/g, ' class '), ts.ScriptTarget.Latest, true);
  const diagnostics = getParseDiagnostics(parsed);
  if (diagnostics.length) {
    throw new Error(`${ctx.declarationPath}: generated syntax is invalid: ${diagnostics.map(diagnostic =>
      ts.flattenDiagnosticMessageText(diagnostic.messageText, ' ')).join('; ')}`);
  }
}

export function generateStaticModule(declarationPath: string, sourceRoot: string): StaticModuleResult {
  if (!declarationPath.endsWith('.static.d.ets')) {
    throw new Error(`Unsupported Static declaration path (expected .static.d.ets): ${declarationPath}`);
  }
  const resolvedDeclaration = path.resolve(declarationPath);
  const resolvedRoot = path.resolve(sourceRoot);
  if (!fs.existsSync(resolvedDeclaration)) {
    throw new Error(`Missing Static declaration: ${resolvedDeclaration}`);
  }
  try {
    const base = path.basename(resolvedDeclaration).replace(/\.static\.d\.ets$/, '');
    return generate(createContext(resolvedDeclaration, resolvedRoot, base.split('.').pop() || base));
  } catch (error) {
    const message = error instanceof Error ? error.message : String(error);
    throw new Error(`Failed to generate ${resolvedDeclaration}: ${message}`);
  }
}

export type { StaticModuleResult };
