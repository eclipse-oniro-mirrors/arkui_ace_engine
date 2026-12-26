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

'use strict';

/*
 * This is a transformed host behavior test, not an actual Wearable runtime test.
 * It never writes transformed sources or loads an imported facade dependency.
 */

const assert = require('assert');
const fs = require('fs');
const path = require('path');
const vm = require('vm');

const ACE_ROOT = path.resolve(__dirname, '..', '..', '..', '..');
const OHOS_ROOT = path.resolve(ACE_ROOT, '..', '..', '..');
const FACADE_DIR = process.env.WEARABLE_STATIC_MOCK_DIR
  ? path.resolve(process.env.WEARABLE_STATIC_MOCK_DIR)
  : path.join(ACE_ROOT, 'out', 'host_checks', 'wearable_static_mock', 'generated');
const TYPESCRIPT_PATH = process.env.WEARABLE_TEST_TYPESCRIPT || path.join(
  OHOS_ROOT,
  'prebuilts/build-tools/common/js-framework/node_modules/typescript'
);
const ts = require(TYPESCRIPT_PATH);
const REPETITIONS = 100;
const SENSITIVE_MARKER =
  `WEARABLE_STATIC_HOST_TEST_ONLY_sensitive_${process.pid}_9e7135c74a60`;
const FIXED_LOG = new RegExp(
  '^\\[UnsupportedOnWearable\\] [A-Za-z0-9_$]+(?:\\.(?:get )?[A-Za-z0-9_$]+)* ' +
  'is not supported on Wearable devices$'
);

const state = {
  callbackCalls: 0,
  nativeAttempts: 0,
};

function forbiddenCallback() {
  state.callbackCalls++;
}

function assertNoCallbacks(label) {
  assert.strictEqual(state.callbackCalls, 0, `${label}: callback must remain uninvoked`);
}

function makeNestedOptions() {
  return {
    text: SENSITIVE_MARKER,
    value: SENSITIVE_MARKER,
    label: SENSITIVE_MARKER,
    action: forbiddenCallback,
    onAction: forbiddenCallback,
    onClick: forbiddenCallback,
    onClicked: forbiddenCallback,
    onClose: forbiddenCallback,
    onChange: forbiddenCallback,
    accessibilityText: SENSITIVE_MARKER,
    accessibilityDescription: SENSITIVE_MARKER,
  };
}

function makeOptions() {
  const nested = makeNestedOptions();
  return {
    type: 'tab',
    text: SENSITIVE_MARKER,
    value: SENSITIVE_MARKER,
    src: SENSITIVE_MARKER,
    icon: SENSITIVE_MARKER,
    primaryTitle: SENSITIVE_MARKER,
    secondaryTitle: SENSITIVE_MARKER,
    primaryText: SENSITIVE_MARKER,
    secondaryText: SENSITIVE_MARKER,
    accessibilityText: SENSITIVE_MARKER,
    accessibilityDescription: SENSITIVE_MARKER,
    label: nested,
    content: nested,
    normalAccessibility: nested,
    activatedAccessibility: nested,
    chipOptions: nested,
    buttons: [],
    items: [],
    elements: [],
    action: forbiddenCallback,
    callback: forbiddenCallback,
    container: forbiddenCallback,
    builder: forbiddenCallback,
    onAction: forbiddenCallback,
    onClick: forbiddenCallback,
    onClicked: forbiddenCallback,
    onClose: forbiddenCallback,
    onChange: forbiddenCallback,
    onItemClicked: forbiddenCallback,
    onPaste: forbiddenCallback,
    onCopy: forbiddenCallback,
    onCut: forbiddenCallback,
    onSelectAll: forbiddenCallback,
    onSelect: forbiddenCallback,
    onSave: forbiddenCallback,
  };
}

