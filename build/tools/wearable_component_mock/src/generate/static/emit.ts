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
import { SymbolReference, PropertyInfo, GeneratorContext } from './types';
import {
  heritageClauses, modifierText, decoratorText, normalizedTypeText, isComponentClass, componentFieldNeedsInitializer,
  nameIs
} from './astUtils';
import { wearableMockLog } from './log';
import { isExposedName, isExposedMember, fail, localSymbol, resolveReference } from './context';
import {
  constructClass, objectFromSource, unionBranchValue, assignedValue, compatibleTypes, typeProperties, arrayElementType,
  isArrayType,
  valueForType, arrayParent
} from './values';

export function emitTypeDeclaration(
  ctx: GeneratorContext,
  declaration: ts.InterfaceDeclaration | ts.TypeAliasDeclaration
): string {
  const sourceFile = ctx.main.sourceFile;
  const decorators = decoratorText(declaration, sourceFile);
  const modifiers = modifierText(declaration, sourceFile);
  const prefix = [decorators, modifiers].filter(Boolean).join('\n');
  if (ts.isTypeAliasDeclaration(declaration)) {
    const typeParameters = declaration.typeParameters ?
      `<${declaration.typeParameters.map(item => item.getText(sourceFile)).join(', ')}>` : '';
    return `${prefix}${prefix ? ' ' : ''}type ${declaration.name.text}${typeParameters} = ` +
      `${declaration.type.getText(sourceFile)};`;
  }
  const typeParameters = declaration.typeParameters ?
    `<${declaration.typeParameters.map(item => item.getText(sourceFile)).join(', ')}>` : '';
  const heritage = heritageClauses(declaration).map(clause => clause.getText(sourceFile)).join(' ');
  const members = declaration.members.map(member => {
    if (ts.isPropertySignature(member) || ts.isMethodSignature(member)) {
      return `  ${member.getText(sourceFile)};`.replace(/;;+$/, ';');
    }
    return fail(ctx, member, ctx.main, `Unsupported interface member: ${ts.SyntaxKind[member.kind]}`);
  });
  return `${prefix}${prefix ? ' ' : ''}interface ${declaration.name.text}${typeParameters}` +
    `${heritage ? ` ${heritage}` : ''} {\n${members.join('\n')}\n}`;
}

export function emitEnum(ctx: GeneratorContext, declaration: ts.EnumDeclaration): string {
  const sourceFile = ctx.main.sourceFile;
  const decorators = decoratorText(declaration, sourceFile);
  const modifiers = modifierText(declaration, sourceFile);
  const prefix = [decorators, modifiers].filter(Boolean).join('\n');
  const members = declaration.members.map(member => `  ${member.getText(sourceFile)},`);
  return `${prefix}${prefix ? ' ' : ''}enum ${declaration.name.text} {\n${members.join('\n')}\n}`;
}

export function emitExportList(ctx: GeneratorContext, declaration: ts.ExportDeclaration): string {
  if (!declaration.exportClause || !ts.isNamedExports(declaration.exportClause)) {
    fail(ctx, declaration, ctx.main, 'Unsupported export list');
  }
  const names = new Set<string>();
  declaration.exportClause.elements.forEach(element => {
    const exportedName = element.name.text;
    if (names.has(exportedName)) {
      fail(ctx, element, ctx.main, `Duplicate export "${exportedName}"`);
    }
    names.add(exportedName);
    const localName = (element.propertyName || element.name).text;
    if (!localSymbol(ctx, ctx.main, localName)) {
      fail(ctx, element, ctx.main, `Export list references missing local declaration "${localName}"`);
    }
  });
  const elements = declaration.exportClause.elements.map(element => {
    return `  ${element.getText(ctx.main.sourceFile)},`;
  }).join('\n');
  return `export {\n${elements}\n};`;
}

