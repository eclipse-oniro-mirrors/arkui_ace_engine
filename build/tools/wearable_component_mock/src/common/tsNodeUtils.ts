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
  DeclarationError, decoratorName, generateKeyValue, getDeclarationName, hasModifier, isArktsOne, literalInitializer,
  recoverDeclaration
} from './commonUtils';
import { ComponentVersion, KeyValue, KeyValueTypes, Members, MockBuffer } from '../types';

function handleDefaultOrExport(record: KeyValue, node: ts.Node, ambientNamespace = false): void {
  record.isExport = ambientNamespace || hasModifier(node, ts.SyntaxKind.ExportKeyword) ||
    hasModifier(node, ts.SyntaxKind.DefaultKeyword);
  record.isDefault = hasModifier(node, ts.SyntaxKind.DefaultKeyword);
}

function componentVersion(node: ts.ClassDeclaration, sourceFile: ts.SourceFile): ComponentVersion | undefined {
  const decorators = node.decorators || [];
  for (const decorator of decorators) {
    const text = decoratorName(decorator, sourceFile);
    if (text === 'ComponentV2') {
      return 'v2';
    }
    if (text === 'Component' || text === 'CustomDialog') {
      return 'v1';
    }
  }
  return undefined;
}

function memberStorageKey(record: KeyValue): string {
  const accessor = record.accessor ? `${record.accessor} ` : '';
  const staticPrefix = record.isStatic ? 'static ' : '';
  return `${staticPrefix}${accessor}${record.key}`;
}

function addOverload(members: Members, record: KeyValue): void {
  const storageKey = memberStorageKey(record);
  const previous = members[storageKey];
  if (previous) {
    previous.sameName.push(record);
    return;
  }
  members[storageKey] = record;
}

function handleHeritageClause(
  node: ts.HeritageClause,
  sourceFile: ts.SourceFile,
  record: KeyValue
): void {
  if (node.token !== ts.SyntaxKind.ExtendsKeyword) {
    return;
  }
  const heritage = node.types[0];
  if (!heritage) {
    return;
  }
  const typeArguments: string[] = [];
  heritage.typeArguments?.forEach(argument => typeArguments.push(argument.getText(sourceFile)));
  record.heritage = {
    name: heritage.expression.getText(sourceFile),
    arguments: typeArguments
  };
}

function handleCallableElement(
  node: ts.ClassElement | ts.TypeElement,
  sourceFile: ts.SourceFile,
  members: Members,
  parent: KeyValue
): void {
  let name: string;
  const isStatic = hasModifier(node, ts.SyntaxKind.StaticKeyword);
  let accessor: 'get' | 'set' | undefined;
  if (ts.isMethodDeclaration(node) || ts.isMethodSignature(node)) {
    name = getDeclarationName(node.name, sourceFile);
  } else if (ts.isGetAccessor(node) || ts.isSetAccessor(node)) {
    name = getDeclarationName(node.name, sourceFile);
    accessor = ts.isGetAccessor(node) ? 'get' : 'set';
  } else {
    return;
  }
  const method = generateKeyValue(name, KeyValueTypes.FUNCTION, parent);
  method.isNeedMock = true;
  method.isStatic = isStatic;
  method.accessor = accessor;
  method.returnType = node.type?.getText(sourceFile) || '';
  method.methodParams = node.parameters.map(parameter => parameter.getText(sourceFile));
  addOverload(members, method);
}

function handleClassElement(
  member: ts.ClassElement | ts.TypeElement,
  sourceFile: ts.SourceFile,
  mockBuffer: MockBuffer,
  members: Members,
  parent: KeyValue
): void {
  if (!isArktsOne(member, sourceFile)) {
    return;
  }
  if (member.name && !(ts.isIdentifier(member.name) && member.name.text) &&
      !/^[A-Za-z_$][\w$]*$/.test(getDeclarationName(member.name, sourceFile))) {
    recoverDeclaration(new DeclarationError('Unsupported JS member name'), member, 'skipped member');
    return;
  }
  if (ts.isConstructorDeclaration(member)) {
    parent.hasConstructor = true;
    return;
  }
  if (ts.isCallSignatureDeclaration(member)) {
    parent.isCallable = true;
    return;
  }
  if (ts.isPropertyDeclaration(member) || ts.isPropertySignature(member)) {
    const property = generateKeyValue(getDeclarationName(member.name, sourceFile), KeyValueTypes.PROPERTY, parent);
    property.typeText = member.type?.getText(sourceFile) || '';
    property.isStatic = hasModifier(member, ts.SyntaxKind.StaticKeyword);
    members[memberStorageKey(property)] = property;
    return;
  }
  handleCallableElement(member, sourceFile, members, parent);
}

