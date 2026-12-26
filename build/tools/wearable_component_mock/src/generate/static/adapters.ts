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
import { hasModifier } from '../../common/commonUtils';
import { DeclarationContext, Adapter, GeneratorContext } from './types';
import { heritageClauses, normalizedTypeText } from './astUtils';
import { wearableMockLog } from './log';
import { fail } from './context';
import { ensureImport } from './imports';
import { valueForType } from './values';

export function emitAdapters(ctx: GeneratorContext): string {
  const emitted: string[] = [];
  const processed = new Set<string>();
  while (true) {
    const pending = Array.from(ctx.adapters.values()).filter(adapter => !processed.has(adapter.className));
    if (!pending.length) {
      break;
    }
    pending.forEach(adapter => {
      processed.add(adapter.className);
      emitted.push(emitAdapter(ctx, adapter));
    });
  }
  return emitted.join('\n\n');
}

export function emitAdapter(ctx: GeneratorContext, adapter: Adapter): string {
  const declaration = adapter.symbol.declaration as ts.ClassDeclaration;
  const context = adapter.symbol.context;
  if (heritageClauses(declaration).length) {
    fail(ctx, declaration, context, `External adapter ${declaration.name?.text} with heritage is not supported`);
  }
  const lines = [`class ${adapter.className} {`, '  public peer?: undefined = undefined;', '',
    '  public getPeer(): undefined {',
    wearableMockLog('    ', ctx.componentName),
    '    return undefined;', '  }'];
  declaration.members.forEach(member => {
    if (ts.isConstructorDeclaration(member)) {
      return;
    }
    if (ts.isPropertyDeclaration(member)) {
      const property = emitAdapterProperty(ctx, adapter, member);
      if (property) {
        lines.push('', property);
      }
      return;
    }
    if (!ts.isMethodDeclaration(member) && !ts.isGetAccessor(member)) {
      fail(ctx, member, context, `Unsupported external adapter member: ${ts.SyntaxKind[member.kind]}`);
    }
    if (hasModifier(member, ts.SyntaxKind.PrivateKeyword) || hasModifier(member, ts.SyntaxKind.ProtectedKeyword)) {
      return;
    }
    lines.push(...emitAdapterMethod(ctx, adapter, member));
  });
  lines.push('}');
  return lines.join('\n');
}

export function emitAdapterProperty(
  ctx: GeneratorContext,
  adapter: Adapter,
  member: ts.PropertyDeclaration
): string | undefined {
  const context = adapter.symbol.context;
  if (!member.type || hasModifier(member, ts.SyntaxKind.PrivateKeyword) ||
      hasModifier(member, ts.SyntaxKind.ProtectedKeyword)) {
    return undefined;
  }
  collectExternalImports(ctx, member.type, context, adapter.publicModule);
  const name = member.name.getText(context.sourceFile);
  const value = valueForType(ctx, member.type, context, {
    environment: new Map(), publicModule: adapter.publicModule, stack: []
  });
  return `  public ${name}${member.questionToken ? '?' : ''}: ${member.type.getText(context.sourceFile)} = ${value};`;
}

export function emitAdapterMethod(
  ctx: GeneratorContext,
  adapter: Adapter,
  member: ts.MethodDeclaration | ts.GetAccessorDeclaration
): string[] {
  const context = adapter.symbol.context;
  if (!member.type) {
    fail(ctx, member, context, 'External adapter method requires an explicit return type');
  }
  collectExternalImports(ctx, member.type, context, adapter.publicModule);
  member.parameters.forEach(parameter => {
    if (parameter.type) {
      collectExternalImports(ctx, parameter.type, context, adapter.publicModule);
    }
  });
  const name = member.name.getText(context.sourceFile);
  const parameters = member.parameters.map(parameter => parameter.getText(context.sourceFile)).join(', ');
  const getter = ts.isGetAccessor(member);
  const signature = getter ? `public get ${name}(): ${member.type.getText(context.sourceFile)}` :
    `public ${hasModifier(member, ts.SyntaxKind.StaticKeyword) ? 'static ' : ''}${name}(${parameters}): ` +
      `${member.type.getText(context.sourceFile)}`;
  const lines = ['', `  ${signature} {`, wearableMockLog('    ', ctx.componentName)];
  if (normalizedTypeText(member.type) !== 'void') {
    lines.push(`    return ${valueForType(ctx, member.type, context, {
      environment: new Map(), publicModule: adapter.publicModule, stack: []
    })};`);
  }
  lines.push('  }');
  return lines;
}

export function collectExternalImports(
  ctx: GeneratorContext,
  type: ts.TypeNode,
  context: DeclarationContext,
  publicModule: string
): void {
  const visit = (node: ts.Node): void => {
    if (ts.isTypeReferenceNode(node) && ts.isIdentifier(node.typeName)) {
      const name = node.typeName.text;
      const builtins = ['Array', 'ReadonlyArray', 'Promise', 'int', 'double', 'float', 'long', 'short', 'byte',
        'Object'];
      if (!builtins.includes(name) && !context.declarations.has(name)) {
        ensureImport(ctx, name, publicModule, type);
      }
    }
    node.forEachChild(visit);
  };
  visit(type);
}