export function emitFunction(ctx: GeneratorContext, declaration: ts.FunctionDeclaration): string {
  if (!declaration.name) {
    fail(ctx, declaration, ctx.main, 'Anonymous function declarations are not supported');
  }
  const sourceFile = ctx.main.sourceFile;
  const decorators = decoratorText(declaration, sourceFile);
  const modifiers = modifierText(declaration, sourceFile);
  const typeParameters = declaration.typeParameters ?
    `<${declaration.typeParameters.map(item => item.getText(sourceFile)).join(', ')}>` : '';
  const parameters = declaration.parameters.map(parameter => parameter.getText(sourceFile)).join(', ');
  const returnType = declaration.type ? declaration.type.getText(sourceFile) : 'void';
  const prefix = [decorators, modifiers].filter(Boolean).join('\n');
  const name = declaration.name.text;
  const lines = [
    `${prefix}${prefix ? ' ' : ''}function ${name}${typeParameters}(${parameters}): ${returnType} {`,
    wearableMockLog('  ', isExposedName(ctx, name, declaration) ? name : ctx.componentName)
  ];
  const result = returnStatement(ctx, declaration, name);
  if (result) {
    lines.push(`  ${result}`);
  }
  lines.push('}');
  return lines.join('\n');
}

export function sortClasses(ctx: GeneratorContext, classes: ts.ClassDeclaration[]): ts.ClassDeclaration[] {
  const byName = new Map<string, ts.ClassDeclaration>();
  classes.forEach(declaration => {
    if (declaration.name) {
      byName.set(declaration.name.text, declaration);
    }
  });
  const ordered: ts.ClassDeclaration[] = [];
  const states = new Map<string, number>();
  const visit = (declaration: ts.ClassDeclaration): void => {
    const name = declaration.name ? declaration.name.text : '';
    if (states.get(name) === 2) {
      return;
    }
    if (states.get(name) === 1) {
      throw new Error(`${ctx.declarationPath}: cyclic class inheritance involving ${name}`);
    }
    states.set(name, 1);
    visitParentClasses(declaration, byName, visit);
    states.set(name, 2);
    ordered.push(declaration);
  };
  classes.forEach(visit);
  return ordered;
}

function visitParentClasses(declaration: ts.ClassDeclaration, byName: Map<string, ts.ClassDeclaration>,
  visit: (declaration: ts.ClassDeclaration) => void): void {
  heritageClauses(declaration).forEach(clause => {
    if (clause.token !== ts.SyntaxKind.ExtendsKeyword) {
      return;
    }
    clause.types.forEach(type => visitHeritageParent(type, byName, visit));
  });
}

function visitHeritageParent(type: ts.ExpressionWithTypeArguments, byName: Map<string, ts.ClassDeclaration>,
  visit: (declaration: ts.ClassDeclaration) => void): void {
  if (!ts.isIdentifier(type.expression)) {
    return;
  }
  const parent = byName.get(type.expression.text);
  if (parent) {
    visit(parent);
  }
}

export function emitClass(ctx: GeneratorContext, declaration: ts.ClassDeclaration): string {
  if (!declaration.name) {
    fail(ctx, declaration, ctx.main, 'Anonymous classes are not supported');
  }
  const sourceFile = ctx.main.sourceFile;
  const name = declaration.name.text;
  const component = isComponentClass(declaration, sourceFile);
  const decorators = decoratorText(declaration, sourceFile);
  const modifiers = modifierText(declaration, sourceFile);
  const typeParameters = declaration.typeParameters ?
    `<${declaration.typeParameters.map(item => item.getText(sourceFile)).join(', ')}>` : '';
  const heritage = heritageClauses(declaration).map(clause => clause.getText(sourceFile)).join(' ');
  if (component && heritage) {
    fail(ctx, declaration, ctx.main, `Component struct ${name} cannot have heritage clauses`);
  }
  const prefix = [decorators, modifiers].filter(Boolean).join('\n');
  const keyword = component ? 'struct' : 'class';
  const members = emitInertFields(ctx, declaration, name);
  declaration.members.forEach(member => {
    const text = emitClassMember(ctx, declaration, member, component, name);
    if (text) {
      members.push(text);
    }
  });
  return `${prefix}${prefix ? ' ' : ''}${keyword} ${name}${typeParameters}` +
    `${heritage ? ` ${heritage}` : ''} {\n${members.join('\n\n')}\n}`;
}

