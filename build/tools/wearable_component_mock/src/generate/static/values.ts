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
import {
  TypeEnvironment, DeclarationContext, SymbolReference, PropertyInfo, SelectedBranch, ValueOptions, GeneratorContext
} from './types';
import {
  heritageClauses, normalizedTypeText, isComponentClass, firstTypeArgument, keywordValueForType, environmentType,
  unionRank
} from './astUtils';
import { fail, resolveReference } from './context';
import { ensureImport } from './imports';

export function arrayParent(ctx: GeneratorContext, owner: ts.ClassDeclaration): ts.TypeNode | undefined {
  const heritage = heritageClauses(owner).filter(clause => clause.token === ts.SyntaxKind.ExtendsKeyword)[0];
  if (!heritage || !heritage.types.length) {
    return undefined;
  }
  const type = heritage.types[0];
  if (!ts.isIdentifier(type.expression) || type.expression.text !== 'Array') {
    return undefined;
  }
  if (!type.typeArguments || type.typeArguments.length !== 1) {
    fail(ctx, owner, ctx.main, 'Array subclasses must declare exactly one item type');
  }
  return type.typeArguments[0];
}

export function constructClass(
  ctx: GeneratorContext,
  symbol: SymbolReference,
  source: ts.ParameterDeclaration | undefined,
  options: ValueOptions
): string {
  const declaration = symbol.declaration;
  if (!ts.isClassDeclaration(declaration) || !declaration.name) {
    throw new Error('Internal error: constructClass requires a named class');
  }
  if (isComponentClass(declaration, symbol.context.sourceFile)) {
    fail(ctx, declaration, symbol.context,
      `Component struct ${declaration.name.text} cannot be constructed as a data object`);
  }
  if (hasModifier(declaration, ts.SyntaxKind.AbstractKeyword)) {
    fail(ctx, declaration, symbol.context, `Cannot instantiate abstract class ${declaration.name.text}`);
  }
  const name = symbolExpression(ctx, symbol, options, declaration);
  const constructors = declaration.members.filter(ts.isConstructorDeclaration);
  if (!constructors.length) {
    return `new ${name}()`;
  }
  const args = constructorArguments(ctx, symbol, constructors[0], source, options);
  return `new ${name}(${args.join(', ')})`;
}

function constructorArguments(
  ctx: GeneratorContext,
  symbol: SymbolReference,
  ctor: ts.ConstructorDeclaration,
  source: ts.ParameterDeclaration | undefined,
  options: ValueOptions
): string[] {
  const args: string[] = [];
  ctor.parameters.forEach((parameter, index) => {
    const argument = constructorArgument(ctx, symbol, ctor, parameter, index, source, options);
    if (argument !== undefined) {
      args.push(argument);
    }
  });
  return args;
}

function constructorArgument(
  ctx: GeneratorContext,
  symbol: SymbolReference,
  ctor: ts.ConstructorDeclaration,
  parameter: ts.ParameterDeclaration,
  index: number,
  source: ts.ParameterDeclaration | undefined,
  options: ValueOptions
): string | undefined {
  const declaration = symbol.declaration as ts.ClassDeclaration;
  if (parameter.questionToken && index >= ctor.parameters.length - 1 && !source) {
    return undefined;
  }
  if (!parameter.type) {
    fail(ctx, parameter, symbol.context, `Constructor parameter in ${declaration.name?.text} requires a type`);
  }
  if (source && index === 0 && source.type) {
    return sourceArgument(ctx, symbol, parameter, source, options);
  }
  if (isArrayType(ctx, parameter.type, symbol.context, new Map())) {
    return `[] as ${firstConcreteArrayType(ctx, parameter.type, symbol.context, new Map())}`;
  }
  return valueForType(ctx, parameter.type, symbol.context, options);
}

function sourceArgument(
  ctx: GeneratorContext,
  symbol: SymbolReference,
  parameter: ts.ParameterDeclaration,
  source: ts.ParameterDeclaration,
  options: ValueOptions
): string {
  const sourceType = source.type as ts.TypeNode;
  const parameterType = parameter.type as ts.TypeNode;
  if (compatibleTypes(ctx, sourceType, parameterType, ctx.main, symbol.context)) {
    return source.name.getText(ctx.main.sourceFile);
  }
  const adapted = objectFromSource(ctx, parameterType, symbol.context, sourceType,
    source.name.getText(ctx.main.sourceFile), options);
  if (adapted) {
    return adapted;
  }
  return fail(ctx, parameter, symbol.context,
    `Cannot adapt ${normalizedTypeText(sourceType)} to constructor parameter ` +
    `${normalizedTypeText(parameterType)}`);
}

