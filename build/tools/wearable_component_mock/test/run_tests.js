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

const assert = require('assert');
const fs = require('fs');
const os = require('os');
const path = require('path');
const vm = require('vm');
const generator = require('../dist/main.js');
const commonUtils = require('../dist/common/commonUtils.js');
const { createManifestPlan } = require('../manifest_plan.js');
const { execFileSync } = require('child_process');

function publicRuntimeExports(buffer) {
  return Object.values(buffer.contents.members).filter(record => {
    return record.isNeedMock && record.isExport &&
      !['property', 'import', 'typeAlias'].includes(record.type);
  });
}

function expectedExportNames(buffer) {
  return publicRuntimeExports(buffer).flatMap(record => {
    return record.exportNames.length ? record.exportNames : [record.key];
  });
}

const tempRoot = fs.mkdtempSync(path.join(os.tmpdir(), 'wearable-ast-test-'));
const sourceRoot = process.env.OHOS_ROOT || commonUtils.findSourceRoot();
const manifestPath = process.env.WEARABLE_COMPONENT_MANIFEST ||
  path.join(sourceRoot, 'foundation/arkui/ace_engine/build/tools/wearable_component_mock/components.json');
const manifest = JSON.parse(fs.readFileSync(manifestPath, 'utf8'));
const dynamic = entry => !entry.frontend || entry.frontend.includes('dynamic');
const selected = manifest.filter(dynamic);
const hasFolderStack = generator.loadComponentManifest(manifestPath, sourceRoot)
  .some(spec => spec.kind === 'global' && spec.component === 'FolderStack');
const MODULE_NAMES = selected.filter(entry => entry.output).map(entry =>
  path.basename(entry.path, '.d.ets').replace(/^@ohos\.arkui\.advanced\./, ''));
const MODULE_REQUESTS = MODULE_NAMES.map(name => `arkui.advanced.${name}`);
const nativeRequest = MODULE_REQUESTS[1] || 'other.native';
const fallbackRequest = MODULE_REQUESTS[0];
const outputPath = path.join(tempRoot, 'arkWearableComponentMock.js');
const depfilePath = path.join(tempRoot, 'dependencies.d');
const lazyOutputPath = path.join(tempRoot, 'lazy-bootstrap.js');
const lazyDepfilePath = path.join(tempRoot, 'lazy-dependencies.d');
let passed = 0;
let skipped = 0;

function check(name, action, requiredModules = []) {
  const missing = requiredModules.filter(module => !MODULE_NAMES.includes(module));
  if (missing.length) {
    skipped++;
    console.log(`# skip - ${name} (outside manifest: ${missing.join(', ')})`);
    return;
  }
  action();
  passed++;
  console.log(`ok ${passed} - ${name}`);
}

function createSandbox() {
  const warnings = [];
  const nativeCalls = [];
  const sandbox = {
    aceConsole: {
      warn(tag, message) { warnings.push(message); },
      info() {}
    },
    ViewPU: class ViewPU {
      static create(view) { return view.nativeViewPartialUpdate; }
    },
    ViewV2: class ViewV2 {
      static create(view) { return view.nativeViewPartialUpdate; }
    },
    getUINativeModule() {
      return {
        wearableMock: {
          create() { nativeCalls.push(['create']); },
          discard() { nativeCalls.push(['discard']); }
        }
      };
    },
    getUIContext() {
      return { showActionSheet() { return 17; } };
    }
  };
  return { sandbox, warnings, nativeCalls };
}

function installNativeStub(sandbox, nativeMode) {
  if (nativeMode) {
    const nativeError = new Error('native failure');
    sandbox.nativeError = nativeError;
    sandbox.nativeModule = { native: true };
    sandbox.nativeModuleCalls = [];
    sandbox.FolderStack = function ExistingFolderStack() {};
    sandbox.requireNapi = name => {
      sandbox.nativeModuleCalls.push(name);
      if (name === nativeRequest) return sandbox.nativeModule;
      if (name === fallbackRequest) return null;
      throw nativeError;
    };
  } else {
    sandbox.requireNapi = name => { throw new Error(`missing native module: ${name}`); };
  }
}

// Eager reference runtime: one file holds every mock and each module payload is
// evaluated in the shared sandbox on first use.
function installEagerLazyLoader(sandbox) {
  const installedModules = new Map();
  const originalRequireNapi = sandbox.requireNapi;
  sandbox.requireNapi = requestName => {
    if (installedModules.has(requestName)) return installedModules.get(requestName);
    const index = manifest.findIndex(entry =>
      dynamic(entry) && entry.output && path.basename(entry.path, '.d.ets') === `@ohos.${requestName}`);
    if (index < 0) return originalRequireNapi(requestName);
    const declaration = fs.readFileSync(path.join(tempRoot, `wearable_mock/js/${index}.js`), 'utf8');
    const module = loadLazyMockModule(requestName, declaration, sandbox, []);
    installedModules.set(requestName, module);
    return module;
  };
}