export function emitInertFields(ctx: GeneratorContext, declaration: ts.ClassDeclaration, name: string): string[] {
  const sourceFile = ctx.main.sourceFile;
  const members: string[] = [];
  const getInstance = declaration.members.some(member => ts.isMethodDeclaration(member) &&
    member.name.getText(sourceFile) === 'getInstance' &&
    hasModifier(member, ts.SyntaxKind.StaticKeyword) && member.type && normalizedTypeText(member.type) === name);
  if (getInstance) {
    const instance = constructClass(ctx, { context: ctx.main, declaration, requestedName: name }, undefined, {
      environment: new Map(), stack: []
    });
    members.push(`  private static __wearableMockInstance: ${name} = ${instance};`);
  }
  declaration.members.filter(ts.isMethodDeclaration).forEach(member => {
    if (hasModifier(member, ts.SyntaxKind.StaticKeyword) || !member.name.getText(sourceFile).startsWith('get')) {
      return;
    }
    const symbol = localClassReturn(ctx, member);
    if (!symbol) {
      return;
    }
    const methodName = member.name.getText(sourceFile);
    const instance = constructClass(ctx, symbol, undefined, {
      environment: new Map(), stack: []
    });
    members.push(`  private __wearableMockValue_${methodName}: ${member.type?.getText(sourceFile)} = ${instance};`);
  });
  return members;
}

export function emitClassMember(
  ctx: GeneratorContext,
  declaration: ts.ClassDeclaration,
  member: ts.ClassElement,
  component: boolean,
  name: string
): string {
  if (ts.isPropertyDeclaration(member)) {
    return emitProperty(ctx, declaration, member, component);
  }
  if (ts.isConstructorDeclaration(member)) {
    return emitConstructor(ctx, declaration, member);
  }
  if (ts.isMethodDeclaration(member)) {
    return emitMethod(ctx, declaration, member);
  }
  if (ts.isGetAccessor(member)) {
    return emitGetter(ctx, declaration, member);
  }
  return fail(ctx, member, ctx.main, `Unsupported class member in ${name}: ${ts.SyntaxKind[member.kind]}`);
}

export function emitProperty(
  ctx: GeneratorContext,
  owner: ts.ClassDeclaration,
  member: ts.PropertyDeclaration,
  component: boolean
): string {
  if (!member.type) {
    fail(ctx, member, ctx.main,
      `Field ${owner.name?.text}.${member.name.getText(ctx.main.sourceFile)} requires a type`);
  }
  if (member.initializer) {
    fail(ctx, member, ctx.main,
      'Declaration field initializers are unexpected; refusing to execute declaration code');
  }
  const sourceFile = ctx.main.sourceFile;
  const decorators = decoratorText(member, sourceFile);
  const modifiers = modifierText(member, sourceFile);
  const optional = !!member.questionToken;
  let initializer = '';
  const constructors = owner.members.filter(ts.isConstructorDeclaration);
  const optionalConstructor = constructors.some(ctor => ctor.parameters.length && ctor.parameters[0].questionToken);
  const needsValue = !component || componentFieldNeedsInitializer(member, sourceFile) || !!member.exclamationToken;
  if (optional) {
    initializer = ' = undefined';
  } else if (needsValue && (!constructors.length || optionalConstructor || component)) {
    initializer = ` = ${valueForType(ctx, member.type, ctx.main, {
      environment: new Map(),
      stack: []
    })}`;
  }
  const prefix = decorators.replace(/\n/g, '\n  ');
  const property = `${modifiers ? `${modifiers} ` : ''}${member.name.getText(sourceFile)}` +
    `${member.questionToken ? '?' : ''}: ${member.type.getText(sourceFile)}${initializer};`;
  return `  ${prefix}${prefix ? '\n  ' : ''}${property}`;
}