export function objectFromSource(
  ctx: GeneratorContext,
  targetType: ts.TypeNode,
  targetContext: DeclarationContext,
  sourceType: ts.TypeNode,
  sourceExpression: string,
  options: ValueOptions
): string | undefined {
  const targets = ts.isUnionTypeNode(targetType) ? targetType.types : [targetType];
  const sourceProperties = typeProperties(ctx, sourceType, ctx.main, options.environment);
  if (!sourceProperties) {
    return undefined;
  }
  const selected = selectUnionBranch(ctx, targets, targetContext, sourceProperties, options.environment);
  if (!selected) {
    return undefined;
  }
  const typeText = selected.type.getText(targetContext.sourceFile);
  const common = objectFieldsFromSource(ctx, selected.properties, sourceProperties, sourceExpression, options);
  if (!common) {
    return undefined;
  }
  const fallback = `{ ${common.join(', ')} } as ${typeText}`;
  if (!ts.isUnionTypeNode(sourceType)) {
    return fallback;
  }
  const branches = namedUnionBranches(ctx, sourceType, options.environment);
  if (!branches) {
    return fallback;
  }
  // After every instanceof check the source is narrowed to `never`, so the last branch
  // uses defaults only and must not read the source.
  const defaults = objectFieldsFromSource(ctx, selected.properties, new Map(), sourceExpression, options);
  if (!defaults) {
    return undefined;
  }
  // ArkTS checks `as` at runtime and forbids `in`, so a union source is narrowed with instanceof.
  let result = `{ ${defaults.join(', ')} } as ${typeText}`;
  for (let index = branches.length - 1; index >= 0; index--) {
    const branch = branches[index];
    const fields = objectFieldsFromSource(ctx, selected.properties, branch.properties, sourceExpression, options);
    if (!fields) {
      return undefined;
    }
    result = `${sourceExpression} instanceof ${branch.name} ? ` +
      `{ ${fields.join(', ')} } as ${typeText} : ${result}`;
  }
  return result;
}

function namedUnionBranches(ctx: GeneratorContext, union: ts.UnionTypeNode,
  environment: TypeEnvironment): Array<{ name: string; properties: Map<string, PropertyInfo[]> }> | undefined {
  const branches: Array<{ name: string; properties: Map<string, PropertyInfo[]> }> = [];
  for (const branch of union.types) {
    if (!ts.isTypeReferenceNode(branch) || !ts.isIdentifier(branch.typeName)) {
      return undefined;
    }
    const symbol = resolveReference(ctx, ctx.main, branch.typeName.text);
    if (!symbol || (!ts.isInterfaceDeclaration(symbol.declaration) && !ts.isClassDeclaration(symbol.declaration))) {
      return undefined;
    }
    const properties = typeProperties(ctx, branch, ctx.main, environment);
    if (!properties) {
      return undefined;
    }
    branches.push({ name: branch.typeName.text, properties });
  }
  return branches;
}

export function selectUnionBranch(
  ctx: GeneratorContext,
  targets: readonly ts.TypeNode[],
  targetContext: DeclarationContext,
  sourceProperties: Map<string, PropertyInfo[]>,
  environment: TypeEnvironment
): SelectedBranch | undefined {
  let selected: SelectedBranch | undefined;
  let selectedScore = -1;
  targets.forEach(candidate => {
    const properties = typeProperties(ctx, candidate, targetContext, environment);
    if (!properties) {
      return;
    }
    const score = branchScore(ctx, properties, sourceProperties);
    if (score > selectedScore) {
      selected = { type: candidate, properties };
      selectedScore = score;
    }
  });
  return selected;
}

export function branchScore(
  ctx: GeneratorContext,
  properties: Map<string, PropertyInfo[]>,
  sourceProperties: Map<string, PropertyInfo[]>
): number {
  let score = 0;
  properties.forEach((property, name) => {
    if (sourceProperties.has(name)) {
      score += 2;
    } else if (property.some(item => !item.optional && ts.isLiteralTypeNode(item.type))) {
      score++;
    }
  });
  return score;
}

