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

import ts from 'typescript';
import fs from 'fs';
import path from 'path';
import { createDeclarationSourceFile, hasModifier, removeArktsTwoContent } from '../../common/commonUtils';
import { DeclarationContext, SymbolReference, GeneratorContext } from './types';
import { getParseDiagnostics, declarationName, publicModuleForSpecifier } from './astUtils';

export function collectExportedNames(ctx: GeneratorContext): void {
  ctx.main.sourceFile.statements.forEach(statement => {
    if (ts.isExportDeclaration(statement) && statement.exportClause && ts.isNamedExports(statement.exportClause)) {
      statement.exportClause.elements.forEach(element => {
        ctx.exportedNames.add((element.propertyName || element.name).text);
      });
    }
  });
}

// A declaration is exposed when it carries the export modifier or appears in a local export list.
export function isExposedName(ctx: GeneratorContext, name: string, declaration: ts.Declaration): boolean {
  return hasModifier(declaration, ts.SyntaxKind.ExportKeyword) || ctx.exportedNames.has(name);
}

export function isExposedMember(
  ctx: GeneratorContext,
  owner: ts.ClassDeclaration,
  member: ts.MethodDeclaration | ts.GetAccessorDeclaration,
  component: boolean,
  sourceFile: ts.SourceFile
): boolean {
  if (!owner.name || !isExposedName(ctx, owner.name.text, owner) ||
      hasModifier(member, ts.SyntaxKind.PrivateKeyword) || hasModifier(member, ts.SyntaxKind.ProtectedKeyword)) {
    return false;
  }
  // build() is a framework entry point, not an interface the application calls.
  return !(component && member.name.getText(sourceFile) === 'build');
}

export function fail(ctx: GeneratorContext, node: ts.Node, context: DeclarationContext, message: string): never {
  const location = context.sourceFile.getLineAndCharacterOfPosition(node.getStart(context.sourceFile));
  throw new Error(`${context.filePath}:${location.line + 1}:${location.character + 1}: ${message}`);
}

export function loadContext(ctx: GeneratorContext, filePath: string, primary = false): DeclarationContext {
  const resolved = path.resolve(filePath);
  const cached = ctx.contexts.get(resolved);
  if (cached) {
    return cached;
  }
  const stat = fs.statSync(resolved);
  if (!stat.isFile()) {
    throw new Error(`Declaration is not a regular file: ${resolved}`);
  }
  const sourceFile = primary ? createDeclarationSourceFile(resolved) : ts.createSourceFile(resolved,
    removeArktsTwoContent(fs.readFileSync(resolved, 'utf8')).replace(/@interface\s+/g, 'interface ')
      .replace(/^(\s*)default\s+(?=[A-Za-z_$])/gm, '$1').replace(/^\s*@Builder\s*$/gm, '')
      .replace(/};[ \t]*$/gm, '}'),
    ts.ScriptTarget.Latest, true);
  const parseDiagnostics = getParseDiagnostics(sourceFile);
  if (primary && parseDiagnostics.length) {
    const messages = parseDiagnostics.map(diagnostic => ts.flattenDiagnosticMessageText(diagnostic.messageText, ' '));
    throw new Error(`Cannot parse declaration ${resolved}: ${messages.join('; ')}`);
  }
  const context: DeclarationContext = {
    filePath: resolved,
    sourceFile,
    declarations: new Map(),
    imports: new Map(),
    parseDiagnostics
  };
  ctx.contexts.set(resolved, context);
  ctx.dependencies.add(resolved);
  sourceFile.statements.forEach(statement => {
    if (ts.isClassDeclaration(statement) || ts.isInterfaceDeclaration(statement) ||
        ts.isTypeAliasDeclaration(statement) || ts.isEnumDeclaration(statement) ||
        ts.isFunctionDeclaration(statement)) {
      const name = declarationName(statement);
      if (name) {
        const declarations = context.declarations.get(name) || [];
        declarations.push(statement);
        context.declarations.set(name, declarations);
      }
    } else if (ts.isImportDeclaration(statement)) {
      collectImports(ctx, context, statement);
    }
  });
  return context;
}