export function emitConstructor(
  ctx: GeneratorContext,
  owner: ts.ClassDeclaration,
  member: ts.ConstructorDeclaration
): string {
  const sourceFile = ctx.main.sourceFile;
  const modifiers = modifierText(member, sourceFile);
  const parameters = member.parameters.map(parameter => parameter.getText(sourceFile)).join(', ');
  const lines = [`  ${modifiers ? `${modifiers} ` : ''}constructor(${parameters}) {`];
  const arrayItemType = arrayParent(ctx, owner);
  if (arrayItemType) {
    lines.push('    super();');
    lines.push(...emitArrayConstructorBody(ctx, owner, member, arrayItemType));
  } else {
    const parent = localParent(ctx, owner);
    if (parent) {
      lines.push(`    ${superCall(ctx, owner, member, parent)}`);
    }
    lines.push(...emitConstructorAssignments(ctx, owner, member));
  }
  lines.push('  }');
  return lines.join('\n');
}

export function emitConstructorAssignments(
  ctx: GeneratorContext,
  owner: ts.ClassDeclaration,
  member: ts.ConstructorDeclaration
): string[] {
  const parameter = member.parameters[0];
  if (!parameter || !parameter.type) {
    return defaultFieldAssignments(ctx, owner);
  }
  const assignments = parameterFieldAssignments(ctx, owner, parameter);
  if (!parameter.questionToken) {
    return assignments;
  }
  const lines = [`    if (${parameter.name.getText(ctx.main.sourceFile)} !== undefined) {`];
  assignments.forEach(assignment => lines.push(`  ${assignment}`));
  lines.push('    }');
  return lines;
}

export function parameterFieldAssignments(
  ctx: GeneratorContext,
  owner: ts.ClassDeclaration,
  parameter: ts.ParameterDeclaration
): string[] {
  const parameterName = parameter.name.getText(ctx.main.sourceFile);
  const properties = typeProperties(ctx, parameter.type as ts.TypeNode, ctx.main, new Map());
  const assignments: string[] = [];
  owner.members.filter(ts.isPropertyDeclaration).forEach(field => {
    const assignment = parameterFieldAssignment(ctx, field, parameter, properties, parameterName);
    if (assignment) {
      assignments.push(assignment);
    }
  });
  return assignments;
}

export function parameterFieldAssignment(
  ctx: GeneratorContext,
  field: ts.PropertyDeclaration,
  parameter: ts.ParameterDeclaration,
  properties: Map<string, PropertyInfo[]> | undefined,
  parameterName: string
): string | undefined {
  if (!field.type || !ts.isIdentifier(field.name)) {
    return undefined;
  }
  const match = properties && properties.get(field.name.text);
  const assignmentOptions = {
    environment: new Map<string, ts.TypeNode>(), stack: []
  };
  let value = unionBranchValue(ctx, parameter.type as ts.TypeNode, field, parameterName, assignmentOptions);
  if (!value && match) {
    value = assignedValue(ctx, field.type, match, `${parameterName}.${field.name.text}`,
      assignmentOptions, !!field.questionToken);
  }
  if (!value && !field.questionToken) {
    value = valueForType(ctx, field.type, ctx.main, assignmentOptions);
  }
  return value ? `    this.${field.name.text} = ${value};` : undefined;
}

export function defaultFieldAssignments(ctx: GeneratorContext, owner: ts.ClassDeclaration): string[] {
  const lines: string[] = [];
  owner.members.filter(ts.isPropertyDeclaration).forEach(field => {
    if (field.type && !field.questionToken && ts.isIdentifier(field.name)) {
      lines.push(`    this.${field.name.text} = ${valueForType(ctx, field.type, ctx.main, {
        environment: new Map(), stack: []
      })};`);
    }
  });
  return lines;
}