export function objectFieldsFromSource(
  ctx: GeneratorContext,
  targetProperties: Map<string, PropertyInfo[]>,
  sourceProperties: Map<string, PropertyInfo[]>,
  sourceExpression: string,
  options: ValueOptions
): string[] | undefined {
  const fields: string[] = [];
  let valid = true;
  targetProperties.forEach((properties, name) => {
    if (!valid) {
      return;
    }
    const target = properties[0];
    const source = sourceProperties.get(name);
    if (source) {
      const value = assignedValue(ctx, target.type, source, `${sourceExpression}.${name}`, options,
        properties.every(property => property.optional));
      if (!value) {
        valid = false;
        return;
      }
      fields.push(`${name}: ${value}`);
    } else if (properties.some(property => !property.optional)) {
      fields.push(`${name}: ${valueForType(ctx, target.type, target.context, options)}`);
    }
  });
  return valid ? fields : undefined;
}

export function unionBranchValue(
  ctx: GeneratorContext,
  union: ts.TypeNode,
  field: ts.PropertyDeclaration,
  parameterName: string,
  options: ValueOptions
): string | undefined {
  if (!ts.isUnionTypeNode(union) || !field.type || !ts.isIdentifier(field.name)) {
    return undefined;
  }
  const branches = namedUnionBranches(ctx, union, options.environment);
  if (!branches) {
    return undefined;
  }
  // ArkTS checks `as` at runtime, forbids `in`, and rejects reading a member whose type differs
  // across union objects, so the union is narrowed with instanceof instead of a discriminant.
  let found = false;
  let result = field.questionToken ? 'undefined' : valueForType(ctx, field.type, ctx.main, options);
  for (let index = branches.length - 1; index >= 0; index--) {
    const source = branches[index].properties.get(field.name.text);
    if (!source) {
      continue;
    }
    const expression = `${parameterName}.${field.name.text}`;
    const value = assignedValue(ctx, field.type, source, expression, options, !!field.questionToken);
    if (!value) {
      return undefined;
    }
    result = `${parameterName} instanceof ${branches[index].name} ? ${value} : ${result}`;
    found = true;
  }
  return found ? result : undefined;
}

export function assignedValue(
  ctx: GeneratorContext,
  targetType: ts.TypeNode,
  sources: PropertyInfo[],
  expression: string,
  options: ValueOptions,
  targetOptional: boolean
): string | undefined {
  const source = sources[0];
  const optional = sources.some(item => item.optional);
  const constructorArgument = optional ? `${expression}!` : expression;
  let value: string | undefined;
  if (compatibleTypes(ctx, source.type, targetType, source.context, ctx.main)) {
    value = expression;
  } else if (ts.isTypeReferenceNode(targetType) && ts.isIdentifier(targetType.typeName)) {
    const typeName = targetType.typeName;
    const target = resolveReference(ctx, ctx.main, typeName.text);
    if (target) {
      value = constructedValue(ctx, typeName, target, sources, constructorArgument, options);
    }
  }
  if (!value) {
    return undefined;
  }
  if (optional) {
    if (value !== expression) {
      const fallback = targetOptional ? 'undefined' : valueForType(ctx, targetType, ctx.main, options);
      return `${expression} === undefined ? ${fallback} : ${value}`;
    }
    if (!targetOptional && !isNullableType(ctx, targetType)) {
      return `${expression} ?? ${valueForType(ctx, targetType, ctx.main, options)}`;
    }
  }
  return value;
}

function constructedValue(
  ctx: GeneratorContext,
  typeName: ts.Identifier,
  target: SymbolReference,
  sources: PropertyInfo[],
  constructorArgument: string,
  options: ValueOptions
): string | undefined {
  if (!ts.isClassDeclaration(target.declaration)) {
    return undefined;
  }
  const name = typeName.text;
  if (arrayParent(ctx, target.declaration) &&
    sources.every(item => isArrayType(ctx, item.type, item.context, options.environment))) {
    return `new ${name}(${constructorArgument})`;
  }
  const ctor = target.declaration.members.filter(ts.isConstructorDeclaration)[0];
  const parameter = ctor && ctor.parameters[0];
  if (!parameter || !parameter.type) {
    return undefined;
  }
  const parameterType = parameter.type;
  const adaptable = sources.every(item => compatibleTypes(ctx, item.type, parameterType, item.context, target.context));
  return adaptable ? `new ${name}(${constructorArgument})` : undefined;
}