export function handleClassDeclaration(
  sourceFile: ts.SourceFile,
  node: ts.ClassDeclaration,
  mockBuffer: MockBuffer,
  members: Members,
  parent: KeyValue,
  type = KeyValueTypes.CLASS,
  ambientNamespace = false
): KeyValue {
  const name = node.name?.getText(sourceFile) || '';
  if (!name) {
    throw new Error(`Anonymous class is not supported in ${mockBuffer.rawFilePath}`);
  }
  const className = generateKeyValue(name, type, parent);
  className.isNeedMock = true;
  className.componentVersion = componentVersion(node, sourceFile);
  handleDefaultOrExport(className, node, ambientNamespace);
  node.heritageClauses?.forEach(clause => handleHeritageClause(clause, sourceFile, className));
  node.members.forEach(member => handleClassElement(member, sourceFile, mockBuffer, className.members, className));
  members[name] = className;
  return className;
}

export function handleInterfaceDeclaration(
  sourceFile: ts.SourceFile,
  node: ts.InterfaceDeclaration,
  mockBuffer: MockBuffer,
  members: Members,
  parent: KeyValue,
  ambientNamespace = false
): KeyValue {
  const name = node.name.getText(sourceFile);
  const interfaceName = generateKeyValue(name, KeyValueTypes.INTERFACE, parent);
  handleDefaultOrExport(interfaceName, node, ambientNamespace);
  node.heritageClauses?.forEach(clause => handleHeritageClause(clause, sourceFile, interfaceName));
  node.members.forEach(member => {
    handleClassElement(member, sourceFile, mockBuffer, interfaceName.members, interfaceName);
  });
  members[name] = interfaceName;
  return interfaceName;
}

function numericInitializer(node: ts.Expression, members: Members, sourceFile: ts.SourceFile): number {
  if (ts.isNumericLiteral(node)) {
    return Number(node.text);
  }
  if (ts.isPrefixUnaryExpression(node)) {
    const value = numericInitializer(node.operand, members, sourceFile);
    if (node.operator === ts.SyntaxKind.MinusToken) {
      return -value;
    }
    if (node.operator === ts.SyntaxKind.PlusToken) {
      return value;
    }
  }
  if (ts.isIdentifier(node)) {
    const reference = members[node.text]?.value;
    if (typeof reference === 'number') {
      return reference;
    }
  }
  if (ts.isPropertyAccessExpression(node)) {
    const reference = members[node.name.text]?.value;
    if (typeof reference === 'number') {
      return reference;
    }
  }
  if (ts.isBinaryExpression(node)) {
    return binaryInitializer(node, members, sourceFile);
  }
  throw new DeclarationError(`Unsupported numeric enum initializer: ${node.getText(sourceFile)}`);
}

function binaryInitializer(node: ts.BinaryExpression, members: Members, sourceFile: ts.SourceFile): number {
  const left = numericInitializer(node.left, members, sourceFile);
  const right = numericInitializer(node.right, members, sourceFile);
  switch (node.operatorToken.kind) {
    case ts.SyntaxKind.PlusToken:
      return left + right;
    case ts.SyntaxKind.MinusToken:
      return left - right;
    case ts.SyntaxKind.AsteriskToken:
      return left * right;
    case ts.SyntaxKind.SlashToken:
      return left / right;
    case ts.SyntaxKind.LessThanLessThanToken:
      return left << right;
    case ts.SyntaxKind.GreaterThanGreaterThanToken:
      return left >> right;
    case ts.SyntaxKind.GreaterThanGreaterThanGreaterThanToken:
      return left >>> right;
    case ts.SyntaxKind.BarToken:
      return left | right;
    case ts.SyntaxKind.AmpersandToken:
      return left & right;
    case ts.SyntaxKind.CaretToken:
      return left ^ right;
    default:
      throw new DeclarationError(`Unsupported enum binary operator: ${node.operatorToken.getText(sourceFile)}`);
  }
}

function enumInitializer(node: ts.Expression, members: Members, sourceFile: ts.SourceFile): string | number {
  if (ts.isStringLiteral(node)) {
    return node.text;
  }
  return numericInitializer(node, members, sourceFile);
}

