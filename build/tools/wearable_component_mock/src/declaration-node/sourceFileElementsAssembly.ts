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
import {
  DeclarationError, generateKeyValue, getDeclarationName, hasModifier, isArktsOne, recoverDeclaration, skipSymbol,
  validateDeclarationSyntax
} from '../common/commonUtils';
import {
  handleClassDeclaration,
  handleEnumDeclaration,
  handleExportAssignment,
  handleExportDeclaration,
  handleFunctionDeclaration,
  handleImportDeclaration,
  handleInterfaceDeclaration,
  handleTypeAliasDeclaration,
  handleVariableStatement
} from '../common/tsNodeUtils';
import { KeyValue, KeyValueTypes, Members, MockBuffer } from '../types';

function handleModuleDeclaration(
  sourceFile: ts.SourceFile,
  node: ts.ModuleDeclaration,
  mockBuffer: MockBuffer,
  members: Members,
  parent: KeyValue
): void {
  const name = getDeclarationName(node.name, sourceFile);
  const module = generateKeyValue(name, KeyValueTypes.MODULE, parent);
  module.isNeedMock = true;
  module.isExport = hasModifier(node, ts.SyntaxKind.ExportKeyword);
  members[name] = module;
  if (node.body && ts.isModuleBlock(node.body)) {
    assembleStatements(node.body.statements, sourceFile, mockBuffer, module.members, module, true);
  }
}

function handleStatement(
  node: ts.Statement,
  sourceFile: ts.SourceFile,
  mockBuffer: MockBuffer,
  members: Members,
  parent: KeyValue,
  pendingExports: KeyValue[],
  ambientNamespace: boolean
): void {
  if (!isArktsOne(node, sourceFile)) {
    return;
  }
  if (ts.isClassDeclaration(node) || ts.isEnumDeclaration(node) || ts.isFunctionDeclaration(node)) {
    const name = node.name?.text;
    if (name && members[name] && !(ts.isFunctionDeclaration(node) && members[name].type === KeyValueTypes.FUNCTION)) {
      throw new DeclarationError(`${sourceFile.fileName}: duplicate runtime declaration "${name}"`);
    }
  }
  if (ts.isImportDeclaration(node)) {
    handleImportDeclaration(sourceFile, node, members, parent);
  } else if (ts.isModuleDeclaration(node)) {
    handleModuleDeclaration(sourceFile, node, mockBuffer, members, parent);
  } else if (ts.isTypeAliasDeclaration(node)) {
    handleTypeAliasDeclaration(sourceFile, node, members, parent, ambientNamespace);
  } else if (ts.isClassDeclaration(node)) {
    handleClassDeclaration(sourceFile, node, mockBuffer, members, parent, KeyValueTypes.CLASS, ambientNamespace);
  } else if (ts.isInterfaceDeclaration(node)) {
    handleInterfaceDeclaration(sourceFile, node, mockBuffer, members, parent, ambientNamespace);
  } else if (ts.isEnumDeclaration(node)) {
    handleEnumDeclaration(sourceFile, node, mockBuffer, members, parent, ambientNamespace);
  } else if (ts.isFunctionDeclaration(node)) {
    handleFunctionDeclaration(sourceFile, node, mockBuffer, members, parent, ambientNamespace);
  } else if (ts.isExportAssignment(node)) {
    handleExportAssignment(sourceFile, node, parent, pendingExports);
  } else if (ts.isExportDeclaration(node)) {
    handleExportDeclaration(sourceFile, node, parent, pendingExports);
  } else if (ts.isVariableStatement(node)) {
    handleVariableStatement(sourceFile, node, members, parent, ambientNamespace, mockBuffer.kind === 'module');
  }
}

function applyPendingExports(parent: KeyValue, pendingExports: KeyValue[], filePath: string): void {
  pendingExports.forEach(exported => {
    const target = parent.members[exported.key];
    if (!target) {
      throw new DeclarationError(`${filePath}: missing local declaration for export "${exported.key}"`);
    }
    if (target.isExport && !target.exportNames.length) {
      target.exportNames.push(target.key);
    }
    target.isExport = true;
    target.isDefault = target.isDefault || exported.isDefault;
    target.exportNames.push(...exported.exportNames);
  });
}