export function superCall(
  ctx: GeneratorContext,
  owner: ts.ClassDeclaration,
  ctor: ts.ConstructorDeclaration,
  parent: SymbolReference
): string {
  if (!ts.isClassDeclaration(parent.declaration)) {
    fail(ctx, owner, ctx.main, 'Local parent must be a class');
  }
  const parentCtors = parent.declaration.members.filter(ts.isConstructorDeclaration);
  if (!parentCtors.length || !parentCtors[0].parameters.length) {
    return 'super();';
  }
  if (!ctor.parameters.length) {
    fail(ctx, ctor, ctx.main,
      `Constructor for ${owner.name?.text} must pass an argument to ${parent.declaration.name?.text}`);
  }
  const source = ctor.parameters[0];
  const target = parentCtors[0].parameters[0];
  if (!source.type || !target.type || !compatibleTypes(ctx, source.type, target.type, ctx.main, parent.context)) {
    fail(ctx, ctor, ctx.main, `Unsupported constructor argument adaptation from ${owner.name?.text} ` +
      `to ${parent.declaration.name?.text}`);
  }
  return `super(${source.name.getText(ctx.main.sourceFile)});`;
}

export function localParent(ctx: GeneratorContext, owner: ts.ClassDeclaration): SymbolReference | undefined {
  const heritage = heritageClauses(owner).filter(clause => clause.token === ts.SyntaxKind.ExtendsKeyword)[0];
  if (!heritage || !heritage.types.length || !ts.isIdentifier(heritage.types[0].expression)) {
    return undefined;
  }
  const name = heritage.types[0].expression.text;
  if (name === 'Array') {
    return undefined;
  }
  const parent = resolveReference(ctx, ctx.main, name);
  if (!parent) {
    fail(ctx, owner, ctx.main, `Cannot resolve base class ${name}`);
  }
  if (parent.context !== ctx.main) {
    fail(ctx, owner, ctx.main, `Extending external/native class ${name} is not supported for an inert mock`);
  }
  return parent;
}

export function emitArrayConstructorBody(
  ctx: GeneratorContext,
  owner: ts.ClassDeclaration,
  ctor: ts.ConstructorDeclaration,
  itemType: ts.TypeNode
): string[] {
  const parameter = ctor.parameters[0];
  if (!parameter || !parameter.type || !ts.isIdentifier(parameter.name)) {
    fail(ctx, ctor, ctx.main, `Array constructor for ${owner.name?.text} requires one named, typed parameter`);
  }
  if (['int', 'number'].includes(normalizedTypeText(parameter.type))) {
    return [`    this.length = ${parameter.name.text};`];
  }
  if (!isArrayType(ctx, parameter.type, ctx.main, new Map())) {
    fail(ctx, ctor, ctx.main, `Unsupported Array constructor parameter ${normalizedTypeText(parameter.type)}`);
  }
  if (!ts.isTypeReferenceNode(itemType) || !ts.isIdentifier(itemType.typeName)) {
    fail(ctx, ctor, ctx.main, 'Array item type must name a local data class');
  }
  const item = resolveReference(ctx, ctx.main, itemType.typeName.text);
  if (!item || !ts.isClassDeclaration(item.declaration)) {
    fail(ctx, ctor, ctx.main, `Array item ${itemType.getText(ctx.main.sourceFile)} is not a local class`);
  }
  const elementType = arrayElementType(ctx, parameter.type, ctx.main, new Map());
  if (!elementType) {
    fail(ctx, ctor, ctx.main, 'Cannot determine Array constructor element type');
  }
  return [
    `    for (let item of ${parameter.name.text}) {`,
    `      super.push(${arrayItemValue(ctx, itemType, 'item', elementType)});`,
    '    }'
  ];
}