export function handleEnumDeclaration(
  sourceFile: ts.SourceFile,
  node: ts.EnumDeclaration,
  mockBuffer: MockBuffer,
  members: Members,
  parent: KeyValue,
  ambientNamespace = false
): KeyValue {
  const name = node.name.getText(sourceFile);
  const enumName = generateKeyValue(name, KeyValueTypes.ENUM, parent);
  enumName.isNeedMock = true;
  handleDefaultOrExport(enumName, node, ambientNamespace);
  let nextNumber = 0;
  node.members.forEach(member => {
    if (!isArktsOne(member, sourceFile)) {
      return;
    }
    const memberName = generateKeyValue(getDeclarationName(member.name, sourceFile), KeyValueTypes.PROPERTY, enumName);
    try {
      if (!member.initializer && nextNumber === null) {
        throw new DeclarationError(`Enum member requires an initializer: ${name}.${memberName.key}`);
      }
      memberName.value = member.initializer ?
        enumInitializer(member.initializer, enumName.members, sourceFile) : nextNumber;
    } catch (error) {
      recoverDeclaration(error, member, `omitted ${name}.${memberName.key}`);
      nextNumber = null;
      return;
    }
    memberName.isNumeric = typeof memberName.value === 'number';
    enumName.members[memberName.key] = memberName;
    nextNumber = memberName.isNumeric ? memberName.value as number + 1 : null;
  });
  members[name] = enumName;
  return enumName;
}

export function handleFunctionDeclaration(
  sourceFile: ts.SourceFile,
  node: ts.FunctionDeclaration,
  mockBuffer: MockBuffer,
  members: Members,
  parent: KeyValue,
  ambientNamespace = false
): KeyValue {
  const name = node.name?.getText(sourceFile);
  if (!name) {
    throw new Error(`Anonymous function is not supported in ${mockBuffer.rawFilePath}`);
  }
  const functionName = generateKeyValue(name, KeyValueTypes.FUNCTION, parent);
  functionName.isNeedMock = true;
  functionName.returnType = node.type?.getText(sourceFile) || '';
  functionName.methodParams = node.parameters.map(parameter => parameter.getText(sourceFile));
  handleDefaultOrExport(functionName, node, ambientNamespace);
  addOverload(members, functionName);
  return functionName;
}

export function handleVariableStatement(
  sourceFile: ts.SourceFile,
  node: ts.VariableStatement,
  members: Members,
  parent: KeyValue,
  ambientNamespace = false,
  runtimeModule = false
): void {
  node.declarationList.declarations.forEach(declaration => {
    const name = getDeclarationName(declaration.name, sourceFile);
    const variable = generateKeyValue(name, KeyValueTypes.VARIABLE, parent);
    if (runtimeModule) {
      if (!ts.isIdentifier(declaration.name) || members[name]) {
        throw new DeclarationError(`${sourceFile.fileName}: duplicate or invalid variable "${name}"`);
      }
      try {
        variable.value = literalInitializer(declaration, sourceFile);
      } catch (error) {
        recoverDeclaration(error, declaration, `using inert default for ${name}`);
        variable.value = declaration.type ? undefined : 'undefined';
      }
    }
    variable.isNeedMock = true;
    variable.typeText = declaration.type?.getText(sourceFile) || '';
    handleDefaultOrExport(variable, node, ambientNamespace);
    members[name] = variable;
  });
}

export function handleTypeAliasDeclaration(
  sourceFile: ts.SourceFile,
  node: ts.TypeAliasDeclaration,
  members: Members,
  parent: KeyValue,
  ambientNamespace = false
): void {
  const alias = generateKeyValue(node.name.getText(sourceFile), KeyValueTypes.TYPE_ALIAS, parent);
  alias.aliasDeclaration = node;
  alias.typeText = node.type.getText(sourceFile);
  handleDefaultOrExport(alias, node, ambientNamespace);
  members[alias.key] = alias;
}

export function handleImportDeclaration(
  sourceFile: ts.SourceFile,
  node: ts.ImportDeclaration,
  members: Members,
  parent: KeyValue
): void {
  const imported = generateKeyValue(node.importClause?.getText(sourceFile) || '', KeyValueTypes.IMPORT, parent);
  imported.importedModulePath = ts.isStringLiteral(node.moduleSpecifier) ? node.moduleSpecifier.text : '';
  members[imported.key] = imported;
}

export function handleExportDeclaration(
  sourceFile: ts.SourceFile,
  node: ts.ExportDeclaration,
  parent: KeyValue,
  pendingExports: KeyValue[]
): void {
  if (!node.exportClause || !ts.isNamedExports(node.exportClause) || node.moduleSpecifier) {
    throw new DeclarationError(`${sourceFile.fileName}: unsupported re-export ${node.getText(sourceFile)}`);
  }
  node.exportClause.elements.forEach(element => {
    const localName = (element.propertyName || element.name).getText(sourceFile);
    const exported = generateKeyValue(localName, KeyValueTypes.EXPORT, parent);
    exported.exportNames = [element.name.getText(sourceFile)];
    pendingExports.push(exported);
  });
}

export function handleExportAssignment(
  sourceFile: ts.SourceFile,
  node: ts.ExportAssignment,
  parent: KeyValue,
  pendingExports: KeyValue[]
): void {
  const exported = generateKeyValue(node.expression.getText(sourceFile), KeyValueTypes.EXPORT, parent);
  exported.isDefault = true;
  pendingExports.push(exported);
}