function assembleStatements(
  statements: readonly ts.Statement[],
  sourceFile: ts.SourceFile,
  mockBuffer: MockBuffer,
  members: Members,
  parent: KeyValue,
  ambientNamespace = false
): void {
  const localExports: KeyValue[] = [];
  statements.forEach(node => {
    handleStatement(node, sourceFile, mockBuffer, members, parent, localExports, ambientNamespace);
  });
  applyPendingExports(parent, localExports, sourceFile.fileName);
}

function inferGlobalComponentName(source: ts.SourceFile, preferred: string): string {
  const interfaces = new Set(source.statements.filter(ts.isInterfaceDeclaration)
    .filter(node => isArktsOne(node, source)).map(node => node.name.text));
  const candidates = new Set<string>();
  for (const statement of source.statements.filter(ts.isVariableStatement)) {
    if (!isArktsOne(statement, source)) {
      continue;
    }
    for (const variable of statement.declarationList.declarations) {
      const name = getDeclarationName(variable.name, source);
      const type = variable.type?.getText(source);
      if (type === `${name}Interface` && interfaces.has(type)) {
        candidates.add(name);
      }
    }
  }
  if (candidates.has(preferred)) {
    return preferred;
  }
  if (candidates.size !== 1) {
    throw new Error(`Cannot infer global component name from ${source.fileName}; specify "name" in manifest`);
  }
  return Array.from(candidates)[0];
}

function selectedNames(buffer: MockBuffer): Set<string> {
  if (buffer.kind === 'ui-context') {
    return new Set(['UIContext']);
  }
  const { component, options } = buffer;
  if (component === 'CommonMethod') {
    return new Set([component]);
  }
  const names = new Set<string>();
  if (!skipSymbol(component, options)) {
    names.add(component);
    names.add(`${component}Interface`);
    names.add(`${component}Attribute`);
  }
  if (options.dialog && !skipSymbol(options.dialog, options)) {
    names.add(options.dialog);
  }
  return names;
}

function matchesName(statement: ts.Statement, names: Set<string>): boolean {
  if (ts.isVariableStatement(statement)) {
    return statement.declarationList.declarations.some(node => ts.isIdentifier(node.name) && names.has(node.name.text));
  }
  return (ts.isClassDeclaration(statement) || ts.isInterfaceDeclaration(statement)) &&
    !!statement.name && names.has(statement.name.text);
}

function moduleStatements(source: ts.SourceFile): ts.Statement[] {
  // Only exported variables have runtime values. An export list can appear after the declaration.
  const exported = new Set<string>();
  for (const statement of source.statements) {
    if (!isArktsOne(statement, source)) {
      continue;
    }
    if (ts.isExportAssignment(statement)) {
      exported.add(statement.expression.getText(source));
    } else if (ts.isExportDeclaration(statement) && statement.exportClause && ts.isNamedExports(statement.exportClause)) {
      for (const element of statement.exportClause.elements) {
        exported.add((element.propertyName || element.name).text);
      }
    }
  }
  return source.statements.filter(statement => !ts.isVariableStatement(statement) ||
    hasModifier(statement, ts.SyntaxKind.ExportKeyword) || matchesName(statement, exported));
}

function validateRuntimeStatement(statement: ts.Statement, source: ts.SourceFile): void {
  try {
    validateDeclarationSyntax(statement);
  } catch (error) {
    // Types are erased in JS. Keep the callable names only for a bounded, named declaration.
    if (!(ts.isClassDeclaration(statement) || ts.isInterfaceDeclaration(statement)) ||
        !statement.name || !statement.getText(source).trimEnd().endsWith('}')) {
      throw error;
    }
    recoverDeclaration(error, statement, `using recovered JS signatures for ${statement.name.text}`);
  }
}

export function getSourceFileAssembly(source: ts.SourceFile, buffer: MockBuffer, inferName = false): void {
  if (inferName) {
    buffer.component = inferGlobalComponentName(source, buffer.component);
  }
  const names = buffer.kind === 'module' ? undefined : selectedNames(buffer);
  const statements = names ? source.statements.filter(node => matchesName(node, names)) : moduleStatements(source);
  for (const statement of statements) {
    // Module interfaces are erased. Aliases are checked when a runtime value uses them.
    if (isArktsOne(statement, source) && (names || (!ts.isInterfaceDeclaration(statement) &&
        !ts.isTypeAliasDeclaration(statement) && !ts.isImportDeclaration(statement)))) {
      validateRuntimeStatement(statement, source);
    }
  }
  assembleStatements(statements, source, buffer, buffer.contents.members, buffer.contents);
}