export function emitMethod(ctx: GeneratorContext, owner: ts.ClassDeclaration, member: ts.MethodDeclaration): string {
  const sourceFile = ctx.main.sourceFile;
  const ownerName = owner.name ? owner.name.text : 'Component';
  const name = member.name.getText(sourceFile);
  const component = isComponentClass(owner, sourceFile);
  const decorators = decoratorText(member, sourceFile, component && name === 'build');
  const modifiers = modifierText(member, sourceFile);
  const typeParameters = member.typeParameters ?
    `<${member.typeParameters.map(item => item.getText(sourceFile)).join(', ')}>` : '';
  const parameters = member.parameters.map(parameter => parameter.getText(sourceFile)).join(', ');
  if (!member.type) {
    fail(ctx, member, ctx.main, `Method ${ownerName}.${name} requires an explicit return type`);
  }
  const exposed = isExposedMember(ctx, owner, member, component, sourceFile);
  const lines = [
    `  ${decorators}${decorators ? '\n  ' : ''}${modifiers ? `${modifiers} ` : ''}${name}${typeParameters}` +
      `(${parameters}): ${member.type.getText(sourceFile)} {`,
    wearableMockLog('    ', ownerName, exposed ? name : undefined)
  ];
  if (arrayParent(ctx, owner) && !hasModifier(member, ts.SyntaxKind.StaticKeyword)) {
    lines.push(...emitArrayMethodBody(ctx, member, arrayParent(ctx, owner) as ts.TypeNode));
  } else {
    const result = returnStatement(ctx, member, ownerName, member);
    if (result) {
      lines.push(`    ${result}`);
    }
  }
  lines.push('  }');
  return lines.join('\n');
}

export function emitArrayMethodBody(
  ctx: GeneratorContext,
  member: ts.MethodDeclaration,
  itemType: ts.TypeNode
): string[] {
  const sourceFile = ctx.main.sourceFile;
  const name = member.name.getText(sourceFile);
  if (['push', 'unshift'].includes(name)) {
    const args = member.parameters.map(parameter => {
      const parameterName = parameter.name.getText(sourceFile);
      return arrayItemValue(ctx, itemType, parameterName, parameter.type);
    });
    const call = `super.${name}(${args.join(', ')})`;
    const result = member.type && normalizedTypeText(member.type) === 'int' ? `${call}.toInt()` : call;
    return [`    return ${result};`];
  }
  if (['pop', 'shift'].includes(name)) {
    return [`    return super.${name}();`];
  }
  if (name === 'splice') {
    const lines: string[] = [];
    member.parameters.forEach(parameter => {
      if (parameter.type && ts.isUnionTypeNode(parameter.type) &&
          parameter.type.types.some(type => type.kind === ts.SyntaxKind.UndefinedKeyword) &&
          ts.isIdentifier(parameter.name)) {
        lines.push(`    if (${parameter.name.text} === undefined) {`, `      ${parameter.name.text} = 0;`, '    }');
      }
    });
    const args = member.parameters.map(parameter => {
      return `${parameter.dotDotDotToken ? '...' : ''}${parameter.name.getText(sourceFile)}`;
    });
    lines.push(`    return super.splice(${args.join(', ')});`);
    return lines;
  }
  return fail(ctx, member, ctx.main, `Unsupported Array subclass method ${name}`);
}

export function arrayItemValue(
  ctx: GeneratorContext,
  itemType: ts.TypeNode,
  expression: string,
  sourceType: ts.TypeNode | undefined
): string {
  if (!sourceType || !ts.isTypeReferenceNode(itemType) || !ts.isIdentifier(itemType.typeName)) {
    fail(ctx, itemType, ctx.main, 'Array mutation requires typed parameters and a named item class');
  }
  const item = resolveReference(ctx, ctx.main, itemType.typeName.text);
  if (!item || !ts.isClassDeclaration(item.declaration)) {
    fail(ctx, itemType, ctx.main, 'Array mutation item type must resolve to a local class');
  }
  if (compatibleTypes(ctx, sourceType, itemType, ctx.main, ctx.main)) {
    return expression;
  }
  const ctor = item.declaration.members.filter(ts.isConstructorDeclaration)[0];
  const configType = ctor && ctor.parameters[0] && ctor.parameters[0].type;
  if (!configType) {
    fail(ctx, itemType, ctx.main,
      `Cannot adapt array item ${normalizedTypeText(sourceType)} without an item constructor`);
  }
  if (compatibleTypes(ctx, sourceType, configType, ctx.main, item.context)) {
    return `new ${itemType.typeName.text}(${expression})`;
  }
  // ArkTS checks `as` at runtime: adapt the item with an object literal instead of casting it.
  const adapted = objectFromSource(ctx, configType, item.context, sourceType, expression, {
    environment: new Map<string, ts.TypeNode>(), stack: []
  });
  if (!adapted) {
    fail(ctx, itemType, ctx.main,
      `Cannot adapt array item ${normalizedTypeText(sourceType)} to ${normalizedTypeText(configType)}`);
  }
  return `new ${itemType.typeName.text}(${adapted})`;
}

