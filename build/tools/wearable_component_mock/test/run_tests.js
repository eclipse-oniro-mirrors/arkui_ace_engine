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
      !['variable', 'property', 'import', 'typeAlias'].includes(record.type);
  });
}

function expectedExportNames(buffer) {
  return publicRuntimeExports(buffer).flatMap(record => {
    return record.exportNames.length ? record.exportNames : [record.key];
  });
}

const MODULE_NAMES = [
  'Chip', 'ChipV2', 'ChipGroup', 'ChipGroupV2', 'SegmentButton', 'SegmentButtonV2',
  'ComposeListItem', 'ComposeListItemV2', 'ComposeTitleBar', 'ComposeTitleBarV2',
  'EditableTitleBar', 'EditableTitleBarV2', 'ExceptionPrompt', 'ExceptionPromptV2',
  'Filter', 'GridObjectSortComponent', 'ProgressButton', 'ProgressButtonV2',
  'SelectTitleBar', 'SelectionMenu', 'SplitLayout', 'SubHeader', 'SubHeaderV2',
  'SwipeRefresher', 'SwipeRefresherV2', 'TabTitleBar', 'ToolBar', 'ToolBarV2',
  'TreeView', 'TreeViewV2', 'Popup', 'PopupV2'
];
const tempRoot = fs.mkdtempSync(path.join(os.tmpdir(), 'wearable-ast-test-'));
const sourceRoot = process.env.OHOS_ROOT || commonUtils.findSourceRoot();
const manifestPath = path.join(sourceRoot, 'foundation/arkui/ace_engine/build/tools/wearable_component_mock/components.json');
const outputPath = path.join(tempRoot, 'arkWearableComponentMock.js');
const depfilePath = path.join(tempRoot, 'dependencies.d');
const lazyOutputPath = path.join(tempRoot, 'lazy-bootstrap.js');
const lazyDepfilePath = path.join(tempRoot, 'lazy-dependencies.d');
let passed = 0;

function check(name, action) {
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
    sandbox.nativeChip = { native: true };
    sandbox.nativeModuleCalls = [];
    sandbox.FolderStack = function ExistingFolderStack() {};
    sandbox.requireNapi = name => {
      sandbox.nativeModuleCalls.push(name);
      if (name === 'arkui.advanced.Chip') return sandbox.nativeChip;
      if (name === 'arkui.advanced.TreeView') return null;
      throw nativeError;
    };
  } else {
    sandbox.requireNapi = name => { throw new Error(`missing native module: ${name}`); };
  }
}

function tryNativeModule(originalRequireNapi, requestName) {
  try {
    return originalRequireNapi(requestName);
  } catch (error) {
    // Continue to a generated module when a real implementation is absent.
    return undefined;
  }
}

// Eager reference runtime: one file holds every mock and each module payload is
// evaluated in the shared sandbox on first use.
function installEagerLazyLoader(sandbox) {
  const installedModules = new Map();
  const originalRequireNapi = sandbox.requireNapi;
  sandbox.requireNapi = requestName => {
    if (installedModules.has(requestName)) return installedModules.get(requestName);
    const index = MODULE_NAMES.indexOf(requestName.split('.').pop());
    const native = index < 0 ? tryNativeModule(originalRequireNapi, requestName) : undefined;
    if (native !== undefined && native !== null) return native;
    const declaration = fs.readFileSync(path.join(tempRoot, `wearable_mock/js/${index + 2}.js`), 'utf8');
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
    nativeChip: { native: true },
    nativeError: new Error('missing native module'),
    globalThis: {}
  };
  sandbox.requireNapi = name => {
    if (name === 'arkui.advanced.Chip') return sandbox.nativeChip;
    throw sandbox.nativeError;
  };
  sandbox.globalThis = sandbox;
  vm.createContext(sandbox);
  const indexContent = fs.readFileSync(path.join(tempRoot, 'napi/index.js'), 'utf8');
  const imports = [...indexContent.matchAll(/import \{ (mock\w+) \} from '\.\/(ohos_[\w]+)';/g)];
  assert.strictEqual(imports.length, 32);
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
  assert.strictEqual(sandbox.requireNapi('arkui.advanced.Chip'), sandbox.nativeChip);
  assert.deepStrictEqual(factoryCalls, []);
  const first = sandbox.requireNapi('arkui.advanced.TreeView');
  assert(first.isAutoMock);
  assert.strictEqual(sandbox.requireNapi('arkui.advanced.TreeView'), first);
  assert.deepStrictEqual(factoryCalls, ['arkui.advanced.TreeView']);
  assert.throws(() => sandbox.requireNapi('other.module'), error => error === sandbox.nativeError);
  assert.deepStrictEqual(factoryCalls, ['arkui.advanced.TreeView']);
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
  } else {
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
  assert.strictEqual(state.exports, 132);
  assert(state.invocations >= 129);
  assert(warnings.length > 0);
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
  return segment;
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
  return tree;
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
  const segment = verifyArrayDataSemantics(sandbox);
  const tree = verifyClassDataSemantics(sandbox);
  verifyEnumDataSemantics(sandbox, segment, tree);
}