function removeComments(source) {
  const scanner = ts.createScanner(
    ts.ScriptTarget.Latest,
    false,
    ts.LanguageVariant.Standard,
    source
  );
  const commentKinds = new Set([
    ts.SyntaxKind.SingleLineCommentTrivia,
    ts.SyntaxKind.MultiLineCommentTrivia,
  ]);
  let output = '';
  let copiedThrough = 0;
  for (let token = scanner.scan(); token !== ts.SyntaxKind.EndOfFileToken; token = scanner.scan()) {
    if (!commentKinds.has(token)) {
      continue;
    }
    const start = scanner.getTokenPos();
    const end = scanner.getTextPos();
    output += source.slice(copiedThrough, start);
    output += source.slice(start, end).replace(/[^\r\n]/g, ' ');
    copiedThrough = end;
  }
  return output + source.slice(copiedThrough);
}

// Host-only limitation: ArkTS constructor overloads can each have a body. JavaScript
// forbids duplicate constructors, so retain the final overload for this behavior test.
// This deliberately does not validate ArkTS overload resolution or numeric-length arrays.
function lastConstructor(node) {
  const constructors = node.members.filter(member => ts.isConstructorDeclaration(member));
  return constructors.length > 1 ? constructors[constructors.length - 1] : undefined;
}

function keepLastArkTsConstructor(context) {
  const factory = context.factory;
  function visit(node) {
    const retained = ts.isClassDeclaration(node) ? lastConstructor(node) : undefined;
    if (!retained) {
      return ts.visitEachChild(node, visit, context);
    }
    const members = node.members.filter(
      member => !ts.isConstructorDeclaration(member) || member === retained
    );
    return factory.updateClassDeclaration(
      node,
      node.decorators,
      node.modifiers,
      node.name,
      node.typeParameters,
      node.heritageClauses,
      members
    );
  }
  return sourceFile => ts.visitNode(sourceFile, visit);
}

function transformFacade(source, filePath) {
  const withoutComments = removeComments(source);
  const withoutDecorators = withoutComments.replace(
    /^[ \t]*(?:@[A-Za-z_$][\w$]*(?:\s*\([^()\r\n]*\))?[ \t]*)+/gm,
    ''
  );
  assert(
    !/^[ \t]*@[A-Za-z_$][\w$]*/m.test(withoutDecorators),
    `${filePath}: decorator removal left a decorator behind`
  );
  const classSource = withoutDecorators.replace(
    /\bstruct\s+([A-Za-z_$][\w$]*)/g,
    'class $1'
  );
  assert(!/\bstruct\s+[A-Za-z_$]/.test(classSource), `${filePath}: struct conversion failed`);
  // Host-only: interfaces are erased, so `x instanceof Interface` would throw here.
  const hostSource = classSource.replace(
    /([A-Za-z_$][\w$]*)\s+instanceof\s+([A-Za-z_$][\w$]*)/g,
    '__wearableHostInstanceOf($1, () => $2)'
  );
  const result = ts.transpileModule(hostSource, {
    fileName: filePath.replace(/\.ets$/, '.ts'),
    reportDiagnostics: true,
    transformers: { before: [keepLastArkTsConstructor] },
    compilerOptions: {
      target: ts.ScriptTarget.ES2019,
      module: ts.ModuleKind.CommonJS,
      removeComments: true,
      importHelpers: false,
      esModuleInterop: true,
      sourceMap: false,
      inlineSourceMap: false,
    },
  });
  const errors = (result.diagnostics || []).filter(
    diagnostic => diagnostic.category === ts.DiagnosticCategory.Error
  );
  assert.strictEqual(
    errors.length,
    0,
    `${filePath}: ${errors.map(error => ts.flattenDiagnosticMessageText(error.messageText, '\n')).join('\n')}`
  );
  assert(result.outputText.length > 0, `${filePath}: empty TypeScript output`);
  return { cleaned: classSource, output: result.outputText };
}

function captureConsole(logs, level) {
  return (...args) => {
    logs.push({ level, args });
  };
}

