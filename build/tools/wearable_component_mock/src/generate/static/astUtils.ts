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
import { MockDeclaration, TypeEnvironment, NodeWithLegacyDecorators, SourceFileWithParseDiagnostics } from './types';

export function modifiersWithoutDeclare(node: ts.Node): ts.Modifier[] {
  const modifiers = (node.modifiers || []) as ts.Modifier[];
  return modifiers.filter(modifier => modifier.kind !== ts.SyntaxKind.DeclareKeyword);
}

export function heritageClauses(node: ts.ClassDeclaration | ts.InterfaceDeclaration): ts.HeritageClause[] {
  return ((node.heritageClauses || []) as ts.HeritageClause[]);
}

export function modifierText(node: ts.Node, sourceFile: ts.SourceFile): string {
  return modifiersWithoutDeclare(node).map(modifier => modifier.getText(sourceFile)).join(' ');
}

export function legacyDecorators(node: ts.Node): readonly ts.Decorator[] {
  return (node as NodeWithLegacyDecorators).decorators || [];
}

export function getParseDiagnostics(sourceFile: ts.SourceFile): ts.Diagnostic[] {
  return (sourceFile as SourceFileWithParseDiagnostics).parseDiagnostics || [];
}

export function decoratorText(node: ts.Node, sourceFile: ts.SourceFile, omitBuilder = false): string {
  const decorators = legacyDecorators(node);
  return decorators.filter(decorator => {
    return !(omitBuilder && decorator.expression.getText(sourceFile) === 'Builder');
  }).map(decorator => decorator.getText(sourceFile)).join('\n');
}

export function declarationName(declaration: MockDeclaration): string | undefined {
  return declaration.name && ts.isIdentifier(declaration.name) ? declaration.name.text : undefined;
}

export function normalizedTypeText(type: ts.TypeNode): string {
  let text: string;
  try {
    text = type.getText();
  } catch (error) {
    text = ts.createPrinter().printNode(ts.EmitHint.Unspecified, type,
      ts.createSourceFile('synthetic.ts', '', ts.ScriptTarget.Latest));
  }
  return text.replace(/\s+/g, ' ').split('"').join("'").trim();
}

export function isComponentClass(node: ts.ClassDeclaration, sourceFile: ts.SourceFile): boolean {
  const decorators = legacyDecorators(node);
  return decorators.some(decorator => {
    const name = decorator.expression.getText(sourceFile);
    return name === 'Component' || name === 'ComponentV2';
  });
}

export function componentFieldNeedsInitializer(node: ts.PropertyDeclaration, sourceFile: ts.SourceFile): boolean {
  const decorators = legacyDecorators(node);
  const names = decorators.map(decorator => decorator.expression.getText(sourceFile));
  return !names.some(name => ['Require', 'ObjectLink', 'Link', 'PropRef'].includes(name));
}

export function firstTypeArgument(type: ts.TypeReferenceNode): ts.TypeNode | undefined {
  return type.typeArguments && type.typeArguments.length ? type.typeArguments[0] : undefined;
}

export function publicModuleForSpecifier(specifier: string): string {
  const aliases: Record<string, string> = {
    'arkui.Graphics': '@ohos.arkui.node',
    'arkui.SymbolGlyphModifier': '@ohos.arkui.modifier',
    'arkui.DividerModifier': '@ohos.arkui.modifier',
    'arkui.TextModifier': '@ohos.arkui.modifier',
    './arkui/Graphics': '@ohos.arkui.node',
    './arkui/SymbolGlyphModifier': '@ohos.arkui.modifier',
    './arkui/DividerModifier': '@ohos.arkui.modifier',
    './arkui/TextModifier': '@ohos.arkui.modifier',
    './arkui/component/builder': '@ohos.arkui.component',
    './arkui/component/customComponent': '@ohos.arkui.component',
    './arkui/component/units': '@ohos.arkui.component',
    './arkui/stateManagement/decorator': '@ohos.arkui.stateManagement'
  };
  if (aliases[specifier]) {
    return aliases[specifier];
  }
  if (specifier.startsWith('./@ohos.')) {
    return specifier.substring(2);
  }
  return specifier;
}

export function validatePublicSpecifier(specifier: string): void {
  const supported = [
    '@ohos.base', '@ohos.arkui.component', '@ohos.arkui.modifier', '@ohos.arkui.node',
    '@ohos.arkui.stateManagement', '@ohos.arkui.uiMaterial'
  ];
  if (supported.includes(specifier) || /^@ohos\.arkui\.advanced\.[A-Za-z_$][\w$]*$/.test(specifier)) {
    return;
  }
  throw new Error(`Unsupported or unresolved module specifier "${specifier}"; use a public Static ArkUI module`);
}

export function keywordValueForType(type: ts.TypeNode): string | undefined {
  switch (type.kind) {
    case ts.SyntaxKind.StringKeyword:
      return "''";
    case ts.SyntaxKind.NumberKeyword:
      return '0';
    case ts.SyntaxKind.BooleanKeyword:
      return 'false';
    case ts.SyntaxKind.UndefinedKeyword:
    case ts.SyntaxKind.AnyKeyword:
    case ts.SyntaxKind.UnknownKeyword:
      return 'undefined';
    case ts.SyntaxKind.NullKeyword:
      return 'null';
    case ts.SyntaxKind.ObjectKeyword:
      return '{}';
    case ts.SyntaxKind.VoidKeyword:
      return 'undefined';
    default:
      return undefined;
  }
}

export function environmentType(environment: TypeEnvironment, type: ts.TypeNode): ts.TypeNode | undefined {
  if (!ts.isTypeReferenceNode(type) || !ts.isIdentifier(type.typeName)) {
    return undefined;
  }
  return environment.get(type.typeName.text);
}

export function unionRank(type: ts.TypeNode): number {
  if (type.kind === ts.SyntaxKind.StringKeyword || type.kind === ts.SyntaxKind.NumberKeyword ||
      type.kind === ts.SyntaxKind.BooleanKeyword || ts.isLiteralTypeNode(type)) {
    return 0;
  }
  if (ts.isTypeReferenceNode(type) && ts.isIdentifier(type.typeName) &&
      ['int', 'double', 'float', 'long', 'short', 'byte'].includes(type.typeName.text)) {
    return 0;
  }
  if (ts.isArrayTypeNode(type) || ts.isTupleTypeNode(type)) {
    return 1;
  }
  return 2;
}

export function nameIs(method: ts.MethodDeclaration, name: string): boolean {
  return ts.isIdentifier(method.name) && method.name.text === name;
}
