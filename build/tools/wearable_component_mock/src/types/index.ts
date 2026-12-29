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

export enum KeyValueTypes {
  FILE = 'file',
  MODULE = 'module',
  CLASS = 'class',
  STRUCT = 'struct',
  INTERFACE = 'interface',
  ENUM = 'enum',
  FUNCTION = 'function',
  VARIABLE = 'variable',
  PROPERTY = 'property',
  IMPORT = 'import',
  EXPORT = 'export',
  TYPE_ALIAS = 'typeAlias'
}

export type ComponentKind = 'global' | 'module' | 'ui-context';
export type ComponentVersion = 'v1' | 'v2';
export type AccessorKind = 'get' | 'set';

export interface Members {
  [key: string]: KeyValue;
}

export interface Heritage {
  name: string;
  arguments: string[];
}

export interface KeyValue {
  key: string;
  type: KeyValueTypes;
  members: Members;
  typeParameters: string[];
  methodParams: string[];
  sameName: KeyValue[];
  exportNames: string[];
  parent?: KeyValue;
  heritage?: Heritage;
  importedModulePath?: string;
  isExport?: boolean;
  isDefault?: boolean;
  isStatic?: boolean;
  isNeedMock?: boolean;
  isNumeric?: boolean;
  hasConstructor?: boolean;
  isCallable?: boolean;
  accessor?: AccessorKind;
  componentVersion?: ComponentVersion;
  returnType?: string;
  typeText?: string;
  aliasDeclaration?: ts.TypeAliasDeclaration;
  value?: string | number;
}

export interface ArtifactMetadata {
  index: number;
  requestName: string;
  jsPath: string;
  outputName: string;
  installDir: string;
  abcPath: string;
}

export interface MockBuffer {
  rawFilePath: string;
  sourceFile: ts.SourceFile;
  contents: KeyValue;
  declarationError?: Error;
  kind: ComponentKind;
  component: string;
  options: ManifestOptions;
  artifact?: ArtifactMetadata;
}

export interface ManifestOptions {
  dialog?: string;
  requiredExports?: string[];
  skip?: string[];
  only?: string[];
}

export interface ComponentSpec {
  kind: ComponentKind;
  path: string;
  component: string;
  options: ManifestOptions;
  inferFromDeclaration?: boolean;
  artifact?: ArtifactMetadata;
}

export interface ManifestEntry extends ManifestOptions {
  frontend?: ('dynamic' | 'static')[];
  path: string;
  name?: string;
  kind?: ComponentKind;
}
