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
import { ImportBucket, GeneratorContext } from './types';
import { publicModuleForSpecifier, validatePublicSpecifier } from './astUtils';
import { fail, resolveModule, findExportedSymbol } from './context';

class ImportBuckets {
  private readonly modules = new Map<string, ImportBucket>();

  private for(moduleSpecifier: string): ImportBucket {
    let bucket = this.modules.get(moduleSpecifier);
    if (!bucket) {
      bucket = { named: new Map<string, string>(), sideEffect: false };
      this.modules.set(moduleSpecifier, bucket);
    }
    return bucket;
  }

  private addNamed(bucket: ImportBucket, localName: string, importedName: string): void {
    const previous = bucket.named.get(localName);
    if (previous && previous !== importedName) {
      throw new Error(`Conflicting imports for ${localName}: ${previous} and ${importedName}`);
    }
    bucket.named.set(localName, importedName);
  }

  private addDefault(bucket: ImportBucket, moduleSpecifier: string, name: string): void {
    if (bucket.defaultName && bucket.defaultName !== name) {
      throw new Error(`Conflicting default imports from ${moduleSpecifier}`);
    }
    bucket.defaultName = name;
  }

  private addNamespace(bucket: ImportBucket, moduleSpecifier: string, name: string): void {
    if (bucket.namespaceName && bucket.namespaceName !== name) {
      throw new Error(`Conflicting namespace imports from ${moduleSpecifier}`);
    }
    bucket.namespaceName = name;
  }

  addStatement(statement: ts.ImportDeclaration): void {
    const moduleSpecifier = publicModuleForSpecifier((statement.moduleSpecifier as ts.StringLiteral).text);
    validatePublicSpecifier(moduleSpecifier);
    const bucket = this.for(moduleSpecifier);
    const clause = statement.importClause;
    if (!clause) {
      bucket.sideEffect = true;
      return;
    }
    if (clause.name) {
      this.addDefault(bucket, moduleSpecifier, clause.name.text);
    }
    if (clause.namedBindings && ts.isNamespaceImport(clause.namedBindings)) {
      this.addNamespace(bucket, moduleSpecifier, clause.namedBindings.name.text);
    }
    if (clause.namedBindings && ts.isNamedImports(clause.namedBindings)) {
      clause.namedBindings.elements.forEach(element => {
        this.addNamed(bucket, element.name.text, (element.propertyName || element.name).text);
      });
    }
  }

  addAdditional(moduleSpecifier: string, names: string[]): void {
    const bucket = this.for(moduleSpecifier);
    names.forEach(name => this.addNamed(bucket, name, name));
  }

  private static namedSpecifiers(bucket: ImportBucket): string[] {
    return Array.from(bucket.named.entries()).map(([localName, importedName]) => {
      return localName === importedName ? localName : `${importedName} as ${localName}`;
    });
  }

  private static renderBucket(moduleSpecifier: string, bucket: ImportBucket): string[] {
    const lines: string[] = [];
    if (bucket.sideEffect) {
      lines.push(`import '${moduleSpecifier}';`);
    }
    const named = ImportBuckets.namedSpecifiers(bucket);
    if (bucket.defaultName && named.length) {
      lines.push(`import ${bucket.defaultName}, { ${named.join(', ')} } from '${moduleSpecifier}';`);
    } else if (bucket.defaultName && bucket.namespaceName) {
      lines.push(`import ${bucket.defaultName}, * as ${bucket.namespaceName} from '${moduleSpecifier}';`);
    } else if (bucket.defaultName) {
      lines.push(`import ${bucket.defaultName} from '${moduleSpecifier}';`);
    }
    if (bucket.namespaceName && (!bucket.defaultName || named.length)) {
      lines.push(`import * as ${bucket.namespaceName} from '${moduleSpecifier}';`);
    }
    if (named.length && !bucket.defaultName) {
      lines.push(`import { ${named.join(', ')} } from '${moduleSpecifier}';`);
    }
    return lines;
  }

  render(): string {
    const lines: string[] = [];
    this.modules.forEach((bucket, moduleSpecifier) => {
      lines.push(...ImportBuckets.renderBucket(moduleSpecifier, bucket));
    });
    return lines.join('\n');
  }
}

export function emitImports(ctx: GeneratorContext): string {
  const buckets = new ImportBuckets();
  ctx.main.sourceFile.statements.filter(ts.isImportDeclaration).forEach(statement => {
    buckets.addStatement(statement);
  });
  Array.from(ctx.additionalImports.keys()).sort().forEach(moduleSpecifier => {
    buckets.addAdditional(moduleSpecifier, Array.from(ctx.additionalImports.get(moduleSpecifier) || []).sort());
  });
  return buckets.render();
}

export function ensureImport(
  ctx: GeneratorContext,
  name: string,
  moduleSpecifier: string | undefined,
  node: ts.Node
): string {
  if (ctx.main.declarations.has(name)) {
    return name;
  }
  const existing = ctx.main.imports.get(name);
  if (existing) {
    return name;
  }
  if (!moduleSpecifier) {
    fail(ctx, node, ctx.main, `Type "${name}" needs an import, but no public source module is known`);
  }
  validatePublicSpecifier(moduleSpecifier);
  const target = resolveModule(ctx, ctx.main, moduleSpecifier);
  if (!findExportedSymbol(ctx, target, name)) {
    fail(ctx, node, ctx.main, `Public module ${moduleSpecifier} does not export required type "${name}"`);
  }
  if (ctx.importedNames.has(name)) {
    return name;
  }
  const names = ctx.additionalImports.get(moduleSpecifier) || new Set<string>();
  names.add(name);
  ctx.additionalImports.set(moduleSpecifier, names);
  ctx.importedNames.add(name);
  return name;
}