function createRuntime(content, nativeMode = false) {
  const runtime = createSandbox();
  const { sandbox } = runtime;
  installNativeStub(sandbox, nativeMode);
  sandbox.globalThis = sandbox;
  vm.createContext(sandbox);
  const executableContent = content.replace(/export function (mock\w+)\(\) \{/g, 'globalThis.$1 = function() {')
    .replace(/export default\s+([^;]+);/g, '');
  vm.runInContext(executableContent, sandbox);
  if (!nativeMode && content) {
    installEagerLazyLoader(sandbox);
  }
  delete sandbox.__wearableMockDefault;
  return runtime;
}

function preserveUIContextMethods(sandbox, existingUIContextMethods) {
  if (!existingUIContextMethods) {
    return;
  }
  const originalGetUIContext = sandbox.getUIContext;
  sandbox.getUIContext = (...args) => {
    return { ...originalGetUIContext(...args), ...existingUIContextMethods };
  };
}

function loadLazyMockModule(requestName, declaration, sandbox, lazyLoads) {
  lazyLoads.push(requestName);
  assert(declaration.includes('export default '), `${requestName} native-compatible default export`);
  assert.strictEqual((declaration.match(/export function mock/g) || []).length, 1,
    `${requestName} exactly one mock function`);
  const source = declaration.replace(/export function (mock\w+)\(\) \{/g, 'globalThis.$1 = function() {')
    .replace(/export default\s+([^;]+);/g, 'globalThis.__wearableMockExport = $1;');
  vm.runInContext(`(() => {\n${source}\n})();`, sandbox);
  const module = sandbox.__wearableMockExport;
  delete sandbox.__wearableMockExport;
  assert(module && module.isAutoMock, `${requestName} mock export`);
  return module;
}

function installLazyMockLoader(sandbox, originalRequireNapi, artifacts, lazyLoads) {
  const modules = Object.fromEntries(artifacts.payloads.map(payload => {
    return [payload.requestName, payload.content];
  }));
  const installedModules = {};
  sandbox.requireNapi = function(...args) {
    let nativeResult;
    let nativeError;
    if (typeof originalRequireNapi === 'function') {
      try {
        nativeResult = originalRequireNapi(...args);
      } catch (error) {
        nativeError = error;
      }
    }
    if (nativeResult !== undefined && nativeResult !== null) {
      return nativeResult;
    }
    if (Object.prototype.hasOwnProperty.call(installedModules, args[0])) {
      return installedModules[args[0]];
    }
    if (Object.prototype.hasOwnProperty.call(modules, args[0])) {
      const fileName = `ohos_${args[0].replace(/\./g, '_')}.js`;
      const declaration = fs.readFileSync(path.join(tempRoot, 'napi', fileName), 'utf8');
      assert.strictEqual(declaration, modules[args[0]], `${args[0]} NAPI file must match its payload`);
      const module = loadLazyMockModule(args[0], declaration, sandbox, lazyLoads);
      installedModules[args[0]] = module;
      return module;
    }
    if (nativeError) {
      throw nativeError;
    }
    return nativeResult;
  };
  return sandbox.requireNapi;
}

function verifyWikiIndexExecution(artifacts) {
  const sandbox = {
    nativeModule: { native: true },
    nativeError: new Error('missing native module'),
    globalThis: {}
  };
  sandbox.requireNapi = name => {
    if (name === nativeRequest) return sandbox.nativeModule;
    throw sandbox.nativeError;
  };
  sandbox.globalThis = sandbox;
  vm.createContext(sandbox);
  const indexContent = fs.readFileSync(path.join(tempRoot, 'napi/index.js'), 'utf8');
  const imports = [...indexContent.matchAll(/import \{ (mock\w+) \} from '\.\/(ohos_[\w]+)';/g)];
  assert.strictEqual(imports.length, MODULE_NAMES.length);
  const moduleSources = Object.fromEntries(artifacts.payloads.map(payload => [payload.requestName, payload.content]));
  const factoryCalls = [];
  for (const [, factory, file] of imports) {
    const requestName = file.replace(/^ohos_/, '').replace(/_/g, '.');
    const source = moduleSources[requestName];
    assert(source, requestName);
    vm.runInContext(source.replace(`export function ${factory}() {`, `globalThis.${factory} = function() {`)
      .replace(/export default\s+[^;]+;/g, ''), sandbox);
    const originalFactory = sandbox[factory];
    sandbox[factory] = function() {
      factoryCalls.push(requestName);
      return originalFactory();
    };
  }
  vm.runInContext(indexContent.replace(/^import .*$/gm, '')
    .replace('export function mockRequireNapiFun()', 'globalThis.mockRequireNapiFun = function()'), sandbox);
  assert.strictEqual(sandbox.requireNapi(nativeRequest), sandbox.nativeModule);
  assert.deepStrictEqual(factoryCalls, []);
  if (fallbackRequest) {
    const first = sandbox.requireNapi(fallbackRequest);
    assert(first.isAutoMock);
    assert.strictEqual(sandbox.requireNapi(fallbackRequest), first);
  }
  assert.throws(() => sandbox.requireNapi('other.module'), error => error === sandbox.nativeError);
  assert.deepStrictEqual(factoryCalls, MODULE_REQUESTS.slice(0, 1));
}

function createLazyRuntime(artifacts, nativeMode = false, existingUIContextMethods = undefined) {
  const base = createRuntime('', nativeMode);
  const { sandbox } = base;
  const infos = [];
  sandbox.aceConsole.info = (tag, message) => { infos.push(message); };
  preserveUIContextMethods(sandbox, existingUIContextMethods);
  const originalRequireNapi = sandbox.requireNapi;
  const lazyLoads = [];
  const installedRequireNapi = installLazyMockLoader(sandbox, originalRequireNapi, artifacts, lazyLoads);
  sandbox.requireNapi = installedRequireNapi;
  const bootstrapPath = process.env.WEARABLE_MOCK_BOOTSTRAP;
  const useProductionBootstrap = bootstrapPath && artifacts.payloads.length === MODULE_NAMES.length &&
    artifacts.payloads.every((payload, index) => payload.requestName === `arkui.advanced.${MODULE_NAMES[index]}`);
  vm.runInContext(useProductionBootstrap ? fs.readFileSync(bootstrapPath, 'utf8') : artifacts.bootstrap, sandbox);
  return { ...base, sandbox, lazyLoads, originalRequireNapi, installedRequireNapi, infos };
}

function exerciseMethods(target, names, state) {
  for (const name of names) {
    if (['constructor', '__wearableMockItem'].includes(name)) continue;
    const descriptor = Object.getOwnPropertyDescriptor(target, name);
    if (descriptor && descriptor.get) {
      target[name];
      state.invocations++;
    } else if (descriptor && typeof descriptor.value === 'function') {
      target[name]();
      state.invocations++;
    }
  }
}

function verifyViewValue(value, sandbox, name, exportName) {
  assert(!(value.prototype instanceof sandbox.ViewPU), `${name}.${exportName} must not extend ViewPU`);
  assert(!(value.prototype instanceof sandbox.ViewV2), `${name}.${exportName} must not extend ViewV2`);
  const view = new value(null, {});
  assert.strictEqual(view.nativeViewPartialUpdate, undefined);
  assert.strictEqual(sandbox.ViewPU.create(view), undefined);
  assert.strictEqual(sandbox.ViewV2.create(view), undefined);
  view.paramsGenerator_ = () => ({});
}

function verifyClassValue(value, sandbox, name, exportName, state) {
  const isView = /^class\s/.test(Function.prototype.toString.call(value)) &&
    ['initialRender', 'build', 'aboutToBeDeleted'].some(key => typeof value.prototype[key] === 'function' ||
      Object.getOwnPropertyNames(value.prototype).includes(key)) ||
    (generator.initialTypeFile(generator.loadComponentManifest(manifestPath, sourceRoot)
      .find(spec => spec.component === name)).contents.members[exportName]?.componentVersion !== undefined);
  const instance = isView ? new value(null, {}) : new value();
  if (isView) {
    assert.strictEqual(typeof instance.initialRender, 'function', `${name}.${exportName} inert view`);
    assert.strictEqual(value.prototype instanceof sandbox.ViewPU, false);
    assert.strictEqual(value.prototype instanceof sandbox.ViewV2, false);
  }
  assert(instance.isAutoMock, `${name}.${exportName} instance`);
  exerciseMethods(instance, Object.getOwnPropertyNames(instance), state);
  exerciseMethods(value, Object.getOwnPropertyNames(value), state);
}

function verifyFunctionValue(value, sandbox, name, exportName, state) {
  const isClass = /^class\s/.test(Function.prototype.toString.call(value));
  if (!isClass) {
    value();
    state.invocations++;
    return;
  }
  verifyClassValue(value, sandbox, name, exportName, state);
}

function verifyModuleExport(module, exportName, value, sandbox, name, state) {
  if (['default', 'isAutoMock'].includes(exportName)) {
    return;
  }
  state.exports++;
  assert.strictEqual(module[exportName], value, `${name}.${exportName} export`);
  if (typeof value === 'function') {
    verifyFunctionValue(value, sandbox, name, exportName, state);
  } else if (!['number', 'string', 'boolean'].includes(typeof value)) {
    assert(value && typeof value === 'object', `${name}.${exportName} enum`);
    assert(!Object.isFrozen(value), `${name}.${exportName} mutable enum`);
  }
}

function verifyRuntimeModule(sandbox, name, state, useNativeIndex = true) {
  const module = useNativeIndex ? vm.runInContext(`requireNapi(${JSON.stringify(`arkui.advanced.${name}`)})`, sandbox) :
    vm.runInContext(`mock${name}()`, sandbox);
  assert(module && module.isAutoMock, `${name} module`);
  for (const [exportName, value] of Object.entries(module)) {
    verifyModuleExport(module, exportName, value, sandbox, name, state);
  }
}

function verifyFullRuntime(content, lazyRuntime = undefined) {
  const { sandbox, warnings, nativeCalls, lazyLoads = [], infos = [] } = lazyRuntime || createRuntime(content);
  const state = { exports: 0, invocations: 0 };
  for (const name of MODULE_NAMES) {
    verifyRuntimeModule(sandbox, name, state, !!lazyRuntime);
  }
  const expected = generator.loadComponentManifest(manifestPath, sourceRoot)
    .filter(spec => spec.kind === 'module')
    .reduce((count, spec) => count + expectedExportNames(generator.initialTypeFile(spec)).length, 0);
  assert.strictEqual(state.exports, expected);
  if (MODULE_NAMES.length) {
    assert(state.invocations > 0);
    assert(warnings.length > 0);
  }
  return { sandbox, nativeCalls, state, lazyLoads, infos, warnings };
}

function verifyArrayDataSemantics(sandbox) {
  const segment = sandbox.requireNapi('arkui.advanced.SegmentButton');
  const items = new segment.SegmentButtonItemOptionsArray([{ text: 'first' }]);
  assert(items[0] instanceof segment.SegmentButtonItemOptions);
  assert.strictEqual(items.push({ text: 'second' }), 2);
  assert(items[1] instanceof segment.SegmentButtonItemOptions);
  assert(items.pop() instanceof segment.SegmentButtonItemOptions);
  assert(segment.SegmentButtonOptions.tab({ buttons: items }) instanceof segment.SegmentButtonOptions);
  const segmentV2 = sandbox.requireNapi('arkui.advanced.SegmentButtonV2');
  const v2Items = new segmentV2.SegmentButtonV2Items([{ text: 'text', icon: 'icon' }]);
  assert(v2Items[0] instanceof segmentV2.SegmentButtonV2Item);
  assert.strictEqual(typeof v2Items[0].isHybrid, 'boolean');
  assert.strictEqual(typeof v2Items.hasHybrid, 'boolean');
  const chipGroupV2 = sandbox.requireNapi('arkui.advanced.ChipGroupV2');
  const arrayTypes = [
    segment.SegmentButtonItemOptionsArray,
    segmentV2.SegmentButtonV2Items,
    chipGroupV2.ChipGroupV2Items
  ];
  for (const ArrayType of arrayTypes) {
    const empty = new ArrayType([]);
    assert(empty.map(item => item) instanceof ArrayType);
    assert(empty.filter(item => false) instanceof ArrayType);
    assert(empty.flatMap(item => []) instanceof ArrayType);
    assert.strictEqual(empty.map(item => item).length, 0);
    assert.strictEqual(empty.filter(item => false).length, 0);
    assert.strictEqual(empty.flatMap(item => []).length, 0);
    assert.strictEqual(new ArrayType(3).length, 3);
  }
}

function verifyClassDataSemantics(sandbox) {
  const chipV2 = sandbox.requireNapi('arkui.advanced.ChipV2');
  const chipIcon = new chipV2.ChipV2PrefixImageIcon({ src: 'icon' });
  assert(chipIcon instanceof chipV2.ChipV2ImageIcon);
  assert(chipIcon instanceof chipV2.ChipV2Icon);
  assert.strictEqual(chipIcon.src, 'icon');
  const toolBarV2 = sandbox.requireNapi('arkui.advanced.ToolBarV2');
  const toolBarV2Spec = generator.loadComponentManifest(manifestPath, sourceRoot)
    .find(spec => spec.component === 'ToolBarV2');
  const toolBarV2Buffer = generator.initialTypeFile(toolBarV2Spec);
  const advancedItem = publicRuntimeExports(toolBarV2Buffer).find(record => {
    return record.type === 'class' && record.heritage?.name === 'ToolBarV2Item';
  });
  assert(advancedItem, 'ToolBarV2 derived item declaration');
  assert(new toolBarV2[advancedItem.key]() instanceof toolBarV2.ToolBarV2Item);
  const tree = sandbox.requireNapi('arkui.advanced.TreeView');
  const controller = new tree.TreeController();
  assert.strictEqual(controller.addNode(), controller);
  assert(tree.TreeListenerManager.getInstance() instanceof tree.TreeListenerManager);
  assert(tree.TreeListenerManager.getInstance().getTreeListener() instanceof tree.TreeListener);
  const toolBar = sandbox.requireNapi('arkui.advanced.ToolBar');
  const modifier = new toolBar.ToolBarModifier();
  assert.strictEqual(modifier.height(10), modifier);
}

function verifyEnumDataSemantics(sandbox, segment, tree) {
  assert.strictEqual(tree.TreeListenType.NODE_CLICK, 'NodeClick');
  assert.strictEqual(tree.TreeListenType.NodeClick, undefined);
  const editableTitleBar = sandbox.requireNapi('arkui.advanced.EditableTitleBar');
  assert.strictEqual(editableTitleBar.EditableLeftIconType.Back, 0);
  assert.strictEqual(editableTitleBar.EditableLeftIconType[0], 'Back');
  assert.strictEqual(segment.SegmentButtonInteractionMode[0], 'FOLLOWING_DRAG');
  assert.doesNotThrow(() => {
    segment.SegmentButtonInteractionMode.FOLLOWING_DRAG = 0;
  });
}

function verifyDataSemantics(sandbox) {
  const has = (...names) => names.every(name => MODULE_NAMES.includes(name));
  if (has('SegmentButton', 'SegmentButtonV2', 'ChipGroupV2')) verifyArrayDataSemantics(sandbox);
  if (has('ChipV2', 'ToolBarV2', 'TreeView', 'ToolBar')) verifyClassDataSemantics(sandbox);
  if (has('SegmentButton', 'TreeView', 'EditableTitleBar')) {
    verifyEnumDataSemantics(sandbox, sandbox.requireNapi('arkui.advanced.SegmentButton'),
      sandbox.requireNapi('arkui.advanced.TreeView'));
  }
}

function verifyGlobals(sandbox, nativeCalls) {
  if (hasFolderStack) {
    assert(sandbox.FolderStack);
    sandbox.FolderStack.create({});
    sandbox.FolderStack.width(10);
    sandbox.FolderStack.pop();
    assert.deepStrictEqual(nativeCalls, [['create'], ['discard']]);
  }
  for (const name of ['DatePicker', 'TimePicker', 'TextPicker', 'DatePickerDialog', 'TimePickerDialog', 'TextPickerDialog']) {
    assert.strictEqual(sandbox[name], undefined, name);
  }
  sandbox.CalendarPickerDialog?.show();
  const context = sandbox.getUIContext();
  for (const name of ['showDatePickerDialog', 'showTimePickerDialog', 'showTextPickerDialog']) {
    assert.strictEqual(typeof context[name], 'undefined', `${name} must not be mocked`);
  }
  assert.strictEqual(context.showActionSheet(), 17);
}

function writeSyntheticDeclarations(root) {
  const declaration = `
export declare enum NumberEnum { ZERO, ONE = 3, TWO }
export declare enum StringEnum { VALUE = "value" }
export abstract class Base { name(): string; }
export declare class Child extends Base {
  get count(): number;
  static create(): Child;
}
declare class ExportedLater { value: string; }
export { ExportedLater };
@ComponentV2
export declare struct DemoComponent { build(): void; }
@ComponentV2()
export declare struct DemoComponentWithCall { build(): void; }
export declare function run(): Promise<number>;
`;
  const file = path.join(root, '@ohos.demo.d.ets');
  fs.writeFileSync(file, declaration);
  return file;
}

function verifySyntheticAst() {
  const declaration = writeSyntheticDeclarations(tempRoot);
  const output = path.join(tempRoot, 'synthetic.js');
  const spec = { kind: 'module', path: declaration, component: 'Demo', options: {} };
  generator.generateMockBundle([spec], sourceRoot, output);
  const content = fs.readFileSync(output, 'utf8');
  // This fixture independently specifies the exported names.
  const { sandbox } = createRuntime(content);
  const exports = sandbox.mockDemo();
  assert.deepStrictEqual(Object.keys(exports).sort(),
    ['Base', 'Child', 'DemoComponent', 'DemoComponentWithCall', 'ExportedLater',
      'NumberEnum', 'StringEnum', 'isAutoMock', 'run'].sort());
  assert(content.includes('class Child extends Base'));
  assert(content.indexOf('class Base') < content.indexOf('class Child extends Base'));
  assert(content.includes('Object.defineProperty(this, "count"'));
  assert(content.includes('Child.create = function(...args)'));
  assert(content.includes('class DemoComponent {'));
  assert(content.includes('class DemoComponentWithCall {'));
  assert(content.includes('function run(...args)'));
  assert(content.includes('Promise.resolve(0)'));
  for (const text of ['ZERO: 0', '"0": "ZERO"', 'ONE: 3', '"3": "ONE"', 'TWO: 4', '"4": "TWO"']) {
    assert(content.includes(text), text);
  }
}

function assertStrictFailure(action, pattern) {
  const previous = process.env.WEARABLE_MOCK_STRICT;
  process.env.WEARABLE_MOCK_STRICT = '1';
  try {
    assert.throws(action, pattern);
  } finally {
    if (previous === undefined) {
      delete process.env.WEARABLE_MOCK_STRICT;
    } else {
      process.env.WEARABLE_MOCK_STRICT = previous;
    }
  }
}

function verifyBestEffortModules() {
  const root = path.join(tempRoot, 'best-effort');
  fs.mkdirSync(root);
  const specs = ['Healthy', 'Broken'].map(component => ({
    kind: 'module', component, options: {},
    path: path.join(root, '@ohos.arkui.advanced.' + component + '.d.ets')
  }));
  specs[1].options.requiredExports = ['First', 'Second'];
  fs.writeFileSync(specs[0].path, 'export declare function Healthy(): number;');
  fs.writeFileSync(specs[1].path, 'export declare class Broken {');
  const output = path.join(root, 'bootstrap.js');
  const generate = () => generator.generateMockArtifacts(specs, root, output, output + '.d');
  const artifacts = generate();
  assert.strictEqual(artifacts.payloads.length, 2);
  const { sandbox } = createRuntime(artifacts.bootstrap);
  const modules = artifacts.payloads.map(entry => {
    assert.strictEqual(fs.readFileSync(path.join(root, entry.jsPath), 'utf8'), entry.content);
    return loadLazyMockModule(entry.requestName, entry.content, sandbox, []);
  });
  assert.strictEqual(modules[0].Healthy(), 0);
  assert.strictEqual(modules[1].First(), undefined);
  assert(new modules[1].Second().isAutoMock);
  assert(fs.readFileSync(output + '.d', 'utf8').includes('Broken.d.ets'));
  assert(fs.readFileSync(path.join(root, 'napi/index.js'), 'utf8').includes('mockBroken'));
  assertStrictFailure(generate, /Broken.d.ets:/);
  assert(!fs.existsSync(output));
  verifyBrokenModuleDeclarations(specs, generate);
  fs.writeFileSync(specs[1].path, 'export declare function First(): void; export declare function Second(): void;');
  assert(generate().payloads[1].content.includes('function First('));
}

function verifyBrokenModuleDeclarations(specs, generate) {
  for (const [broken, expected] of [
    ["export * from './other';", /unsupported re-export/],
    ["export { X } from './other';", /unsupported re-export/],
    ['export { Missing };', /missing local declaration/],
    ['export declare class Duplicate {} export declare class Duplicate {}', /duplicate runtime declaration/],
    ['export declare const Extra: number; export declare const Extra: string;', /duplicate or invalid variable/],
    ['export declare const { value }: Options;', /duplicate or invalid variable/],
    ['declare class Extra {} export { Extra as Alias }; export { Extra as Alias };', /duplicate export/]
  ]) {
    fs.writeFileSync(specs[1].path, broken);
    const result = generate();
    const runtime = createRuntime(result.bootstrap).sandbox;
    const healthy = loadLazyMockModule(result.payloads[0].requestName, result.payloads[0].content, runtime, []);
    const fallback = loadLazyMockModule(result.payloads[1].requestName, result.payloads[1].content, runtime, []);
    assert.strictEqual(healthy.Healthy(), 0);
    assert.strictEqual(fallback.First(), undefined);
    assert(new fallback.Second().isAutoMock);
    assertStrictFailure(generate, error => {
      assert(expected.test(error.message));
      assert.strictEqual(error.message.split(specs[1].path).length - 1, 1);
      return true;
    });
  }
}

function verifySdkChanges() {
  const file = path.join(tempRoot, '@ohos.arkui.advanced.Sample.d.ets');
  const output = path.join(tempRoot, 'sample.js');
  const spec = { kind: 'module', path: file, component: 'Sample', options: {} };
  const generate = text => {
    fs.writeFileSync(file, text);
    const content = generator.generateMockBundle([spec], sourceRoot, output);
    return createRuntime(content).sandbox.mockSample();
  };
  const component = `
@Component
export declare struct Sample {
  static get enabled(): boolean;
  static count: number;
  static available(): boolean;
  build(): void;
}
`;
  verifyAddedSdkMembers(generate, component);
  assert(generate(component + 'interface Unused { broken: ; } type UnusedAlias = ; declare const unused: ;').Sample);
  assertStrictFailure(() => generate(component + 'type Flag = ; export declare const enabled: Flag;'), /Sample.d.ets:/);
  assert.strictEqual(generate(component + 'type Flag = ; export declare const enabled: Flag;').enabled, undefined);
  assert.deepStrictEqual(Object.keys(generate(component)).sort(), ['Sample', 'isAutoMock']);
  assert(generate(component + 'export { Removed };').Sample);
  assert(generate(component + component).Sample);
  assertStrictFailure(() => generate(component + 'export { Removed };'), /missing local declaration.*Removed/);
  assertStrictFailure(() => generate(component + component), /duplicate runtime declaration/);
  assert.throws(() => generate('export declare class Extra {}'), /missing exported component/);
  assertStrictFailure(() => generate(component + 'export declare class Broken {'), /Sample.d.ets:/);
}

function verifyAddedSdkMembers(generate, component) {
  const added = generate(component + `
export declare class Extra {
  constructor(value: number);
  constructor(value: string);
  toString(): string;
  /** @since 25 static */
  staticOnly(): void;
}
export { Extra as Alias };
export { Extra as Another };
export declare class Items extends Array<number> {
  constructor();
  reset(callback: () => void): boolean;
}
`);
  assert.strictEqual(added.Extra, added.Alias);
  assert.strictEqual(added.Extra, added.Another);
  assert.strictEqual(new added.Extra(7).toString(), '');
  assert.strictEqual(new added.Extra('value').staticOnly, undefined);
  assert.strictEqual(added.Sample.count, 0);
  assert.strictEqual(added.Sample.enabled, false);
  assert.strictEqual(added.Sample.available(), false);
  assert.strictEqual(new added.Items().reset(() => assert.fail('unexpected callback')), false);
}

function verifyModuleEvolution() {
  const file = path.join(tempRoot, '@ohos.arkui.advanced.Variants.d.ets');
  const manifest = path.join(tempRoot, 'variants.json');
  const generate = (declaration, requiredExports) => {
    fs.writeFileSync(file, declaration);
    fs.writeFileSync(manifest, JSON.stringify([{ path: file, output: "arkui/advanced/variants", requiredExports }]));
    const specs = generator.loadComponentManifest(manifest, sourceRoot);
    const content = generator.generateMockBundle(specs, sourceRoot, path.join(tempRoot, 'variants.js'));
    return createRuntime(content).sandbox.mockVariants();
  };
  const variant = 'export declare function Variant(): void;';
  verifyModuleExports(generate, variant);
  verifyModuleRecovery(generate, variant);
}

function verifyConstructorOptions(module) {
  const options = new module.Options({
    enabled: true, label: 'custom', isAutoMock: false, readOnly: 'override',
    run: () => assert.fail('constructor must retain the mock method')
  });
  assert.strictEqual(options.enabled, true);
  assert.strictEqual(options.label, 'custom');
  assert.strictEqual(options.isAutoMock, true);
  assert.strictEqual(options.readOnly, '');
  assert.strictEqual(options.run(), false);
  const inherited = new module.Options({
    get inheritedReadOnly() { assert.fail('must not read accessor input'); },
    get inheritedRun() { assert.fail('must not read method input'); }
  });
  assert.strictEqual(inherited.inheritedReadOnly, '');
  assert.strictEqual(inherited.inheritedRun(), false);
}

function verifyModuleExports(generate, variant) {
  const module = generate(variant + `
type Flag = boolean;
type Total = number;
type Result = Promise<Total>;
export declare class Settings {
  static defaults: Later;
  static mode: Mode;
  fetch(): Result;
  fetch(callback: () => void): void;
}
export declare enum Mode { Default = 4 }
export declare class Later { next?: Later; }
export declare class OptionsBase {
  get inheritedReadOnly(): string;
  inheritedRun(): boolean;
}
export declare class Options extends OptionsBase {
  enabled: boolean;
  label: string;
  get readOnly(): string;
  run(): boolean;
}
export declare const limit = -4, label = 'text';
declare const count: Total;
export { count as size };
export declare let available: Flag;
export declare class Collection extends Array<number> {
  static create(): Flag;
  static make(): Collection;
  total(): Total;
}
`, ['Variant']);
  verifyConstructorOptions(module);
  assert.strictEqual(module.Settings.mode, 4);
  assert(module.Settings.defaults instanceof module.Later);
  assert.strictEqual(module.Settings.defaults.next, undefined);
  assert.strictEqual(typeof new module.Settings().fetch().then, 'function');
  assert.strictEqual(module.size, 0);
  assert.strictEqual(module.limit, -4);
  assert.strictEqual(module.label, 'text');
  assert.strictEqual(module.available, false);
  assert.strictEqual(module.Collection.create(), false);
  assert.strictEqual(module.Collection.make().total(), 0);
  assert.strictEqual('size' in generate(variant, ['Variant']), false);
  assert.throws(() => generate(variant, ['Removed']), /missing exported component "Removed"/);
  assert.throws(() => generate(variant, []), /requiredExports/);
}

function verifyModuleRecovery(generate, variant) {
  const degraded = generate(variant + [
    'type Loop = Loop;',
    'export declare namespace Extension { function ignored(): void; }',
    'export const unsafe = execute();',
    'export class A extends B { good(): boolean; bad(): Loop; }',
    'export class B extends A {}',
    'export enum Status { Bad = execute(), Pending, Ok = 4 }'
  ].join('\n'), ['Variant']);
  assert.strictEqual(degraded.unsafe, undefined);
  assert.strictEqual(new degraded.A().good(), false);
  assert.strictEqual(new degraded.A().bad(), undefined);
  assert.strictEqual(degraded.Status.Pending, undefined);
  assert.strictEqual(degraded.Status.Ok, 4);
  assertStrictFailure(() => generate(variant + 'export const unsafe = execute();', ['Variant']),
    /unsupported initializer/);
  assertStrictFailure(() => generate(variant + 'type Loop = Loop; export const bad: Loop;', ['Variant']),
    /Cyclic type alias/);
}

function verifyDialogScope() {
  const file = path.join(tempRoot, 'calendar_picker.d.ts');
  const output = path.join(tempRoot, 'calendar.js');
  const generate = (component, body, dialog) => {
    fs.writeFileSync(file, `
declare interface ${component}Interface { (): ${component}Attribute; }
declare const ${component}: ${component}Interface;
declare class ${component}Attribute extends CommonMethod<${component}Attribute> {}
declare class ${component}Dialog { ${body} }
`);
    return generator.generateMockBundle([{ kind: 'global', path: file, component, options: { dialog } }], sourceRoot, output);
  };
  const methods = 'static show(): void; static added(): void;';
  assert(!generate('FolderStack', methods).includes('FolderStackDialog'));
  assert(!generate('CalendarPicker', methods).includes('CalendarPickerDialog'));
  assert(generate('Sample', methods, 'SampleDialog').includes('class JSSampleDialog'));
  const content = generate('CalendarPicker', methods, 'CalendarPickerDialog');
  assert(content.includes('static show('));
  assert(!content.includes('static added('));
  assert.throws(() => generate('CalendarPicker', '', 'CalendarPickerDialog'), /missing CalendarPickerDialog.show/);
}

function verifyScopedDiagnostics() {
  const root = path.join(tempRoot, 'scoped');
  const api = path.join(root, 'interface/sdk-js/api/@internal/component/ets');
  fs.mkdirSync(api, { recursive: true });
  const commonPath = path.join(api, 'common.d.ts');
  const file = path.join(api, 'sample.d.ts');
  const spec = { kind: 'global', path: file, component: 'Sample', options: {}, inferFromDeclaration: true };
  const output = path.join(root, 'out.js');
  const common = 'declare class CommonMethod<T> { width(value: number): T; }';
  const component = `
declare interface SampleInterface { (): SampleAttribute; }
declare const Sample: SampleInterface;
declare class SampleAttribute extends CommonMethod<SampleAttribute> { reset(): void; }
`;
  const generate = (base, entry = component) => {
    fs.writeFileSync(commonPath, base);
    fs.writeFileSync(file, entry);
    return generator.generateMockArtifacts([spec], root, output).bootstrap;
  };
  const original = generate(common);
  assert(original.includes('static width(') && original.includes('static reset('));
  const broken = 'declare class DynamicNode<T> { onMove(handler: T): T;\n';
  const next = 'declare interface EdgeEffectOptions { alwaysEnabled: boolean; }';
  assert.strictEqual(generate(common + '\n' + broken + next), original);
  assert.strictEqual(generate(broken + common, component + broken + next), original);
  assert.strictEqual(generate(common + '\ndeclare enum Unused { A = unsupported() }'), original);
  assert.throws(() => generate(common.slice(0, -1) + '\n' + next), /common\.d\.ts:\d+:\d+/);
  assert(!fs.existsSync(output));
  assert.strictEqual(generate(common.replace('number', '')), original);
  assert.strictEqual(generate(common, component.replace('reset(): void', 'reset(): ')), original);
  assertStrictFailure(() => generate(common.replace('number', '')), /common\.d\.ts:\d+:\d+/);
  assertStrictFailure(() => generate(common, component.replace('reset(): void', 'reset(): ')), /sample\.d\.ts:\d+:\d+/);
  assert.throws(() => generate(broken + next), /Missing CommonMethod/);
  assert.strictEqual(generate(common), original);
}

function verifyInvalidGlobal() {
  const invalidRoot = path.join(tempRoot, 'invalid');
  const declarationDir = path.join(invalidRoot, 'interface/sdk-js/api/@internal/component/ets');
  fs.mkdirSync(declarationDir, { recursive: true });
  const commonDeclaration = 'declare class CommonMethod<T> { width(value: number): T; }';
  fs.writeFileSync(path.join(declarationDir, 'common.d.ts'), commonDeclaration);
  fs.writeFileSync(path.join(declarationDir, 'folder_stack.d.ts'), `
interface FolderStackInterface { create(options?: number): FolderStackAttribute; }
declare const FolderStack: FolderStackInterface;
declare class FolderStackAttribute extends CommonMethod<FolderStackAttribute> {
  width(value: number): FolderStackAttribute;
}
`);
  assert.throws(() => {
    generator.generateMockBundle([{
      kind: 'global',
      path: path.join(declarationDir, 'folder_stack.d.ts'),
      component: 'FolderStack',
      options: {}
    }], invalidRoot, path.join(invalidRoot, 'out.js'));
  }, /no callable signature/);
}

function loadOutOfScopeSpecs() {
  const extraManifest = path.join(tempRoot, 'out-of-scope-manifest.json');
  const entries = [
    '//interface/sdk-js/api/@internal/component/ets/xcomponent.d.ts',
    '//interface/sdk-js/api/@internal/component/ets/video.d.ts',
    '//interface/sdk-js/api/@ohos.arkui.advanced.ArcButton.d.ets'
  ];
  fs.writeFileSync(extraManifest, JSON.stringify(entries));
  const specs = generator.loadComponentManifest(extraManifest, sourceRoot);
  assert(specs[0].inferFromDeclaration);
  const buffers = specs.map(spec => generator.initialTypeFile(spec));
  assert.deepStrictEqual(buffers.map(buffer => buffer.component), ['XComponent', 'Video', 'ArcButton']);
  return specs;
}

function verifyOutOfScopeEagerRuntime(content, specs) {
  const { sandbox, nativeCalls } = createRuntime(content);
  generator.generateMockArtifacts(specs, sourceRoot, path.join(tempRoot, 'out-of-scope-lazy.js'));
  const originalRequireNapi = sandbox.requireNapi;
  installLazyMockLoader(sandbox, originalRequireNapi, generator.generateMockArtifacts(
    specs, sourceRoot, path.join(tempRoot, 'out-of-scope-lazy.js')), []);
  sandbox.XComponent.create({});
  sandbox.XComponent.width(10);
  sandbox.XComponent.onLoad(() => {});
  sandbox.XComponent.pop();
  sandbox.Video.create({});
  sandbox.Video.width(20);
  sandbox.Video.autoPlay(true);
  sandbox.Video.onError(() => {});
  sandbox.Video.pop();
  assert.deepStrictEqual(nativeCalls, [
    ['create'], ['discard'],
    ['create'], ['discard']
  ]);
  const arc = sandbox.requireNapi('arkui.advanced.ArcButton');
  for (const name of [
    'ArcButtonPosition', 'ArcButtonStyleMode', 'ArcButtonStatus',
    'ArcButtonProgressConfig', 'ArcButtonOptions', 'ArcButton'
  ]) {
    assert(arc[name], name);
  }
  const view = new arc.ArcButton(null, {});
  assert.doesNotThrow(() => {
    view.initialRender();
    view.aboutToBeDeleted();
  });
  assert.strictEqual(arc.ArcButtonPosition[0], 'TOP_EDGE');
  assert(new arc.ArcButtonOptions({}).isAutoMock);
  assert(new arc.ArcButtonProgressConfig({}).isAutoMock);
}

function verifyOutOfScopeLazyRuntime(specs) {
  const lazyArtifacts = generator.generateMockArtifacts(specs, sourceRoot, path.join(tempRoot, 'lazy-extra.js'));
  const lazy = createLazyRuntime(lazyArtifacts);
  assert.deepStrictEqual(lazy.lazyLoads, []);
  lazy.sandbox.XComponent.create({});
  lazy.sandbox.XComponent.width(10);
  lazy.sandbox.XComponent.onLoad(() => {});
  lazy.sandbox.XComponent.pop();
  lazy.sandbox.Video.create({});
  lazy.sandbox.Video.autoPlay(true);
  lazy.sandbox.Video.pop();
  const lazyArc = lazy.sandbox.requireNapi('arkui.advanced.ArcButton');
  const lazyView = new lazyArc.ArcButton(null, {});
  assert(!(lazyView instanceof lazy.sandbox.ViewPU));
  assert(!(lazyView instanceof lazy.sandbox.ViewV2));
  assert.doesNotThrow(() => {
    lazyView.initialRender();
    lazyView.aboutToBeDeleted();
  });
  assert.strictEqual(lazyArc.ArcButtonPosition[0], 'TOP_EDGE');
  assert.deepStrictEqual(new Set(lazy.lazyLoads), new Set(['arkui.advanced.ArcButton']));
}

function verifyOutOfScopeGenericity() {
  const specs = loadOutOfScopeSpecs();
  const output = path.join(tempRoot, 'out-of-scope.js');
  generator.generateMockBundle(specs, sourceRoot, output);
  const content = fs.readFileSync(output, 'utf8');
  assert(content.includes('class JSXComponent extends JSWearableComponentMock'));
  assert(content.includes('class JSVideo extends JSWearableComponentMock'));
  assert(content.includes('class ArcButton {'));
  assert(!content.includes('class JSXcomponent'));
  verifyOutOfScopeEagerRuntime(content, specs);
  verifyOutOfScopeLazyRuntime(specs);
}

try {
  const specs = generator.loadComponentManifest(manifestPath, sourceRoot);
  generator.generateMockArtifacts(specs, sourceRoot, lazyOutputPath, lazyDepfilePath);
  check('module declarations match manifest outputs in order', () => {
    assert.strictEqual(specs.length, selected.length);
    assert.deepStrictEqual(specs.filter(spec => spec.kind === 'module').map(spec => spec.component), MODULE_NAMES);
    assert(specs.every(spec => fs.existsSync(spec.path)));
    assert(specs.every(spec => !spec.path.includes('.static.d.')));
    for (const excluded of [
      'date_picker.d.ts', 'time_picker.d.ts', 'text_picker.d.ts', 'UIContext'
    ]) {
      assert(!specs.some(spec => spec.path.includes(excluded)), excluded);
    }
  });

  check('full generation is deterministic and depfile is complete', () => {
    const first = generator.generateMockBundle(specs, sourceRoot, outputPath, depfilePath);
    const second = generator.generateMockBundle(specs, sourceRoot, outputPath, depfilePath);
    assert.strictEqual(first, second);
    const depfile = fs.readFileSync(depfilePath, 'utf8');
    specs.forEach(spec => assert(depfile.includes(spec.path), spec.path));
    assert.strictEqual(depfile.includes(path.join(sourceRoot, 'interface/sdk-js/api/@internal/component/ets/common.d.ts')),
      specs.some(spec => spec.kind === 'global'));
  });

  check('generated JavaScript contains all declaration forms and exclusions', () => {
    const content = fs.readFileSync(outputPath, 'utf8');
    for (const name of MODULE_NAMES) {
      assert(content.includes(`export function mock${name}()`), name);
    }
    for (const excluded of ['DatePicker', 'TimePicker', 'TextPicker']) {
      assert(!content.includes(`globalThis.${excluded} = JS${excluded}`), excluded);
    }
    assert(!content.includes('interface mocked in the Previewer'));
    assert(!content.includes('showActionSheet(...args)'));
    assert(!content.includes('class JSDatePickerDialog'));
    assert(!content.includes('__wearableOriginalGetUIContext'));
  });

  check('AST handles synthetic enums, inheritance, export lists and ComponentV2', verifySyntheticAst);

  check('NAPI files follow mockxxx and class scanning conventions', () => {
    const indexContent = fs.readFileSync(path.join(tempRoot, 'napi/index.js'), 'utf8');
    for (const spec of specs.filter(spec => spec.kind === 'module')) {
      const fileName = `ohos_${spec.artifact.requestName.replace(/\./g, '_')}.js`;
      const filePath = path.join(tempRoot, 'napi', fileName);
      const content = fs.readFileSync(filePath, 'utf8');
      const payloadPath = path.join(tempRoot, spec.artifact.jsPath);
      assert.strictEqual(content, fs.readFileSync(payloadPath, 'utf8'), `${fileName} payload identity`);
      assert(indexContent.includes(
        `import { mock${spec.component} } from './${fileName.substring(0, fileName.length - 3)}';`), fileName);
      assert(indexContent.includes(`mockModules[args[0]] = mock${spec.component}();`), fileName);
      assert.strictEqual((content.match(/export function mock/g) || []).length, 1, filePath);
      assert(content.includes(`export function mock${spec.component}()`), filePath);
      assert.strictEqual((content.match(/export default /g) || []).length, 1, filePath);
      const buffer = generator.initialTypeFile(spec);
      const expectedNames = expectedExportNames(buffer).sort();
      const moduleSandbox = { console, globalThis: {} };
      vm.createContext(moduleSandbox);
      const moduleExports = vm.runInContext(
        content.replace(/export function (mock\w+)\(\) \{/, 'const $1 = function() {')
          .replace(/export default\s+([^;]+);/, 'globalThis.moduleExports = $1;') +
        '\nglobalThis.moduleExports;', moduleSandbox);
      assert.deepStrictEqual(Object.keys(moduleExports)
        .filter(name => name !== 'isAutoMock').sort(), expectedNames, filePath);
      for (const record of publicRuntimeExports(buffer).filter(record => record.type === 'class')) {
        assert(content.includes(`class ${record.key}`), `${filePath}: ${record.key}`);
        assert(!content.includes(`  static ${record.key}`), `${filePath}: ${record.key} static member in class`);
        for (const member of Object.values(record.members).filter(member => member.type === 'function')) {
          if (member.isStatic) {
            assert(content.includes(`${record.key}.${member.key} = function`) ||
              content.includes(`Object.defineProperty(${record.key}, "${member.key}"`),
            `${filePath}: ${record.key}.${member.key} outside class`);
          } else {
            assert(content.includes(`this.${member.key} = function`) ||
              content.includes(`Object.defineProperty(this, "${member.key}"`),
            `${filePath}: ${record.key}.${member.key} in constructor`);
          }
        }
      }
    }
  });

  let runtime;
  check('all configured advanced modules and their exports execute without exceptions', () => {
    const content = fs.readFileSync(outputPath, 'utf8');
    runtime = verifyFullRuntime(content);
  });

  check('arrays, inheritance, controllers and enum mappings preserve behavior', () => {
    verifyDataSemantics(runtime.sandbox);
  });

  check('global create/discard, dialogs and UIContext remain selective', () => {
    verifyGlobals(runtime.sandbox, runtime.nativeCalls);
  });

  check('base component attributes stay silent while entries warn', () => {
    const { sandbox, warnings } = createRuntime(fs.readFileSync(lazyOutputPath, 'utf8'));
    const expected = [];
    for (const spec of specs.filter(item => item.kind === 'global')) {
      const component = sandbox[spec.component];
      component.create({});
      assert.strictEqual(component.width(10), component);
      if (spec.component === 'FolderStack') assert.strictEqual(component.alignContent(1), component);
      component.pop();
      const message = `[UnsupportedOnWearable] ${spec.component} is not supported on Wearable devices`;
      expected.push(message, message);
      if (spec.options.dialog) {
        sandbox[spec.options.dialog].show();
        expected.push(`[UnsupportedOnWearable] ${spec.options.dialog}.show is not supported on Wearable devices`);
      }
    }
    assert.deepStrictEqual(warnings, expected);
  });

  check('native-first fallback and existing globals are preserved', () => {
    const artifacts = generator.generateMockArtifacts(specs, sourceRoot, lazyOutputPath, lazyDepfilePath);
    const { sandbox } = createLazyRuntime(artifacts, true);
    const existingFolderStack = sandbox.FolderStack;
    assert.strictEqual(sandbox.requireNapi(nativeRequest), sandbox.nativeModule);
    if (fallbackRequest) {
      assert.strictEqual(sandbox.requireNapi(fallbackRequest).isAutoMock, true);
      assert(sandbox.nativeModuleCalls.includes(fallbackRequest));
    }
    assert.throws(() => sandbox.requireNapi('other.module'), error => error === sandbox.nativeError);
    assert.strictEqual(sandbox.FolderStack, existingFolderStack);
  });

  let lazyArtifacts;
  check('production bootstrap preloads only the base mocks', () => {
    lazyArtifacts = generator.generateMockArtifacts(specs, sourceRoot, lazyOutputPath, lazyDepfilePath);
    for (const name of MODULE_NAMES) {
      assert(!lazyArtifacts.bootstrap.includes(`function mock${name}()`));
    }
    for (const spec of specs.filter(item => item.kind === 'global')) {
      assert(lazyArtifacts.bootstrap.includes(`class JS${spec.component} `));
      if (spec.options.dialog) assert(lazyArtifacts.bootstrap.includes(`class JS${spec.options.dialog} `));
    }
    assert(!lazyArtifacts.bootstrap.includes('class JSDatePickerDialog'));
    assert(!lazyArtifacts.bootstrap.includes('__wearableMockGlobalCall'));
    assert(!lazyArtifacts.bootstrap.includes('globalThis.requireNapi = function'));
    assert(!lazyArtifacts.bootstrap.includes('__wearableLazyPendingModules'));
    assert(!lazyArtifacts.bootstrap.includes('__wearableLazyOriginalRequireNapi'));
    assert(!lazyArtifacts.bootstrap.includes('__wearableOriginalGetUIContext'));
    for (const [index, entry] of manifest.entries()) {
      if (entry.output && dynamic(entry)) continue;
      assert(!fs.existsSync(path.join(tempRoot, `wearable_mock/js/${index}.js`)), `unexpected global payload ${index}`);
    }
  });

  check('production artifacts split configured lazy modules with matching install paths', () => {
    assert.deepStrictEqual(lazyArtifacts.payloads.map(payload => payload.requestName), MODULE_REQUESTS);
    assert.deepStrictEqual(lazyArtifacts.payloads.map(payload => payload.index),
      manifest.flatMap((entry, index) => dynamic(entry) && entry.output ? [index] : []));
    assert(lazyArtifacts.payloads.every(payload => payload.requestName.startsWith('arkui.advanced.')));
    const indexContent = fs.readFileSync(path.join(tempRoot, 'napi/index.js'), 'utf8');
    assert(!indexContent.includes("import '../arkWearableBase'"));
    assert(!indexContent.includes('requireOriginal'));
    for (const request of MODULE_REQUESTS) {
      assert(indexContent.includes(`case "${request}"`));
    }
    const pathMismatches = lazyArtifacts.payloads.map(payload => {
      const expectedOutputName = payload.requestName.split('.').pop().toLowerCase();
      return {
        requestName: payload.requestName,
        actual: `${payload.outputName}|${payload.abcPath}`,
        expected: `${expectedOutputName}|etc/abc/arkui/advanced/${expectedOutputName}.abc`
      };
    }).filter(item => item.actual !== item.expected);
    assert.deepStrictEqual(pathMismatches, []);
    for (const payload of lazyArtifacts.payloads) {
      assert(payload.content.includes('export default '), `${payload.requestName} default export`);
      const payloadPath = path.join(tempRoot, payload.jsPath);
      assert.strictEqual(fs.readFileSync(payloadPath, 'utf8'), payload.content);
      execFileSync(process.execPath, ['--input-type=module', '--check'], { input: payload.content, stdio: ['pipe', 'pipe', 'pipe'] });
      assert(path.isAbsolute(payload.abcPath) === false);
    }
    execFileSync(process.execPath, ['--input-type=module', '--check'], {
      input: fs.readFileSync(path.join(tempRoot, 'napi/index.js'), 'utf8'),
      stdio: ['pipe', 'pipe', 'pipe']
    });
  });

  check('production generation is deterministic and depfile is complete', () => {
    const second = generator.generateMockArtifacts(specs, sourceRoot, lazyOutputPath, lazyDepfilePath);
    assert.strictEqual(second.bootstrap, lazyArtifacts.bootstrap);
    assert.deepStrictEqual(second.payloads, lazyArtifacts.payloads);
    const depfile = fs.readFileSync(lazyDepfilePath, 'utf8');
    specs.forEach(spec => assert(depfile.includes(spec.path), spec.path));
  });

  let lazyRuntime;
  check('generated Wiki index executes native-first explicit factories and cache', () => {
    verifyWikiIndexExecution(lazyArtifacts);
  });

  check('lazy bootstrap loads nothing and removed pickers stay unmocked', () => {
    lazyRuntime = createLazyRuntime(lazyArtifacts);
    assert.strictEqual(lazyRuntime.sandbox.__wearableLazyPendingModules, undefined);
    assert(!lazyRuntime.infos.some(message => message.includes('lazy mock modules pending')));
    assert.deepStrictEqual(lazyRuntime.lazyLoads, []);
    assert(!lazyRuntime.infos.some(message => message.includes('lazy mock load')));
    assert.notStrictEqual(lazyRuntime.sandbox.requireNapi, lazyRuntime.originalRequireNapi);
    for (const name of ['DatePickerDialog', 'TimePickerDialog', 'TextPickerDialog']) {
      assert.strictEqual(lazyRuntime.sandbox[name], undefined, name);
    }
    const context = lazyRuntime.sandbox.getUIContext();
    for (const name of ['showDatePickerDialog', 'showTimePickerDialog', 'showTextPickerDialog']) {
      assert.strictEqual(typeof context[name], 'undefined', name);
    }
    assert.deepStrictEqual(lazyRuntime.lazyLoads, []);
    const popRuntime = createLazyRuntime(lazyArtifacts);
    if (hasFolderStack) {
      assert(popRuntime.sandbox.FolderStack);
      popRuntime.sandbox.FolderStack.pop();
    }
    assert.deepStrictEqual(popRuntime.lazyLoads, []);
    assert.deepStrictEqual(popRuntime.nativeCalls, hasFolderStack ? [['discard']] : []);
  });

  check('all configured advanced modules execute only through first-use payloads', () => {
    lazyRuntime = verifyFullRuntime('', lazyRuntime);
    assert.deepStrictEqual(lazyRuntime.lazyLoads, MODULE_REQUESTS);
    assert.strictEqual(lazyRuntime.state.exports, runtime.state.exports);
    assert.strictEqual(lazyRuntime.warnings.length > 0, MODULE_NAMES.length > 0);
    assert(lazyRuntime.warnings.every(message => message.startsWith('[UnsupportedOnWearable]')));
    assert.strictEqual(lazyRuntime.sandbox.__wearableLazyPendingModules, undefined);
    assert(!lazyRuntime.infos.some(message => message.includes('lazy mock modules pending')));
  });

  check('eager globals need no lazy loader and advanced modules stay lazy', () => {
    verifyDataSemantics(lazyRuntime.sandbox);
    assert.deepStrictEqual(lazyRuntime.lazyLoads, MODULE_REQUESTS);
    verifyGlobals(lazyRuntime.sandbox, lazyRuntime.nativeCalls);
    const before = lazyRuntime.nativeCalls.length;
    if (lazyRuntime.sandbox.CalendarPicker) {
      lazyRuntime.sandbox.CalendarPicker.create({});
      lazyRuntime.sandbox.CalendarPicker.width(10);
      lazyRuntime.sandbox.CalendarPicker.pop();
      assert.deepStrictEqual(lazyRuntime.nativeCalls.slice(before), [['create'], ['discard']]);
    }
    assert.deepStrictEqual(lazyRuntime.lazyLoads, MODULE_REQUESTS);
    assert.strictEqual(lazyRuntime.sandbox.__wearableLazyPendingModules, undefined);
    assert(!lazyRuntime.infos.some(message => message.includes('lazy mock load start:')));
    assert(!lazyRuntime.infos.some(message => message.includes('lazy mock load succeeded:')));
  });

  check('lazy loading preserves native-first, existing UIContext and per-runtime caches', () => {
    const nativeLazy = createLazyRuntime(lazyArtifacts, true);
    assert.strictEqual(nativeLazy.sandbox.requireNapi(nativeRequest), nativeLazy.sandbox.nativeModule);
    if (fallbackRequest) assert.strictEqual(nativeLazy.sandbox.requireNapi(fallbackRequest).isAutoMock, true);
    assert.strictEqual(nativeLazy.sandbox.__wearableLazyPendingModules, undefined);
    assert.throws(() => nativeLazy.sandbox.requireNapi('other.module'), error => error === nativeLazy.sandbox.nativeError);
    assert.deepStrictEqual(nativeLazy.lazyLoads, MODULE_REQUESTS.slice(0, 1));
    assert.strictEqual(nativeLazy.sandbox.FolderStack.name, 'ExistingFolderStack');
    assert(!nativeLazy.lazyLoads.includes('wearable.mock.0'));

    const preserved = createLazyRuntime(lazyArtifacts, false, {
      showDatePickerDialog() { return 41; },
      showTimePickerDialog() { return 42; },
      showTextPickerDialog() { return 43; }
    });
    const context = preserved.sandbox.getUIContext();
    assert.strictEqual(context.showDatePickerDialog(), 41);
    assert.strictEqual(context.showTimePickerDialog(), 42);
    assert.strictEqual(context.showTextPickerDialog(), 43);
    assert.strictEqual(context.showActionSheet(), 17);
    assert.deepStrictEqual(preserved.lazyLoads, []);
    const missing = createLazyRuntime(lazyArtifacts);
    const missingContext = missing.sandbox.getUIContext();
    assert.strictEqual(typeof missingContext.showDatePickerDialog, 'undefined');
    assert.strictEqual(typeof missingContext.showTimePickerDialog, 'undefined');
    assert.strictEqual(typeof missingContext.showTextPickerDialog, 'undefined');
    assert.deepStrictEqual(missing.lazyLoads, []);

    if (!fallbackRequest) return;
    const first = createLazyRuntime(lazyArtifacts);
    const second = createLazyRuntime(lazyArtifacts);
    const firstModule = first.sandbox.requireNapi(fallbackRequest);
    const secondModule = second.sandbox.requireNapi(fallbackRequest);
    assert.notStrictEqual(firstModule, secondModule);
    assert.strictEqual(first.sandbox.__wearableLazyPendingModules, undefined);
    assert.strictEqual(second.sandbox.__wearableLazyPendingModules, undefined);
    assert.deepStrictEqual(first.lazyLoads, [fallbackRequest]);
    assert.deepStrictEqual(second.lazyLoads, [fallbackRequest]);
  });

  check('manifest rejects mismatched, duplicate or escaping install paths', () => {
    const legacyCompose = [
      ['ComposeListItem', 'compositelistitem'],
      ['ComposeListItemV2', 'compositelistitemv2'],
      ['ComposeTitleBar', 'compositetitlebar'],
      ['ComposeTitleBarV2', 'compositetitlebarv2']
    ];
    for (const [name, legacyName] of legacyCompose) {
      assert.throws(() => createManifestPlan([{
        path: `//interface/sdk-js/api/@ohos.arkui.advanced.${name}.d.ets`,
        output: `arkui/advanced/${legacyName}`
      }]), new RegExp(`${name}.*${legacyName}`));
    }
    const chip = {
      path: '//interface/sdk-js/api/@ohos.arkui.advanced.Chip.d.ets',
      output: 'arkui/advanced/chip'
    };
    assert.throws(() => createManifestPlan([{ path: chip.path }]), /Missing output/);
    assert.throws(() => createManifestPlan([chip, chip]), /[Dd]uplicate/);
    assert.throws(() => createManifestPlan([chip, {
      path: '//interface/sdk-js/api/@ohos.arkui.advanced.ChipV2.d.ets',
      output: 'arkui/advanced/chip'
    }]), /[Dd]uplicate|[Aa]lready/);
    assert.throws(() => createManifestPlan([{ ...chip, output: 'elsewhere/chip' }]),
      /Chip.*arkui\/advanced\/chip/);
    const invalidOutputs = [
      '../chip', '/tmp/chip', 'arkui/../advanced/chip', 'arkui/./advanced/chip',
      'arkui//advanced/chip', 'arkui/advanced/chip/'
    ];
    for (const output of invalidOutputs) {
      assert.throws(() => createManifestPlan([{ ...chip, output }]), /Chip/);
    }
    for (const output of [1, {}, ['chip']]) {
      assert.throws(() => createManifestPlan([{ ...chip, output }]), /Chip.*expected a string/);
    }
  });

  check('callbacks, builders and UI remain inert while declared returns stay usable', () => {
    const { sandbox, warnings } = createLazyRuntime(lazyArtifacts);
    const tree = sandbox.requireNapi('arkui.advanced.TreeView');
    let callbackCount = 0;
    const listener = tree.TreeListenerManager.getInstance().getTreeListener();
    listener.on(tree.TreeListenType.NODE_CLICK, () => { callbackCount++; });
    listener.once(tree.TreeListenType.NODE_CLICK, () => { callbackCount++; });
    listener.off(tree.TreeListenType.NODE_CLICK);
    assert.strictEqual(callbackCount, 0);
    assert(tree.TreeListenerManager.getInstance().getTreeListener() instanceof tree.TreeListener);
    const controller = new tree.TreeController();
    assert.strictEqual(controller.addNode(), controller);
    const view = new tree.TreeView(null, {});
    view.initialRender();
    assert.strictEqual(callbackCount, 0);
    assert.strictEqual(view.nativeViewPartialUpdate, undefined);
    const segment = sandbox.requireNapi('arkui.advanced.SegmentButton');
    const option = segment.SegmentButtonOptions.tab({ buttons: [] });
    assert(option instanceof segment.SegmentButtonOptions);
    const chip = sandbox.requireNapi('arkui.advanced.ChipV2');
    const icon = new chip.ChipV2PrefixImageIcon({ src: 'icon', size: { width: 10, height: 10 } });
    assert.strictEqual(icon.src, 'icon');
    assert.strictEqual(icon.size.width, 10);
    assert.strictEqual(typeof icon.modifier, 'object');
    assert(warnings.some(message => message === '[UnsupportedOnWearable] TreeListener.on is not supported on Wearable devices'));
  }, ['TreeView', 'SegmentButton', 'ChipV2']);

  check('fixed logs exclude sensitive inputs and repeated calls stay lazy', () => {
    const runtime = createLazyRuntime(lazyArtifacts);
    const marker = 'wearable-sensitive-account-token-20260829410708';
    const segment = runtime.sandbox.requireNapi('arkui.advanced.SegmentButtonV2');
    for (let index = 0; index < 100; index++) {
      const view = new segment.TabSegmentButtonV2(null, { accessibilityText: marker });
      view.initialRender();
      assert.strictEqual(runtime.sandbox.requireNapi('arkui.advanced.SegmentButtonV2'), segment);
    }
    assert.deepStrictEqual(runtime.lazyLoads, ['arkui.advanced.SegmentButtonV2']);
    for (const message of [...runtime.warnings, ...runtime.infos]) {
      assert(!message.includes(marker), 'sensitive input must not be logged');
    }
  }, ['SegmentButtonV2']);

  check('out-of-scope declarations use the same generic adapters', verifyOutOfScopeGenericity);

  check('dynamic fallback keeps sibling modules and supports strict retries', verifyBestEffortModules);
  check('SDK additions, overloads, removals and invalid exports are handled', verifySdkChanges);
  check('manifest variants, values and aliases follow SDK edits', verifyModuleEvolution);
  check('global SDK changes leave only CalendarPickerDialog.show in scope', verifyDialogScope);
  check('only selected SDK declarations block dynamic generation', verifyScopedDiagnostics);
  check('invalid global declarations fail with actionable errors', verifyInvalidGlobal);

  check('frontend scope preserves original indices and rejects invalid filters', () => {
    const base = { path: '//interface/sdk-js/api/@internal/component/ets/folder_stack.d.ts' };
    for (const frontend of [[], 'dynamic', ['dynamic', 'dynamic'], ['unknown'], null]) {
      assert.throws(() => createManifestPlan([{ ...base, frontend }]), /frontend/);
    }
    const config = path.join(tempRoot, 'frontend.json');
    fs.writeFileSync(config, JSON.stringify([{ path: base.path.replace('.d.ts', '.d.ats') }]));
    assert.strictEqual(generator.loadComponentManifest(config, sourceRoot)[0].component, 'FolderStack');
    fs.writeFileSync(config, JSON.stringify([
      { path: 'missing.d.ts', frontend: ['static'] },
      { ...base, frontend: ['dynamic'] },
      { path: '//interface/sdk-js/api/@internal/component/ets/calendar_picker.d.ts',
        frontend: ['static', 'dynamic'], dialog: 'CalendarPickerDialog' }
    ]));
    const scoped = generator.loadComponentManifest(config, sourceRoot);
    assert.deepStrictEqual(scoped.map(spec => spec.artifact.index), [1, 2]);
    const content = generator.generateMockBundle(scoped, sourceRoot, path.join(tempRoot, 'frontend.js'));
    assert(content.includes('class JSFolderStack'));
    assert(content.includes('class JSCalendarPickerDialog'));
  });

  check('manifest additions, reorder and removal update lazy and NAPI outputs', () => {
    const dir = path.join(tempRoot, 'resize');
    const output = path.join(dir, 'bootstrap.js');
    const config = path.join(tempRoot, 'resize.json');
    const base = { path: '//interface/sdk-js/api/@internal/component/ets/folder_stack.d.ts' };
    const moduleEntry = name => ({
      path: `//interface/sdk-js/api/@ohos.arkui.advanced.${name}.d.ets`,
      output: `arkui/advanced/${name.toLowerCase()}`
    });
    const chip = moduleEntry('Chip');
    const arc = moduleEntry('ArcButton');
    const generate = entries => {
      fs.writeFileSync(config, JSON.stringify(entries));
      const plan = generator.loadComponentManifest(config, sourceRoot);
      const result = generator.generateMockArtifacts(plan, sourceRoot, output);
      const indices = entries.flatMap((entry, index) => dynamic(entry) && entry.output ? [index] : []);
      assert.deepStrictEqual(result.payloads.map(item => item.index), indices);
      assert.deepStrictEqual(fs.readdirSync(path.join(dir, 'wearable_mock/js')).sort(), indices.map(i => `${i}.js`));
      const index = fs.readFileSync(path.join(dir, 'napi/index.js'), 'utf8');
      for (const entry of [chip, arc]) {
        const name = path.basename(entry.path, '.d.ets').split('.').pop();
        const file = path.join(dir, 'napi', `ohos_arkui_advanced_${name}.js`);
        assert.strictEqual(fs.existsSync(file), entries.includes(entry));
        assert.strictEqual(index.includes(`case "arkui.advanced.${name}"`), entries.includes(entry));
        if (entries.includes(entry)) {
          assert.strictEqual(fs.readFileSync(file, 'utf8'),
            fs.readFileSync(path.join(dir, 'wearable_mock/js', `${entries.indexOf(entry)}.js`), 'utf8'));
        }
      }
    };
    generate([base, chip]);
    generate([arc, base, chip]);
    generate([base, arc]);
    generate([base]);
    const missing = { ...moduleEntry('Missing'), frontend: ['static'] };
    generate([missing, { ...base, frontend: ['static'] }, chip]);
    generate([missing]);
    assert(!fs.readFileSync(output, 'utf8').includes('JSFolderStack'));
  });

  check('failed generation removes stale outputs instead of publishing partial files', () => {
    const output = path.join(tempRoot, 'atomic-output.js');
    generator.generateMockArtifacts(specs, sourceRoot, output);
    const existingFiles = [output, path.join(tempRoot, 'napi/index.js')];
    for (const payload of generator.generateMockArtifacts(specs, sourceRoot, output).payloads) {
      existingFiles.push(path.join(tempRoot, payload.jsPath));
      existingFiles.push(path.join(tempRoot, `napi/ohos_${payload.requestName.replace(/\./g, '_')}.js`));
    }
    const invalidSpecs = specs.length ? [...specs] : [{ kind: 'global', component: 'Missing', options: {} }];
    invalidSpecs[invalidSpecs.length - 1] = {
      ...invalidSpecs[invalidSpecs.length - 1],
      path: path.join(tempRoot, 'missing-declaration.d.ets')
    };
    const unrelatedNapi = path.join(tempRoot, 'napi', 'unrelated.js');
    fs.writeFileSync(unrelatedNapi, 'keep this file');
    assert.throws(() => generator.generateMockArtifacts(invalidSpecs, sourceRoot, output), /missing-declaration/);
    existingFiles.forEach(file => assert(!fs.existsSync(file), `stale output remains: ${file}`));
    assert.strictEqual(fs.readFileSync(unrelatedNapi, 'utf8'), 'keep this file');
  });
} finally {
  fs.rmSync(tempRoot, { recursive: true, force: true });
}

console.log(`# ${passed} checks passed, ${skipped} skipped`);