export function collectImports(
  ctx: GeneratorContext,
  context: DeclarationContext,
  statement: ts.ImportDeclaration
): void {
  if (!ts.isStringLiteral(statement.moduleSpecifier)) {
    fail(ctx, statement, context, 'Import module specifier must be a string literal');
  }
  const specifier = publicModuleForSpecifier(statement.moduleSpecifier.text);
  const clause = statement.importClause;
  if (!clause) {
    return;
  }
  if (clause.name) {
    context.imports.set(clause.name.text, { importedName: 'default', moduleSpecifier: specifier });
  }
  if (clause.namedBindings && ts.isNamespaceImport(clause.namedBindings)) {
    context.imports.set(clause.namedBindings.name.text, { importedName: '*', moduleSpecifier: specifier });
  }
  if (clause.namedBindings && ts.isNamedImports(clause.namedBindings)) {
    clause.namedBindings.elements.forEach(element => {
      context.imports.set(element.name.text, {
        importedName: (element.propertyName || element.name).text,
        moduleSpecifier: specifier
      });
    });
  }
}

export function validateMainStatements(ctx: GeneratorContext): void {
  let directives = 0;
  ctx.main.sourceFile.statements.forEach(statement => {
    if (ts.isExpressionStatement(statement) && ts.isStringLiteral(statement.expression) &&
        statement.expression.text === 'use static') {
      directives++;
      return;
    }
    if (ts.isImportDeclaration(statement) || ts.isEnumDeclaration(statement) ||
        ts.isInterfaceDeclaration(statement) || ts.isTypeAliasDeclaration(statement) ||
        ts.isClassDeclaration(statement) || ts.isFunctionDeclaration(statement)) {
      return;
    }
    if (ts.isExportDeclaration(statement)) {
      if (statement.moduleSpecifier || !statement.exportClause || !ts.isNamedExports(statement.exportClause)) {
        fail(ctx, statement, ctx.main, 'Only local named export lists are supported in advanced mock declarations');
      }
      return;
    }
    fail(ctx, statement, ctx.main, `Unsupported top-level declaration: ${ts.SyntaxKind[statement.kind]}`);
  });
  if (directives !== 1) {
    throw new Error(`${ctx.declarationPath}: expected exactly one 'use static' directive, found ${directives}`);
  }
  ctx.main.declarations.forEach((declarations, name) => {
    const runtimeDeclarations = declarations.filter(declaration => !ts.isInterfaceDeclaration(declaration) &&
      !ts.isTypeAliasDeclaration(declaration));
    if (declarations.length > 1 && runtimeDeclarations.length > 0) {
      throw new Error(`${ctx.declarationPath}: duplicate declaration "${name}" is not supported`);
    }
  });
}

export function resolveModule(
  ctx: GeneratorContext,
  context: DeclarationContext,
  specifier: string
): DeclarationContext {
  let filePath: string;
  if (context !== ctx.main && specifier.startsWith('.')) {
    filePath = path.resolve(path.dirname(context.filePath), `${specifier}.static.d.ets`);
  } else {
    const publicSpecifier = publicModuleForSpecifier(specifier);
    if (publicSpecifier.startsWith('@ohos.')) {
      filePath = path.join(ctx.sourceRoot, 'interface', 'sdk-js', 'api', `${publicSpecifier}.static.d.ets`);
    } else if (specifier.startsWith('.')) {
      filePath = path.resolve(path.dirname(context.filePath), `${specifier}.static.d.ets`);
    } else {
      throw new Error(`Unsupported module "${specifier}" referenced by ${context.filePath}`);
    }
  }
  if (!fs.existsSync(filePath)) {
    throw new Error(`Missing declaration dependency "${specifier}" from ${context.filePath}: expected ${filePath}`);
  }
  return loadContext(ctx, filePath);
}

export function localSymbol(
  ctx: GeneratorContext,
  context: DeclarationContext,
  name: string
): SymbolReference | undefined {
  const declarations = context.declarations.get(name) || [];
  if (!declarations.length) {
    return undefined;
  }
  if (declarations.length && context !== ctx.main && context.parseDiagnostics.length) {
    throw new Error(
      `Cannot safely use "${name}" from ${context.filePath}: declaration contains unsupported ArkTS syntax`);
  }
  if (declarations.length > 1) {
    throw new Error(`Ambiguous declaration "${name}" in ${context.filePath}`);
  }
  return { context, declaration: declarations[0], requestedName: name };
}