export function isNullableType(ctx: GeneratorContext, type: ts.TypeNode): boolean {
  return ts.isUnionTypeNode(type) && type.types.some(item => {
    return item.kind === ts.SyntaxKind.UndefinedKeyword || item.kind === ts.SyntaxKind.NullKeyword;
  });
}

export function compatibleTypes(
  ctx: GeneratorContext,
  source: ts.TypeNode,
  target: ts.TypeNode,
  sourceContext: DeclarationContext,
  targetContext: DeclarationContext
): boolean {
  if (normalizedTypeText(source) === normalizedTypeText(target)) {
    return true;
  }
  if (target.kind === ts.SyntaxKind.AnyKeyword || target.kind === ts.SyntaxKind.UnknownKeyword) {
    return true;
  }
  if (ts.isParenthesizedTypeNode(source)) {
    return compatibleTypes(ctx, source.type, target, sourceContext, targetContext);
  }
  if (ts.isParenthesizedTypeNode(target)) {
    return compatibleTypes(ctx, source, target.type, sourceContext, targetContext);
  }
  if (ts.isUnionTypeNode(target)) {
    return target.types.some(candidate => compatibleTypes(ctx, source, candidate, sourceContext, targetContext));
  }
  if (ts.isUnionTypeNode(source)) {
    return source.types.every(candidate => compatibleTypes(ctx, candidate, target, sourceContext, targetContext));
  }
  return referenceCompatible(ctx, source, target, sourceContext, targetContext);
}

export function referenceCompatible(
  ctx: GeneratorContext,
  source: ts.TypeNode,
  target: ts.TypeNode,
  sourceContext: DeclarationContext,
  targetContext: DeclarationContext
): boolean {
  if (!ts.isTypeReferenceNode(source) || !ts.isIdentifier(source.typeName) ||
      !ts.isTypeReferenceNode(target) || !ts.isIdentifier(target.typeName)) {
    return false;
  }
  const sourceSymbol = resolveReference(ctx, sourceContext, source.typeName.text);
  const targetSymbol = resolveReference(ctx, targetContext, target.typeName.text);
  if (!sourceSymbol || !targetSymbol) {
    return false;
  }
  if (sourceSymbol.context === targetSymbol.context && sourceSymbol.declaration === targetSymbol.declaration) {
    return true;
  }
  return heritageCompatible(ctx, sourceSymbol, targetSymbol);
}

export function heritageCompatible(
  ctx: GeneratorContext,
  sourceSymbol: SymbolReference,
  targetSymbol: SymbolReference
): boolean {
  if (!ts.isClassDeclaration(sourceSymbol.declaration) && !ts.isInterfaceDeclaration(sourceSymbol.declaration)) {
    return false;
  }
  return heritageClauses(sourceSymbol.declaration).some(clause => {
    return clause.token === ts.SyntaxKind.ExtendsKeyword && clause.types.some(heritage => {
      return ts.isIdentifier(heritage.expression) && !!targetSymbol.declaration.name &&
        heritage.expression.text === targetSymbol.declaration.name.text;
    });
  });
}

export function typeProperties(
  ctx: GeneratorContext,
  type: ts.TypeNode,
  context: DeclarationContext,
  environment: TypeEnvironment
): Map<string, PropertyInfo[]> | undefined {
  if (ts.isParenthesizedTypeNode(type)) {
    return typeProperties(ctx, type.type, context, environment);
  }
  if (ts.isUnionTypeNode(type)) {
    return unionTypeProperties(ctx, type, context, environment);
  }
  if (ts.isIntersectionTypeNode(type)) {
    return intersectionTypeProperties(ctx, type, context, environment);
  }
  if (ts.isTypeLiteralNode(type)) {
    return memberProperties(ctx, type.members, context);
  }
  if (!ts.isTypeReferenceNode(type) || !ts.isIdentifier(type.typeName)) {
    return undefined;
  }
  if (environment.has(type.typeName.text)) {
    return typeProperties(ctx, environment.get(type.typeName.text) as ts.TypeNode, context, environment);
  }
  const symbol = resolveReference(ctx, context, type.typeName.text);
  if (!symbol) {
    return undefined;
  }
  if (ts.isTypeAliasDeclaration(symbol.declaration)) {
    const nextEnvironment = aliasEnvironment(ctx, symbol.declaration, type, environment);
    return typeProperties(ctx, symbol.declaration.type, symbol.context, nextEnvironment);
  }
  if (!ts.isInterfaceDeclaration(symbol.declaration) && !ts.isClassDeclaration(symbol.declaration)) {
    return undefined;
  }
  return declaredTypeProperties(ctx, symbol, environment);
}

