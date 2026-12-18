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

export type MockDeclaration = ts.ClassDeclaration | ts.InterfaceDeclaration | ts.TypeAliasDeclaration |
  ts.EnumDeclaration | ts.FunctionDeclaration;

export type TypeEnvironment = Map<string, ts.TypeNode>;

export interface ImportBinding {
  importedName: string;
  moduleSpecifier: string;
}

export interface DeclarationContext {
  filePath: string;
  sourceFile: ts.SourceFile;
  declarations: Map<string, MockDeclaration[]>;
  imports: Map<string, ImportBinding>;
  parseDiagnostics: ts.Diagnostic[];
}

export interface SymbolReference {
  context: DeclarationContext;
  declaration: MockDeclaration;
  requestedName: string;
  publicModule?: string;
}

export interface PropertyInfo {
  type: ts.TypeNode;
  optional: boolean;
  context: DeclarationContext;
}

export interface SelectedBranch {
  type: ts.TypeNode;
  properties: Map<string, PropertyInfo[]>;
}

export interface ValueOptions {
  environment: TypeEnvironment;
  publicModule?: string;
  stack: string[];
}

export type NodeWithLegacyDecorators = ts.Node & {
  decorators?: readonly ts.Decorator[];
};

export type SourceFileWithParseDiagnostics = ts.SourceFile & {
  parseDiagnostics?: ts.Diagnostic[];
};

export interface Adapter {
  className: string;
  symbol: SymbolReference;
  publicModule: string;
}

export interface StaticModuleResult {
  content: string;
  declarationPath: string;
  dependencies: string[];
}

export interface ImportBucket {
  defaultName?: string;
  namespaceName?: string;
  named: Map<string, string>;
  sideEffect: boolean;
}

export interface GeneratorContext {
  declarationPath: string;
  sourceRoot: string;
  componentName: string;
  main: DeclarationContext;
  contexts: Map<string, DeclarationContext>;
  dependencies: Set<string>;
  adapters: Map<string, Adapter>;
  additionalImports: Map<string, Set<string>>;
  importedNames: Set<string>;
  exportedNames: Set<string>;
}