export function emitGetter(
  ctx: GeneratorContext,
  owner: ts.ClassDeclaration,
  member: ts.GetAccessorDeclaration
): string {
  if (!member.type) {
    fail(ctx, member, ctx.main, 'Getter requires an explicit return type');
  }
  const sourceFile = ctx.main.sourceFile;
  const ownerName = owner.name ? owner.name.text : 'Component';
  const name = member.name.getText(sourceFile);
  const decorators = decoratorText(member, sourceFile);
  const modifiers = modifierText(member, sourceFile);
  const exposed = isExposedMember(ctx, owner, member, isComponentClass(owner, sourceFile), sourceFile);
  return [
    `  ${decorators}${decorators ? '\n  ' : ''}${modifiers ? `${modifiers} ` : ''}get ${name}(): ` +
      `${member.type.getText(sourceFile)} {`,
    wearableMockLog('    ', ownerName, exposed ? `get ${name}` : undefined),
    `    return ${valueForType(ctx, member.type, ctx.main, {
      environment: new Map(), stack: []
    })};`,
    '  }'
  ].join('\n');
}

export function localClassReturn(ctx: GeneratorContext, member: ts.MethodDeclaration): SymbolReference | undefined {
  if (!member.type || !ts.isTypeReferenceNode(member.type) || !ts.isIdentifier(member.type.typeName)) {
    return undefined;
  }
  const symbol = resolveReference(ctx, ctx.main, member.type.typeName.text);
  return symbol && ts.isClassDeclaration(symbol.declaration) ? symbol : undefined;
}

export function returnStatement(
  ctx: GeneratorContext,
  callable: ts.FunctionDeclaration | ts.MethodDeclaration | ts.GetAccessorDeclaration,
  ownerName: string,
  method?: ts.MethodDeclaration
): string | undefined {
  const type = callable.type;
  if (!type || ['void', 'undefined'].includes(normalizedTypeText(type))) {
    return 'return;';
  }
  const text = normalizedTypeText(type);
  if (text === 'this') {
    return 'return this;';
  }
  if (text === ownerName && method && !hasModifier(method, ts.SyntaxKind.StaticKeyword)) {
    return 'return this;';
  }
  if (text === ownerName && method && nameIs(method, 'getInstance')) {
    return `return ${ownerName}.__wearableMockInstance;`;
  }
  if (ts.isTypeReferenceNode(type) && ts.isIdentifier(type.typeName)) {
    const symbol = resolveReference(ctx, ctx.main, type.typeName.text);
    if (symbol && ts.isClassDeclaration(symbol.declaration)) {
      if (method && !hasModifier(method, ts.SyntaxKind.StaticKeyword) &&
        method.name.getText(ctx.main.sourceFile).startsWith('get')) {
        return `return this.__wearableMockValue_${method.name.getText(ctx.main.sourceFile)};`;
      }
      const source = method && hasModifier(method, ts.SyntaxKind.StaticKeyword) ? method.parameters[0] : undefined;
      const value = constructClass(ctx, symbol, source, {
        environment: new Map(), publicModule: symbol.publicModule, stack: []
      });
      return `return ${value};`;
    }
  }
  return `return ${valueForType(ctx, type, ctx.main, {
    environment: new Map(), stack: []
  })};`;
}