export function unionTypeProperties(
  ctx: GeneratorContext,
  type: ts.UnionTypeNode,
  context: DeclarationContext,
  environment: TypeEnvironment
): Map<string, PropertyInfo[]> | undefined {
  const branches = type.types.map(branch => typeProperties(ctx, branch, context, environment));
  if (branches.some(branch => !branch)) {
    return undefined;
  }
  const maps = branches as Array<Map<string, PropertyInfo[]>>;
  const result = new Map<string, PropertyInfo[]>();
  maps[0].forEach((properties, name) => {
    if (maps.every(branch => branch.has(name))) {
      result.set(name, maps.map(branch => branch.get(name) as PropertyInfo[]).reduce(
        (all, items) => all.concat(items), []));
    }
  });
  return result;
}

export function intersectionTypeProperties(
  ctx: GeneratorContext,
  type: ts.IntersectionTypeNode,
  context: DeclarationContext,
  environment: TypeEnvironment
): Map<string, PropertyInfo[]> | undefined {
  const result = new Map<string, PropertyInfo[]>();
  for (const branch of type.types) {
    const properties = typeProperties(ctx, branch, context, environment);
    if (!properties) {
      return undefined;
    }
    properties.forEach((value, name) => result.set(name, [value[0]]));
  }
  return result;
}

export function declaredTypeProperties(
  ctx: GeneratorContext,
  symbol: SymbolReference,
  environment: TypeEnvironment
): Map<string, PropertyInfo[]> {
  const declaration = symbol.declaration as ts.InterfaceDeclaration | ts.ClassDeclaration;
  const result = memberProperties(ctx, declaration.members, symbol.context);
  heritageClauses(declaration).forEach(clause => {
    if (clause.token !== ts.SyntaxKind.ExtendsKeyword) {
      return;
    }
    clause.types.forEach(heritage => mergeHeritageProperties(ctx, result, symbol, heritage, environment));
  });
  return result;
}

export function mergeHeritageProperties(
  ctx: GeneratorContext,
  result: Map<string, PropertyInfo[]>,
  symbol: SymbolReference,
  heritage: ts.ExpressionWithTypeArguments,
  environment: TypeEnvironment
): void {
  if (!ts.isIdentifier(heritage.expression)) {
    return;
  }
  const parent = resolveReference(ctx, symbol.context, heritage.expression.text, symbol.publicModule);
  if (!parent || (!ts.isInterfaceDeclaration(parent.declaration) && !ts.isClassDeclaration(parent.declaration))) {
    return;
  }
  const inherited = memberProperties(ctx, parent.declaration.members, parent.context);
  inherited.forEach((value, name) => result.set(name, value));
  heritageClauses(parent.declaration).forEach(parentClause => {
    parentClause.types.forEach(parentType => {
      mergeAncestorProperties(ctx, result, parent.context, parentType, environment);
    });
  });
}

export function mergeAncestorProperties(
  ctx: GeneratorContext,
  result: Map<string, PropertyInfo[]>,
  parentContext: DeclarationContext,
  parentType: ts.ExpressionWithTypeArguments,
  environment: TypeEnvironment
): void {
  if (!ts.isIdentifier(parentType.expression)) {
    return;
  }
  const synthetic = ts.factory.createTypeReferenceNode(parentType.expression.text, parentType.typeArguments);
  const inheritedParent = typeProperties(ctx, synthetic, parentContext, environment);
  if (inheritedParent) {
    inheritedParent.forEach((value, name) => result.set(name, value));
  }
}

export function memberProperties(
  ctx: GeneratorContext,
  members: ts.NodeArray<ts.TypeElement> | ts.NodeArray<ts.ClassElement>,
  context: DeclarationContext
): Map<string, PropertyInfo[]> {
  const result = new Map<string, PropertyInfo[]>();
  members.forEach(member => {
    if ((ts.isPropertySignature(member) || ts.isPropertyDeclaration(member)) && member.type &&
      ts.isIdentifier(member.name) &&
        !hasModifier(member, ts.SyntaxKind.PrivateKeyword) && !hasModifier(member, ts.SyntaxKind.ProtectedKeyword)) {
      result.set(member.name.text, [{ type: member.type, optional: !!member.questionToken, context }]);
    }
  });
  return result;
}