export function findExportedSymbol(
  ctx: GeneratorContext,
  context: DeclarationContext,
  name: string,
  visited = new Set<string>()
): SymbolReference | undefined {
  const visitKey = `${context.filePath}\0${name}`;
  if (visited.has(visitKey)) {
    return undefined;
  }
  visited.add(visitKey);
  const local = localSymbol(ctx, context, name);
  if (local && hasModifier(local.declaration, ts.SyntaxKind.ExportKeyword)) {
    return local;
  }
  let matches = namedExportMatches(ctx, context, name, visited);
  if (!matches.length) {
    matches = starExportMatches(ctx, context, name, visited);
  }
  return uniqueExportMatch(ctx, context, name, matches);
}

export function namedExportMatches(
  ctx: GeneratorContext,
  context: DeclarationContext,
  name: string,
  visited: Set<string>
): SymbolReference[] {
  const matches: SymbolReference[] = [];
  context.sourceFile.statements.forEach(statement => {
    if (!ts.isExportDeclaration(statement) || !statement.exportClause ||
        !ts.isNamedExports(statement.exportClause)) {
      return;
    }
    statement.exportClause.elements.forEach(element => {
      const match = namedExportMatch(ctx, context, statement, element, name, visited);
      if (match) {
        matches.push(match);
      }
    });
  });
  return matches;
}

export function namedExportMatch(
  ctx: GeneratorContext,
  context: DeclarationContext,
  statement: ts.ExportDeclaration,
  element: ts.ExportSpecifier,
  name: string,
  visited: Set<string>
): SymbolReference | undefined {
  if (element.name.text !== name) {
    return undefined;
  }
  const localName = (element.propertyName || element.name).text;
  if (!statement.moduleSpecifier) {
    return localSymbol(ctx, context, localName);
  }
  if (!ts.isStringLiteral(statement.moduleSpecifier)) {
    throw new Error(`Non-string re-export in ${context.filePath}`);
  }
  const target = resolveModule(ctx, context, statement.moduleSpecifier.text);
  return findExportedSymbol(ctx, target, localName, visited);
}

export function starExportMatches(
  ctx: GeneratorContext,
  context: DeclarationContext,
  name: string,
  visited: Set<string>
): SymbolReference[] {
  const matches: SymbolReference[] = [];
  context.sourceFile.statements.forEach(statement => {
    if (!ts.isExportDeclaration(statement) || statement.exportClause || !statement.moduleSpecifier ||
        !ts.isStringLiteral(statement.moduleSpecifier)) {
      return;
    }
    const target = resolveModule(ctx, context, statement.moduleSpecifier.text);
    const match = findExportedSymbol(ctx, target, name, visited);
    if (match) {
      matches.push(match);
    }
  });
  return matches;
}

export function uniqueExportMatch(
  ctx: GeneratorContext,
  context: DeclarationContext,
  name: string,
  matches: SymbolReference[]
): SymbolReference | undefined {
  const unique = new Map<string, SymbolReference>();
  matches.forEach(match => unique.set(`${match.context.filePath}:${match.declaration.pos}`, match));
  if (unique.size > 1) {
    throw new Error(`Ambiguous export "${name}" from ${context.filePath}`);
  }
  return unique.size ? Array.from(unique.values())[0] : undefined;
}

export function resolveReference(
  ctx: GeneratorContext,
  context: DeclarationContext,
  name: string,
  publicModule?: string
): SymbolReference | undefined {
  const local = localSymbol(ctx, context, name);
  if (local) {
    return { ...local, publicModule };
  }
  const binding = context.imports.get(name);
  if (!binding) {
    return undefined;
  }
  const target = resolveModule(ctx, context, binding.moduleSpecifier);
  const symbol = findExportedSymbol(ctx, target, binding.importedName);
  if (!symbol) {
    throw new Error(`Cannot resolve "${binding.importedName}" imported as "${name}" from ${binding.moduleSpecifier}`);
  }
  return {
    ...symbol,
    requestedName: name,
    publicModule: context === ctx.main ? binding.moduleSpecifier : publicModule
  };
}