function createInertModule(request) {
  function createValue(label) {
    const children = new Map();
    const target = function InertImport() {};
    let proxy;
    proxy = new Proxy(target, {
      apply() {
        return undefined;
      },
      construct() {
        return Object.create(null);
      },
      get(targetFunction, property) {
        if (property === 'then') {
          return undefined;
        }
        if (property === '__esModule') {
          return true;
        }
        if (property === 'default') {
          return proxy;
        }
        if (property === '__wearableInertModule') {
          return label;
        }
        if (property === Symbol.toStringTag) {
          return 'WearableMockInertImport';
        }
        if (property === 'prototype') {
          return targetFunction.prototype;
        }
        if (!children.has(property)) {
          children.set(property, createValue(label));
        }
        return children.get(property);
      },
      set() {
        return true;
      },
    });
    return proxy;
  }
  return createValue(request);
}

function createVmSandbox(component, logs, nativeAttempts) {
  const nativeGuard = name => () => {
    nativeAttempts.push(name);
    state.nativeAttempts++;
    throw new Error(`${component}: forbidden native/runtime entry ${name}`);
  };
  const sandbox = {
    console: {
      error: captureConsole(logs, 'error'),
      warn: captureConsole(logs, 'warn'),
      info: captureConsole(logs, 'info'),
      log: captureConsole(logs, 'log'),
      debug: captureConsole(logs, 'debug'),
    },
    __wearableHostInstanceOf: (value, getCtor) => {
      let ctor;
      try {
        ctor = getCtor();
      } catch (error) {
        return false;
      }
      return typeof ctor === 'function' && value instanceof ctor;
    },
    requireNapi: nativeGuard('requireNapi'),
    requireNativeModule: nativeGuard('requireNativeModule'),
    getUINativeModule: nativeGuard('getUINativeModule'),
    getNativeModule: nativeGuard('getNativeModule'),
  };
  vm.createContext(sandbox, {
    name: `wearable-static-host-${component}`,
    codeGeneration: { strings: false, wasm: false },
  });
  // Host-only: ArkTS numbers provide int.toInt(); plain JavaScript numbers do not.
  vm.runInContext('Number.prototype.toInt = function () { return this; };', sandbox);
  assert.strictEqual(
    vm.runInContext(
      'typeof process === "undefined" && typeof Buffer === "undefined" && typeof require === "undefined"',
      sandbox
    ),
    true,
    `${component}: host Node globals leaked into VM`
  );
  return sandbox;
}

function executeInFreshVm(output, filePath, component) {
  const logs = [];
  const imports = [];
  const nativeAttempts = [];
  const moduleCache = new Map();
  const sandbox = createVmSandbox(component, logs, nativeAttempts);

  function requireInert(request) {
    assert.strictEqual(typeof request, 'string', `${component}: non-string import`);
    assert(
      request.startsWith('@ohos.'),
      `${component}: only declarative @ohos imports may be requested, got ${request}`
    );
    imports.push(request);
    if (!moduleCache.has(request)) {
      const inertModule = createInertModule(request);
      assert.strictEqual(inertModule.__wearableInertModule, request);
      moduleCache.set(request, inertModule);
    }
    return moduleCache.get(request);
  }

  const module = { exports: {} };
  const wrapper = vm.runInContext(
    `(function (exports, require, module, __filename, __dirname) {\n${output}\n})`,
    sandbox,
    { filename: `${filePath}.host.js` }
  );
  wrapper(module.exports, requireInert, module, filePath, path.dirname(filePath));
  return {
    exports: module.exports,
    imports,
    logs,
    moduleCache,
    nativeAttempts,
    sandbox,
  };
}

function isClass(value) {
  return typeof value === 'function' && /^class\s/.test(Function.prototype.toString.call(value));
}

function isArraySubclass(value) {
  let prototype = value.prototype;
  while (prototype) {
    const descriptor = Object.getOwnPropertyDescriptor(prototype, 'constructor');
    if (descriptor && descriptor.value && descriptor.value.name === 'Array') {
      return true;
    }
    prototype = Object.getPrototypeOf(prototype);
  }
  return false;
}

async function resolveIfPromise(result, label) {
  if (result !== null && (typeof result === 'object' || typeof result === 'function') &&
      typeof result.then === 'function') {
    await result;
  }
  assertNoCallbacks(label);
}