export function aliasEnvironment(
  ctx: GeneratorContext,
  alias: ts.TypeAliasDeclaration,
  reference: ts.TypeReferenceNode,
  parent: TypeEnvironment
): TypeEnvironment {
  const environment = new Map(parent);
  (alias.typeParameters || []).forEach((parameter, index) => {
    const argument = reference.typeArguments && reference.typeArguments[index];
    if (argument) {
      environment.set(parameter.name.text, argument);
    }
  });
  return environment;
}

export function firstConcreteArrayType(
  ctx: GeneratorContext,
  type: ts.TypeNode,
  context: DeclarationContext,
  environment: TypeEnvironment
): string {
  if (ts.isParenthesizedTypeNode(type)) {
    return firstConcreteArrayType(ctx, type.type, context, environment);
  }
  const mapped = environmentType(environment, type);
  if (mapped) {
    return firstConcreteArrayType(ctx, mapped, context, environment);
  }
  if (ts.isUnionTypeNode(type)) {
    for (const branch of type.types) {
      if (isArrayType(ctx, branch, context, environment)) {
        return firstConcreteArrayType(ctx, branch, context, environment);
      }
    }
  }
  if (ts.isTypeReferenceNode(type) && ts.isIdentifier(type.typeName)) {
    const symbol = resolveReference(ctx, context, type.typeName.text);
    if (symbol && ts.isTypeAliasDeclaration(symbol.declaration)) {
      return firstConcreteArrayType(ctx, symbol.declaration.type, symbol.context,
        aliasEnvironment(ctx, symbol.declaration, type, environment));
    }
  }
  const element = arrayElementType(ctx, type, context, environment);
  if (!element) {
    fail(ctx, type, context, 'Cannot determine a concrete empty-array element type');
  }
  return `Array<${normalizedTypeText(element)}>`;
}

export function arrayElementType(
  ctx: GeneratorContext,
  type: ts.TypeNode,
  context: DeclarationContext,
  environment: TypeEnvironment
): ts.TypeNode | undefined {
  if (ts.isParenthesizedTypeNode(type)) {
    return arrayElementType(ctx, type.type, context, environment);
  }
  const mapped = environmentType(environment, type);
  if (mapped) {
    return arrayElementType(ctx, mapped, context, environment);
  }
  if (ts.isArrayTypeNode(type)) {
    return type.elementType;
  }
  if (ts.isUnionTypeNode(type)) {
    const elements = type.types.map(branch => arrayElementType(ctx, branch, context, environment));
    if (elements.some(element => !element)) {
      return undefined;
    }
    return ts.setTextRange(ts.factory.createUnionTypeNode(elements as ts.TypeNode[]), type);
  }
  if (ts.isTypeReferenceNode(type) && ts.isIdentifier(type.typeName)) {
    if (['Array', 'ReadonlyArray'].includes(type.typeName.text)) {
      const element = firstTypeArgument(type);
      return element ? environmentType(environment, element) || element : undefined;
    }
    const symbol = resolveReference(ctx, context, type.typeName.text);
    if (symbol && ts.isTypeAliasDeclaration(symbol.declaration)) {
      return arrayElementType(ctx, symbol.declaration.type, symbol.context,
        aliasEnvironment(ctx, symbol.declaration, type, environment));
    }
  }
  return undefined;
}

export function isArrayType(
  ctx: GeneratorContext,
  type: ts.TypeNode,
  context: DeclarationContext,
  environment: TypeEnvironment
): boolean {
  if (ts.isArrayTypeNode(type) || ts.isTupleTypeNode(type)) {
    return true;
  }
  if (ts.isParenthesizedTypeNode(type)) {
    return isArrayType(ctx, type.type, context, environment);
  }
  if (ts.isUnionTypeNode(type)) {
    return type.types.every(item => isArrayType(ctx, item, context, environment));
  }
  if (environment.has(type.getText(context.sourceFile))) {
    return isArrayType(ctx, environment.get(type.getText(context.sourceFile)) as ts.TypeNode, context, environment);
  }
  if (ts.isTypeReferenceNode(type) && ts.isIdentifier(type.typeName)) {
    if (['Array', 'ReadonlyArray'].includes(type.typeName.text)) {
      return true;
    }
    const symbol = resolveReference(ctx, context, type.typeName.text);
    if (symbol && ts.isTypeAliasDeclaration(symbol.declaration)) {
      return isArrayType(ctx, symbol.declaration.type, symbol.context,
        aliasEnvironment(ctx, symbol.declaration, type, environment));
    }
  }
  return false;
}

