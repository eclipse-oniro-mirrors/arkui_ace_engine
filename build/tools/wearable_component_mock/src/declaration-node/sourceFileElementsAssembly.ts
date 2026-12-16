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
import { generateKeyValue, getDeclarationName, hasModifier, isArktsOne } from '../common/commonUtils';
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
  parent: KeyValue,
  pendingExports: KeyValue[]
): void {
  const name = getDeclarationName(node.name, sourceFile);
  const module = generateKeyValue(name, KeyValueTypes.MODULE, parent);
  module.isNeedMock = true;
  module.isExport = hasModifier(node, ts.SyntaxKind.ExportKeyword);
  members[name] = module;
  if (node.body && ts.isModuleBlock(node.body)) {
    assembleStatements(node.body.statements, sourceFile, mockBuffer, module.members, module, pendingExports, true);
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
  if (ts.isImportDeclaration(node)) {
    handleImportDeclaration(sourceFile, node, members, parent);
  } else if (ts.isModuleDeclaration(node)) {
    handleModuleDeclaration(sourceFile, node, mockBuffer, members, parent, pendingExports);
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
    handleVariableStatement(sourceFile, node, members, parent, ambientNamespace);
  }
}

function applyPendingExports(parent: KeyValue, pendingExports: KeyValue[]): void {
  pendingExports.forEach(exported => {
    const target = parent.members[exported.key];
    if (!target) {
      return;
    }
    target.isExport = true;
    target.isDefault = exported.isDefault;
    target.exportNames = exported.exportNames;
  });
}

function assembleStatements(
  statements: ts.NodeArray<ts.Statement>,
  sourceFile: ts.SourceFile,
  mockBuffer: MockBuffer,
  members: Members,
  parent: KeyValue,
  pendingExports: KeyValue[],
  ambientNamespace = false
): void {
  const localExports: KeyValue[] = [];
  statements.forEach(node => {
    handleStatement(node, sourceFile, mockBuffer, members, parent, localExports, ambientNamespace);
  });
  pendingExports.push(...localExports);
  applyPendingExports(parent, localExports);
}

export function getSourceFileAssembly(sourceFile: ts.SourceFile, mockBuffer: MockBuffer): void {
  const pendingExports: KeyValue[] = [];
  assembleStatements(
    sourceFile.statements,
    sourceFile,
    mockBuffer,
    mockBuffer.contents.members,
    mockBuffer.contents,
    pendingExports
  );
  applyPendingExports(mockBuffer.contents, pendingExports);
}