async function expectResolvedPromise(result, label) {
  assert(
    result !== null && (typeof result === 'object' || typeof result === 'function') &&
      typeof result.then === 'function',
    `${label}: expected a Promise`
  );
  assert.strictEqual(await result, undefined, `${label}: Promise must resolve to undefined`);
  assertNoCallbacks(label);
}

function verifyLogs(runtime, cleaned, component) {
  const fixedMessages = new Set();
  const literalLog = /console\.(?:error|warn|info|log|debug)\(\s*(['"])(\[UnsupportedOnWearable\][^'"]+)\1\s*\)/g;
  for (let match = literalLog.exec(cleaned); match; match = literalLog.exec(cleaned)) {
    fixedMessages.add(match[2]);
  }
  assert(fixedMessages.size > 0, `${component}: no fixed [UnsupportedOnWearable] source logs found`);
  assert(runtime.logs.length > 0, `${component}: no behavior log was emitted`);
  for (const entry of runtime.logs) {
    assert.strictEqual(entry.level, 'warn', `${component}: log must use console.warn`);
    assert.strictEqual(entry.args.length, 1, `${component}: log must have one fixed argument`);
    const message = entry.args[0];
    assert.strictEqual(typeof message, 'string', `${component}: log argument must be a string`);
    assert(FIXED_LOG.test(message), `${component}: malformed log identifier ${message}`);
    assert(fixedMessages.has(message), `${component}: log is not a fixed source literal: ${message}`);
    assert(!message.includes(SENSITIVE_MARKER), `${component}: sensitive marker leaked into a log`);
  }
  return fixedMessages;
}

function exportedNames(cleaned) {
  const names = new Set();
  for (const match of cleaned.matchAll(
    /^export\s+(?:declare\s+)?(?:abstract\s+)?(?:class|struct|function|enum|interface|type)\s+([A-Za-z_$][\w$]*)/gm
  )) {
    names.add(match[1]);
  }
  for (const match of cleaned.matchAll(/^export\s*\{([^}]*)\}/gm)) {
    match[1].split(',').forEach(item => {
      const local = item.trim().split(/\s+as\s+/)[0];
      if (local) {
        names.add(local);
      }
    });
  }
  return names;
}

// Every mocked function, method and getter must start with exactly one fixed console.warn.
// Exposed entries name the declared object and call site; entries the application cannot
// call (struct build(), non-exported declarations, private or protected members and the
// inert adapter classes) name the component only. Constructors stay silent: they only
// build inert local data.
function warnCalls(sourceFile, body) {
  const calls = [];
  function visit(node) {
    if (ts.isCallExpression(node) && ts.isPropertyAccessExpression(node.expression) &&
        node.expression.expression.getText(sourceFile) === 'console') {
      calls.push(node);
    }
    node.forEachChild(visit);
  }
  visit(body);
  return calls;
}

function checkEntryLog(sourceFile, node, label, expected, identifiers) {
  if (!node.body || !ts.isBlock(node.body)) {
    return;
  }
  const calls = warnCalls(sourceFile, node.body);
  assert.strictEqual(calls.length, 1, `${label}: expected exactly one console.warn`);
  const call = calls[0];
  assert.strictEqual(call.expression.name.text, 'warn', `${label}: log must use console.warn`);
  assert.strictEqual(call.arguments.length, 1, `${label}: log must have one fixed argument`);
  const argument = call.arguments[0];
  assert(ts.isStringLiteral(argument), `${label}: log argument must be a string literal`);
  assert(FIXED_LOG.test(argument.text), `${label}: malformed log identifier ${argument.text}`);
  assert.strictEqual(
    argument.text,
    `[UnsupportedOnWearable] ${expected} is not supported on Wearable devices`,
    `${label}: unexpected log target`
  );
  identifiers.add(argument.text);
}

function isHiddenMember(owner, member, exported) {
  if (owner.startsWith('Inert') || !exported.has(owner)) {
    return true;
  }
  return (member.modifiers || []).some(modifier => {
    return modifier.kind === ts.SyntaxKind.PrivateKeyword ||
      modifier.kind === ts.SyntaxKind.ProtectedKeyword;
  });
}

function checkClassMemberLogs(sourceFile, owner, members, component, structs, exported, identifiers) {
  members.forEach(member => {
    const getter = ts.isGetAccessorDeclaration(member);
    if (!ts.isMethodDeclaration(member) && !getter) {
      return;
    }
    const name = member.name.getText(sourceFile);
    const callSite = `${owner}.${getter ? 'get ' : ''}${name}`;
    const frameworkEntry = structs.has(owner) && name === 'build';
    const exposed = !frameworkEntry && !isHiddenMember(owner, member, exported);
    const hiddenTarget = owner.startsWith('Inert') ? component : owner;
    checkEntryLog(sourceFile, member, callSite, exposed ? callSite : hiddenTarget, identifiers);
  });
}

function verifySourceLogCoverage(cleaned, filePath, component, structs) {
  const sourceFile = ts.createSourceFile(
    `${filePath}.coverage.ts`,
    cleaned,
    ts.ScriptTarget.Latest,
    true
  );
  const identifiers = new Set();
  const exported = exportedNames(cleaned);
  sourceFile.statements.forEach(statement => {
    if (ts.isFunctionDeclaration(statement) && statement.name) {
      const name = statement.name.text;
      checkEntryLog(sourceFile, statement, `${component}.${name}`,
        exported.has(name) ? name : component, identifiers);
    } else if (ts.isClassDeclaration(statement) && statement.name) {
      checkClassMemberLogs(sourceFile, statement.name.text, statement.members, component, structs,
        exported, identifiers);
    }
  });
  assert(identifiers.size > 0, `${component}: no mocked entries found`);
  return identifiers;
}

function sourceMetadata(cleaned) {
  return {
    factories: Array.from(cleaned.matchAll(
      /^export\s+function\s+([A-Za-z_$][\w$]*)\s*\(/gm
    ), match => match[1]),
    structs: Array.from(cleaned.matchAll(
      /^(?:export\s+)?class\s+([A-Za-z_$][\w$]*)/gm
    ), match => match[1]).filter(name => {
      const original = new RegExp(`^(?:export\\s+)?class\\s+${name}\\b`, 'm');
      return original.test(cleaned);
    }),
  };
}

function convertedStructNames(beforeConversion) {
  // The @Component decorator may share the line with struct, as in @Component struct Name {.
  return Array.from(beforeConversion.matchAll(
    /^(?:@[A-Za-z_$][\w$]*(?:\([^)]*\))?\s+)*(?:export\s+)?struct\s+([A-Za-z_$][\w$]*)/gm
  ), match => match[1]);
}

async function exerciseExports(runtime, metadata, component, options, coverage) {
  const instances = new Map();
  for (const [exportName, value] of Object.entries(runtime.exports)) {
    coverage.exports++;
    if (typeof value !== 'function') {
      continue;
    }
    const key = `${component}.${exportName}`;
    if (!isClass(value)) {
      await resolveIfPromise(value(options), `${key} factory`);
      coverage.factories.add(key);
      continue;
    }
    const args = isArraySubclass(value) ? [[]] : [options];
    let instance;
    try {
      instance = Reflect.construct(value, args);
    } catch (error) {
      throw new Error(`${key}: safe host construction failed: ${error.message}`);
    }
    assert(instance, `${key}: constructor returned no instance`);
    instances.set(exportName, instance);
    coverage.constructed.add(key);
    if (typeof value.prototype.build === 'function') {
      await resolveIfPromise(instance.build(), `${key}.build`);
      coverage.builds.add(key);
    }
    assertNoCallbacks(`${key} construction/build`);
  }
  for (const factory of metadata.factories) {
    assert(coverage.factories.has(`${component}.${factory}`), `${component}.${factory}: factory not exercised`);
  }
  for (const structName of metadata.structs) {
    assert(
      coverage.builds.has(`${component}.${structName}`),
      `${component}.${structName}: converted struct build not exercised`
    );
  }
  return instances;
}

async function exerciseSegmentButton(runtime, instances) {
  const optionsType = runtime.exports.SegmentButtonOptions;
  assert(optionsType, 'SegmentButton: SegmentButtonOptions missing');
  const items = instances.get('SegmentButtonItemOptionsArray');
  assert(items, 'SegmentButton: item array missing');
  const options = makeOptions();
  options.type = 'tab';
  options.buttons = [{ text: SENSITIVE_MARKER }];
  for (let index = 0; index < REPETITIONS; index++) {
    assert(optionsType.tab(options) instanceof optionsType, 'SegmentButton: tab() must build options');
    assert(optionsType.capsule(options) instanceof optionsType, 'SegmentButton: capsule() must build options');
    items.push(options);
    assertNoCallbacks(`SegmentButton repetition ${index}`);
  }
}

async function exerciseToolBar(instances, coverage) {
  const view = instances.get('ToolBar');
  assert(view && view.controller, 'ToolBar: default inert TabsController missing');
  const controller = view.controller;
  const expectedMethods = [
    'changeIndex',
    'preloadItems',
    'setTabBarTranslate',
    'setTabBarOpacity',
    'getBarDisplayMode',
  ];
  for (const method of expectedMethods) {
    assert.strictEqual(typeof controller[method], 'function', `ToolBar.controller.${method} missing`);
    coverage.controllerMethods.add(`ToolBar.controller.${method}`);
  }
  for (let index = 0; index < REPETITIONS; index++) {
    assert.strictEqual(view.controller, controller, 'ToolBar: controller identity changed');
    await resolveIfPromise(view.build(), `ToolBar.build repetition ${index}`);
    controller.changeIndex(index);
    await expectResolvedPromise(
      controller.preloadItems([index]),
      `ToolBar.controller.preloadItems repetition ${index}`
    );
    controller.setTabBarTranslate({
      dx: SENSITIVE_MARKER,
      dy: index,
      onChange: forbiddenCallback,
    });
    controller.setTabBarOpacity(0.5);
    controller.getBarDisplayMode();
    assertNoCallbacks(`ToolBar repetition ${index}`);
    coverage.repetitions++;
  }
}

async function exerciseTreeController(controller, component, coverage) {
  const methodNames = ['removeNode', 'modifyNode', 'addNode', 'refreshNode', 'buildDone'];
  for (const method of methodNames) {
    assert.strictEqual(typeof controller[method], 'function', `${component}: ${method} missing`);
    coverage.controllerMethods.add(`${component}.${method}`);
  }
  for (let index = 0; index < REPETITIONS; index++) {
    controller.removeNode();
    controller.modifyNode();
    assert.strictEqual(controller.addNode({
      currentNodeId: index,
      primaryTitle: SENSITIVE_MARKER,
      secondaryTitle: SENSITIVE_MARKER,
      container: forbiddenCallback,
    }), controller, `${component}: addNode must return its controller`);
    controller.refreshNode(index, SENSITIVE_MARKER, SENSITIVE_MARKER);
    controller.buildDone();
    assertNoCallbacks(`${component} controller repetition ${index}`);
  }
}

async function exerciseTreeView(runtime, instances, coverage) {
  const view = instances.get('TreeView');
  assert(view && view.treeController, 'TreeView: default TreeController missing');
  const controller = view.treeController;
  const managerType = runtime.exports.TreeListenerManager;
  const manager = managerType.getInstance();
  const listener = manager.getTreeListener();
  assert(listener instanceof runtime.exports.TreeListener, 'TreeView: inert TreeListener missing');
  const eventTypes = Object.values(runtime.exports.TreeListenType);
  assert(eventTypes.length >= 5, 'TreeView: TreeListenType values missing');
  for (const eventType of eventTypes) {
    listener.on(eventType, forbiddenCallback);
    listener.once(eventType, forbiddenCallback);
    listener.off(eventType, forbiddenCallback);
    coverage.listenerMethods.add('TreeView.TreeListener.on');
    coverage.listenerMethods.add('TreeView.TreeListener.once');
    coverage.listenerMethods.add('TreeView.TreeListener.off');
  }
  for (let index = 0; index < REPETITIONS; index++) {
    assert.strictEqual(managerType.getInstance(), manager, 'TreeView: listener manager is not stable');
    assert.strictEqual(manager.getTreeListener(), listener, 'TreeView: listener object is not stable');
    assert.strictEqual(view.treeController, controller, 'TreeView: controller identity changed');
  }
  await exerciseTreeController(controller, 'TreeView.TreeController', coverage);
}

async function exerciseTreeViewV2(runtime, instances, coverage) {
  const view = instances.get('TreeViewV2');
  assert(view && view.treeControllerV2, 'TreeViewV2: default TreeControllerV2 missing');
  const controller = view.treeControllerV2;
  const managerType = runtime.exports.TreeListenerManagerV2;
  const manager = managerType.getInstance();
  const listener = manager.getTreeListener();
  assert(listener instanceof runtime.exports.TreeListenerV2, 'TreeViewV2: inert TreeListenerV2 missing');
  const listenerMethods = Object.getOwnPropertyNames(runtime.exports.TreeListenerV2.prototype)
    .filter(name => name !== 'constructor' && typeof listener[name] === 'function')
    .sort();
  assert.strictEqual(listenerMethods.length, 15, 'TreeViewV2: expected 15 listener methods');
  for (const method of listenerMethods) {
    listener[method](forbiddenCallback);
    coverage.listenerMethods.add(`TreeViewV2.TreeListenerV2.${method}`);
  }
  for (let index = 0; index < REPETITIONS; index++) {
    assert.strictEqual(managerType.getInstance(), manager, 'TreeViewV2: listener manager is not stable');
    assert.strictEqual(manager.getTreeListener(), listener, 'TreeViewV2: listener object is not stable');
    assert.strictEqual(view.treeControllerV2, controller, 'TreeViewV2: controller identity changed');
  }
  await exerciseTreeController(controller, 'TreeViewV2.TreeControllerV2', coverage);
}

async function testFacade(fileName, coverage) {
  const component = fileName.slice('@ohos.arkui.advanced.'.length, -'.ets'.length);
  const filePath = path.join(FACADE_DIR, fileName);
  const original = fs.readFileSync(filePath, 'utf8');
  const structs = convertedStructNames(removeComments(original));
  const transformed = transformFacade(original, filePath);
  const metadata = sourceMetadata(transformed.cleaned);
  metadata.structs = structs;
  verifySourceLogCoverage(transformed.cleaned, filePath, component, new Set(structs))
    .forEach(identifier => coverage.sourceLogIdentifiers.add(identifier));
  const runtime = executeInFreshVm(transformed.output, filePath, component);
  const options = makeOptions();
  const instances = await exerciseExports(runtime, metadata, component, options, coverage);

  if (component === 'ToolBar') {
    await exerciseToolBar(instances, coverage);
  } else if (component === 'SegmentButton') {
    await exerciseSegmentButton(runtime, instances);
  } else if (component === 'TreeView') {
    await exerciseTreeView(runtime, instances, coverage);
  } else if (component === 'TreeViewV2') {
    await exerciseTreeViewV2(runtime, instances, coverage);
  }

  verifyLogs(runtime, transformed.cleaned, component);
  assert.strictEqual(runtime.nativeAttempts.length, 0, `${component}: native entry was attempted`);
  assertNoCallbacks(`${component} final`);
  coverage.facades.add(component);
  coverage.importRequests += runtime.imports.length;
  for (const request of runtime.moduleCache.keys()) {
    coverage.importModules.add(request);
  }
  for (const entry of runtime.logs) {
    coverage.logIdentifiers.add(entry.args[0]);
  }
  coverage.logCalls += runtime.logs.length;
  process.stdout.write(
    `ok ${coverage.facades.size} - ${component} ` +
    `(exports=${Object.keys(runtime.exports).length}, logs=${runtime.logs.length}, ` +
    `imports=${runtime.moduleCache.size})\n`
  );
}

function createCoverage() {
  return {
    facades: new Set(),
    exports: 0,
    factories: new Set(),
    builds: new Set(),
    constructed: new Set(),
    listenerMethods: new Set(),
    controllerMethods: new Set(),
    repetitions: 0,
    importRequests: 0,
    importModules: new Set(),
    logIdentifiers: new Set(),
    sourceLogIdentifiers: new Set(),
    logCalls: 0,
  };
}

function facadeFiles() {
  assert(ts.version, 'The explicit prebuilt TypeScript module did not load');
  assert(fs.existsSync(FACADE_DIR),
    `Generated Static mock directory is missing: ${FACADE_DIR}; ` +
    'run the Static generator first or set WEARABLE_STATIC_MOCK_DIR');
  const files = fs.readdirSync(FACADE_DIR)
    .filter(name => /^@ohos\.arkui\.advanced\.[^.]+\.ets$/.test(name))
    .sort();
  assert.strictEqual(files.length, 32, `Expected exactly 32 Static facades, found ${files.length}`);
  return files;
}

function assertCoverage(coverage) {
  assert.strictEqual(coverage.facades.size, 32);
  assert(coverage.sourceLogIdentifiers.size > 0, 'Mocked entries must declare fixed warnings');
  for (const identifier of coverage.logIdentifiers) {
    assert(coverage.sourceLogIdentifiers.has(identifier),
      `Runtime log does not belong to a mocked entry: ${identifier}`);
  }
  assert.strictEqual(coverage.factories.size, 4, 'Expected Chip, Popup, PopupV2 and SelectionMenu factories');
  assert.strictEqual(coverage.builds.size, 32, 'Every converted component struct build must run');
  assert.strictEqual(coverage.listenerMethods.size, 18, 'Expected 3 V1 and 15 V2 listener methods');
  assert.strictEqual(coverage.controllerMethods.size, 15, 'Expected TabsController and both TreeControllers');
  assert.strictEqual(coverage.repetitions, REPETITIONS);
  assert.strictEqual(state.callbackCalls, 0, 'No supplied callback may ever run');
  assert.strictEqual(state.nativeAttempts, 0, 'No native/runtime entry may be attempted');
}

function reportCoverage(coverage) {
  process.stdout.write('# PASS - transformed Static facade host behavior\n');
  process.stdout.write(`# facades=${coverage.facades.size}/32 exports=${coverage.exports} ` +
    `classesConstructed=${coverage.constructed.size}\n`);
  process.stdout.write(`# factories=${coverage.factories.size}/4 builds=${coverage.builds.size}/32 ` +
    `listenerMethods=${coverage.listenerMethods.size}/18 controllerMethods=${coverage.controllerMethods.size}/15\n`);
  process.stdout.write(`# repeatedBuildAndTabsController=${coverage.repetitions} ` +
    'treeControllerRepetitions=100 each; stableSingletons=TreeListenerManager/V2\n');
  process.stdout.write(`# inertImportRequests=${coverage.importRequests} ` +
    `uniqueInertImports=${coverage.importModules.size} nativeAttempts=${state.nativeAttempts}\n`);
  process.stdout.write(`# callbackInvocations=${state.callbackCalls} logCalls=${coverage.logCalls} ` +
    `mockedEntryWarnings=${coverage.sourceLogIdentifiers.size} ` +
    `exercisedLogIdentifiers=${coverage.logIdentifiers.size} sensitiveMarkerLeaks=0\n`);
  process.stdout.write('# LIMITATION: in-memory TypeScript/CommonJS transformation in isolated Node VM contexts; ');
  process.stdout.write('not actual ArkTS compilation, rendering, devices, or Wearable runtime behavior.\n');
  process.stdout.write('# LIMITATION: duplicate ArkTS constructor bodies collapse to the final overload ' +
    'for JS parsing; ');
  process.stdout.write('overload resolution and numeric-length array construction are not validated.\n');
}

async function main() {
  const coverage = createCoverage();
  for (const fileName of facadeFiles()) {
    await testFacade(fileName, coverage);
  }
  assertCoverage(coverage);
  reportCoverage(coverage);
}

main().catch(error => {
  process.stderr.write(`not ok - ${error && error.stack ? error.stack : error}\n`);
  process.exitCode = 1;
});