export function valueForType(
  ctx: GeneratorContext,
  type: ts.TypeNode,
  context: DeclarationContext,
  options: ValueOptions
): string {
  const stackKey = `${context.filePath}:${type.pos}:${type.end}`;
  if (options.stack.includes(stackKey)) {
    fail(ctx, type, context, `Cyclic required value type ${type.getText(context.sourceFile)}`);
  }
  const next = { ...options, stack: options.stack.concat(stackKey) };
  const mapped = environmentType(options.environment, type);
  if (mapped) {
    return valueForType(ctx, mapped, context, next);
  }
  const keywordValue = keywordValueForType(type);
  if (keywordValue !== undefined) {
    return keywordValue;
  }
  const directValue = directValueForType(ctx, type, context, next);
  if (directValue !== undefined) {
    return directValue;
  }
  if (ts.isUnionTypeNode(type)) {
    return unionValueForType(ctx, type, context, next);
  }
  if (ts.isTypeLiteralNode(type) || ts.isIntersectionTypeNode(type)) {
    return objectValueForType(ctx, type, context, options, next);
  }
  if (ts.isTypeReferenceNode(type) && ts.isIdentifier(type.typeName)) {
    return referenceValueForType(ctx, type, type.typeName.text, context, options, next);
  }
  return fail(ctx, type, context, `Unsupported required value type: ${type.getText(context.sourceFile)}`);
}

export function directValueForType(
  ctx: GeneratorContext,
  type: ts.TypeNode,
  context: DeclarationContext,
  options: ValueOptions
): string | undefined {
  if (ts.isParenthesizedTypeNode(type)) {
    return valueForType(ctx, type.type, context, options);
  }
  if (ts.isLiteralTypeNode(type)) {
    return type.literal.getText(context.sourceFile);
  }
  if (ts.isArrayTypeNode(type) || ts.isTupleTypeNode(type)) {
    if (ts.isTupleTypeNode(type)) {
      const values = type.elements.map(element => valueForType(ctx, element, context, options));
      return `[${values.join(', ')}] as ${type.getText(context.sourceFile)}`;
    }
    return `[] as ${type.getText(context.sourceFile)}`;
  }
  if (ts.isFunctionTypeNode(type)) {
    if (type.type && normalizedTypeText(type.type) !== 'void') {
      return `() => ${valueForType(ctx, type.type, context, options)}`;
    }
    return '() => {}';
  }
  return undefined;
}

export function unionValueForType(
  ctx: GeneratorContext,
  type: ts.UnionTypeNode,
  context: DeclarationContext,
  options: ValueOptions
): string {
  const candidates = type.types.filter(candidate => candidate.kind !== ts.SyntaxKind.UndefinedKeyword &&
    candidate.kind !== ts.SyntaxKind.NullKeyword);
  const ordered = candidates.length ?
    candidates.slice().sort((left, right) => unionRank(left) - unionRank(right)) : Array.from(type.types);
  let lastError: Error | undefined;
  for (const candidate of ordered) {
    try {
      return valueForType(ctx, candidate, context, options);
    } catch (error) {
      lastError = error instanceof Error ? error : new Error(String(error));
    }
  }
  throw new Error(`No safe value for union ${type.getText(context.sourceFile)} in ${context.filePath}: ` +
    `${lastError?.message || 'empty union'}`);
}

export function objectValueForType(
  ctx: GeneratorContext,
  type: ts.TypeLiteralNode | ts.IntersectionTypeNode,
  context: DeclarationContext,
  options: ValueOptions,
  next: ValueOptions
): string {
  const properties = typeProperties(ctx, type, context, options.environment);
  if (!properties) {
    fail(ctx, type, context, 'Cannot construct required object type');
  }
  return objectValue(ctx, properties as Map<string, PropertyInfo[]>, type.getText(context.sourceFile), next);
}