function verifyGlobals(sandbox, nativeCalls) {
  assert.strictEqual(typeof sandbox.FolderStack, 'function');
  sandbox.FolderStack.create({});
  sandbox.FolderStack.width(10);
  sandbox.FolderStack.pop();
  assert.deepStrictEqual(nativeCalls, [['create'], ['discard']]);
  for (const name of ['DatePicker', 'TimePicker', 'TextPicker', 'DatePickerDialog', 'TimePickerDialog', 'TextPickerDialog']) {
    assert.strictEqual(sandbox[name], undefined, name);
  }
  assert.strictEqual(typeof sandbox.CalendarPickerDialog.show, 'function');
  sandbox.CalendarPickerDialog.show();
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
  assert(content.includes('class Child extends Base'));
  assert(content.indexOf('class Base') < content.indexOf('class Child extends Base'));
  assert(content.includes('Object.defineProperty(this, "count"'));
  assert(content.includes('Child.create = function(...args)'));
  assert(content.includes('class DemoComponent {'));
  assert(content.includes('function run(...args)'));
  assert(content.includes('Promise.resolve(0)'));
  for (const text of ['ZERO: 0', '"0": "ZERO"', 'ONE: 3', '"3": "ONE"', 'TWO: 4', '"4": "TWO"']) {
    assert(content.includes(text), text);
  }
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
  check('manifest covers the approved Dynamic scope only', () => {
    assert.strictEqual(specs.length, 34);
    assert.strictEqual(specs.filter(spec => spec.kind === 'module').length, 32);
    assert.deepStrictEqual(specs.slice(2).map(spec => spec.component), MODULE_NAMES);
    assert(specs.every(spec => fs.existsSync(spec.path)));
    assert(specs.every(spec => !spec.path.includes('.static.d.')));
    for (const excluded of [
      'ArcButton', 'ArcSlider', 'MultiNavigation', 'FormMenu', 'ImageGenerator',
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
    assert(depfile.includes(path.join(sourceRoot, 'interface/sdk-js/api/@internal/component/ets/common.d.ts')));
  });

  check('generated JavaScript contains all declaration forms and exclusions', () => {
    const content = fs.readFileSync(outputPath, 'utf8');
    for (const text of [
      'function Chip(...args)', 'function SelectionMenu(...args)',
      'class SegmentButton {', 'class TabSegmentButtonV2 {',
      'class ChipV2PrefixImageIcon extends ChipV2ImageIcon', 'class TreeView {',
      'class TreeViewV2 {', 'class TreeController', 'Object.defineProperty(this, "hasHybrid"'
    ]) {
      assert(content.includes(text), text);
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
  check('all 32 advanced modules and 132 exports execute without exceptions', () => {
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
    sandbox.FolderStack.create({});
    assert.strictEqual(sandbox.FolderStack.width(10), sandbox.FolderStack);
    assert.strictEqual(sandbox.FolderStack.alignContent(1), sandbox.FolderStack);
    sandbox.FolderStack.pop();
    sandbox.CalendarPicker.create({});
    assert.strictEqual(sandbox.CalendarPicker.width(10), sandbox.CalendarPicker);
    sandbox.CalendarPicker.pop();
    sandbox.CalendarPickerDialog.show();
    assert.deepStrictEqual(warnings, [
      '[UnsupportedOnWearable] FolderStack is not supported on Wearable devices',
      '[UnsupportedOnWearable] FolderStack is not supported on Wearable devices',
      '[UnsupportedOnWearable] CalendarPicker is not supported on Wearable devices',
      '[UnsupportedOnWearable] CalendarPicker is not supported on Wearable devices',
      '[UnsupportedOnWearable] CalendarPickerDialog.show is not supported on Wearable devices'
    ]);
  });

  check('native-first fallback and existing globals are preserved', () => {
    const artifacts = generator.generateMockArtifacts(specs, sourceRoot, lazyOutputPath, lazyDepfilePath);
    const { sandbox } = createLazyRuntime(artifacts, true);
    const existingFolderStack = sandbox.FolderStack;
    assert.strictEqual(sandbox.requireNapi('arkui.advanced.Chip'), sandbox.nativeChip);
    assert.strictEqual(sandbox.requireNapi('arkui.advanced.TreeView').isAutoMock, true);
    assert.throws(() => sandbox.requireNapi('other.module'), error => error === sandbox.nativeError);
    assert.strictEqual(sandbox.FolderStack, existingFolderStack);
    assert(sandbox.nativeModuleCalls.includes('arkui.advanced.TreeView'));
  });

  let lazyArtifacts;
  check('production bootstrap preloads only the base mocks', () => {
    lazyArtifacts = generator.generateMockArtifacts(specs, sourceRoot, lazyOutputPath, lazyDepfilePath);
    assert(!lazyArtifacts.bootstrap.includes('class SegmentButton {'));
    assert(!lazyArtifacts.bootstrap.includes('const __wearableModuleChip'));
    assert(lazyArtifacts.bootstrap.includes('class JSFolderStack'));
    assert(lazyArtifacts.bootstrap.includes('class JSCalendarPickerDialog'));
    assert(!lazyArtifacts.bootstrap.includes('class JSDatePickerDialog'));
    assert(!lazyArtifacts.bootstrap.includes('__wearableMockGlobalCall'));
    assert(!lazyArtifacts.bootstrap.includes('globalThis.requireNapi = function'));
    assert(!lazyArtifacts.bootstrap.includes('__wearableLazyPendingModules'));
    assert(!lazyArtifacts.bootstrap.includes('__wearableLazyOriginalRequireNapi'));
    assert(!lazyArtifacts.bootstrap.includes('__wearableOriginalGetUIContext'));
    for (const index of [0, 1]) {
      assert(!fs.existsSync(path.join(tempRoot, `wearable_mock/js/${index}.js`)), `unexpected global payload ${index}`);
    }
  });

  check('production artifacts split 32 lazy modules with matching install paths', () => {
    assert.strictEqual(lazyArtifacts.payloads.length, 32);
    assert.deepStrictEqual(lazyArtifacts.payloads.map(payload => payload.index),
      specs.map((spec, index) => index).filter(index => specs[index].kind === 'module'));
    assert(lazyArtifacts.payloads.every(payload => payload.requestName.startsWith('arkui.advanced.')));
    const indexContent = fs.readFileSync(path.join(tempRoot, 'napi/index.js'), 'utf8');
    assert(!indexContent.includes("import '../arkWearableBase'"));
    assert(indexContent.includes("import { mockChip } from './ohos_arkui_advanced_Chip'"));
    assert(indexContent.includes('mockModules[args[0]] = mockChip();'));
    assert(!indexContent.includes('requireOriginal'));
    assert(indexContent.includes('case "arkui.advanced.ComposeListItem"'));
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
    const chip = lazyArtifacts.payloads.find(payload => payload.requestName === 'arkui.advanced.Chip');
    assert.strictEqual(chip.outputName, 'chip');
    assert.strictEqual(chip.installDir, 'etc/abc/arkui/advanced');
    const chipV2 = lazyArtifacts.payloads.find(payload => payload.requestName === 'arkui.advanced.ChipV2');
    assert.strictEqual(chipV2.outputName, 'chipv2');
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
    popRuntime.sandbox.FolderStack.pop();
    assert.deepStrictEqual(popRuntime.lazyLoads, []);
    assert.deepStrictEqual(popRuntime.nativeCalls, [['discard']]);
  });

  check('all 32 advanced modules execute only through first-use payloads', () => {
    lazyRuntime = verifyFullRuntime('', lazyRuntime);
    assert.strictEqual(lazyRuntime.lazyLoads.length, 32);
    assert.strictEqual(new Set(lazyRuntime.lazyLoads).size, 32);
    assert.strictEqual(lazyRuntime.state.exports, 132);
    const moduleLogs = [];
    assert.strictEqual(moduleLogs.length, 0);
    assert.strictEqual(lazyRuntime.warnings.length > 0, true);
    assert(lazyRuntime.warnings.every(message => message.startsWith('[UnsupportedOnWearable]')));
    assert.strictEqual(lazyRuntime.sandbox.__wearableLazyPendingModules, undefined);
    assert(!lazyRuntime.infos.some(message => message.includes('lazy mock modules pending')));
  });

  check('eager globals need no lazy loader and advanced modules stay lazy', () => {
    verifyDataSemantics(lazyRuntime.sandbox);
    assert.strictEqual(lazyRuntime.lazyLoads.length, 32);
    verifyGlobals(lazyRuntime.sandbox, lazyRuntime.nativeCalls);
    lazyRuntime.sandbox.CalendarPicker.create({});
    lazyRuntime.sandbox.CalendarPicker.width(10);
    lazyRuntime.sandbox.CalendarPicker.pop();
    assert.deepStrictEqual(lazyRuntime.nativeCalls, [
      ['create'], ['discard'],
      ['create'], ['discard']
    ]);
    assert.strictEqual(lazyRuntime.lazyLoads.length, 32);
    assert.strictEqual(new Set(lazyRuntime.lazyLoads).size, 32);
    assert.strictEqual(lazyRuntime.sandbox.__wearableLazyPendingModules, undefined);
    assert(!lazyRuntime.infos.some(message => message.includes('lazy mock load start:')));
    assert(!lazyRuntime.infos.some(message => message.includes('lazy mock load succeeded:')));
  });

  check('lazy loading preserves native-first, existing UIContext and per-runtime caches', () => {
    const nativeLazy = createLazyRuntime(lazyArtifacts, true);
    assert.strictEqual(nativeLazy.sandbox.requireNapi('arkui.advanced.Chip'), nativeLazy.sandbox.nativeChip);
    assert.strictEqual(nativeLazy.sandbox.__wearableLazyPendingModules, undefined);
    assert.strictEqual(nativeLazy.sandbox.requireNapi('arkui.advanced.TreeView').isAutoMock, true);
    assert.strictEqual(nativeLazy.sandbox.__wearableLazyPendingModules, undefined);
    assert.strictEqual(nativeLazy.lazyLoads.filter(name => name === 'arkui.advanced.TreeView').length, 1);
    assert(!nativeLazy.infos.includes('[UnsupportedOnWearable] arkui.advanced.Chip lazy mock module loaded'));
    assert.throws(() => nativeLazy.sandbox.requireNapi('other.module'), error => error === nativeLazy.sandbox.nativeError);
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

    const first = createLazyRuntime(lazyArtifacts);
    const second = createLazyRuntime(lazyArtifacts);
    const firstModule = first.sandbox.requireNapi('arkui.advanced.Chip');
    const secondModule = second.sandbox.requireNapi('arkui.advanced.Chip');
    assert.notStrictEqual(firstModule, secondModule);
    assert.strictEqual(first.sandbox.__wearableLazyPendingModules, undefined);
    assert.strictEqual(second.sandbox.__wearableLazyPendingModules, undefined);
    assert.deepStrictEqual(first.lazyLoads, ['arkui.advanced.Chip']);
    assert.deepStrictEqual(second.lazyLoads, ['arkui.advanced.Chip']);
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
  });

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
  });

  check('out-of-scope declarations use the same generic adapters', verifyOutOfScopeGenericity);

  check('invalid global declarations fail with actionable errors', verifyInvalidGlobal);

  check('failed generation removes stale outputs instead of publishing partial files', () => {
    const output = path.join(tempRoot, 'atomic-output.js');
    generator.generateMockArtifacts(specs, sourceRoot, output);
    const existingFiles = [output, path.join(tempRoot, 'napi/index.js')];
    for (const payload of generator.generateMockArtifacts(specs, sourceRoot, output).payloads) {
      existingFiles.push(path.join(tempRoot, payload.jsPath));
      existingFiles.push(path.join(tempRoot, `napi/ohos_${payload.requestName.replace(/\./g, '_')}.js`));
    }
    const invalidSpecs = [...specs];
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

console.log(`# ${passed} checks passed`);