export function referenceValueForType(
  ctx: GeneratorContext,
  type: ts.TypeReferenceNode,
  name: string,
  context: DeclarationContext,
  options: ValueOptions,
  next: ValueOptions
): string {
  if (['int', 'double', 'float', 'long', 'short', 'byte'].includes(name)) {
    return name === 'double' || name === 'float' ? '0.0' : '0';
  }
  if (name === 'Array' || name === 'ReadonlyArray') {
    return `[] as ${type.getText(context.sourceFile)}`;
  }
  if (name === 'Promise') {
    const item = firstTypeArgument(type);
    if (!item || normalizedTypeText(item) === 'void') {
      return 'Promise.resolve()';
    }
    return `Promise.resolve(${valueForType(ctx, item, context, next)})`;
  }
  const symbol = resolveReference(ctx, context, name, options.publicModule);
  if (!symbol) {
    fail(ctx, type, context, `Unsupported unresolved value type "${name}"`);
  }
  return declaredValueForType(ctx, symbol, type, name, context, options, next);
}

export function declaredValueForType(
  ctx: GeneratorContext,
  symbol: SymbolReference,
  type: ts.TypeReferenceNode,
  name: string,
  context: DeclarationContext,
  options: ValueOptions,
  next: ValueOptions
): string {
  const declaration = symbol.declaration;
  if (ts.isTypeAliasDeclaration(declaration)) {
    return valueForType(ctx, declaration.type, symbol.context, {
      ...next,
      publicModule: symbol.publicModule || options.publicModule,
      environment: aliasEnvironment(ctx, declaration, type, options.environment)
    });
  }
  if (ts.isEnumDeclaration(declaration)) {
    if (!declaration.members.length) {
      fail(ctx, declaration, symbol.context, `Enum ${name} has no safe member`);
    }
    const expression = symbolExpression(ctx, symbol, options, type);
    return `${expression}.${declaration.members[0].name.getText(symbol.context.sourceFile)}`;
  }
  if (ts.isInterfaceDeclaration(declaration)) {
    const properties = typeProperties(ctx, type, context, options.environment);
    if (!properties) {
      fail(ctx, type, context, `Cannot inspect interface ${name}`);
    }
    return objectValue(ctx, properties, type.getText(context.sourceFile), {
      ...next, publicModule: symbol.publicModule || options.publicModule
    });
  }
  if (ts.isClassDeclaration(declaration)) {
    const advanced = symbol.publicModule && symbol.publicModule.startsWith('@ohos.arkui.advanced.');
    if (symbol.context === ctx.main || advanced) {
      return constructClass(ctx, symbol, undefined, next);
    }
    return externalAdapterValue(ctx, symbol, options.publicModule || symbol.publicModule, type);
  }
  return fail(ctx, type, context, `Unsupported required value type: ${type.getText(context.sourceFile)}`);
}

export function objectValue(
  ctx: GeneratorContext,
  properties: Map<string, PropertyInfo[]>,
  typeText: string,
  options: ValueOptions
): string {
  const fields: string[] = [];
  properties.forEach((property, name) => {
    const required = property.find(item => !item.optional);
    if (required) {
      fields.push(`${name}: ${valueForType(ctx, required.type, required.context, options)}`);
    }
  });
  return `{ ${fields.join(', ')} } as ${typeText}`;
}

export function symbolExpression(
  ctx: GeneratorContext,
  symbol: SymbolReference,
  options: ValueOptions,
  node: ts.Node
): string {
  if (symbol.context === ctx.main) {
    return symbol.declaration.name ? symbol.declaration.name.getText(ctx.main.sourceFile) : symbol.requestedName;
  }
  if (ctx.main.imports.has(symbol.requestedName)) {
    return symbol.requestedName;
  }
  const name = symbol.declaration.name && ts.isIdentifier(symbol.declaration.name) ?
    symbol.declaration.name.text : symbol.requestedName;
  return ensureImport(ctx, name, symbol.publicModule || options.publicModule, node);
}

export function externalAdapterValue(
  ctx: GeneratorContext,
  symbol: SymbolReference,
  publicModule: string | undefined,
  node: ts.Node
): string {
  if (!publicModule) {
    fail(ctx, node, ctx.main, `External class ${symbol.requestedName} has no controlled public import`);
  }
  if (!ts.isClassDeclaration(symbol.declaration) || !symbol.declaration.name) {
    fail(ctx, node, ctx.main, 'External adapter target must be a named class');
  }
  const originalName = symbol.declaration.name.text;
  const className = `Inert${originalName}`;
  if (!ctx.adapters.has(className)) {
    ctx.adapters.set(className, { className, symbol, publicModule });
  }
  return `new ${className}() as Object as ${symbol.requestedName}`;
}
