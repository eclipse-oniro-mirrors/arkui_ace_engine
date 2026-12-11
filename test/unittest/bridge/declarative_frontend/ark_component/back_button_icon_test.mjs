/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/**
 * @test Verifies materialColor options support of backButtonIcon:
 *       the options argument must be carried by ArkNavBackButton and
 *       forwarded as the 4th argument of the native setBackButtonIcon call.
 */
import test from 'node:test';
import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { fileURLToPath } from 'node:url';
import path from 'node:path';
import vm from 'node:vm';

const ARK_COMPONENT_JS = path.join(path.dirname(fileURLToPath(import.meta.url)),
    '..', '..', '..', '..', '..',
    'frameworks', 'bridge', 'declarative_frontend', 'ark_component', 'src', 'arkComponent.js');

function loadArkComponent() {
    const nativeCalls = [];
    const sandbox = {
        Symbol,
        console,
        getUINativeModule: () => ({
            navigation: {
                setBackButtonIcon: (...args) => nativeCalls.push({ module: 'navigation', args }),
                resetBackButtonIcon: () => nativeCalls.push({ module: 'navigation', reset: true }),
            },
            navDestination: {
                setBackButtonIcon: (...args) => nativeCalls.push({ module: 'navDestination', args }),
                resetBackButtonIcon: () => nativeCalls.push({ module: 'navDestination', reset: true }),
            },
        }),
        isNull: (v) => v === null || v === undefined,
        isUndefined: (v) => v === undefined,
        isObject: (v) => typeof v === 'object' && v !== null,
        isBaseOrResourceEqual: (a, b) => a === b,
        modifierWithKey: (modifiers, identity, modifierClass, value) => {
            modifiers.set(identity, new modifierClass(value));
        },
        ArkComponent: class {
            constructor() { this._modifiersWithKeys = new Map(); }
        },
        ModifierWithKey: class {
            constructor(value) { this.value = value; }
        },
        DotIndicator: class {},
        DigitIndicator: class {},
    };
    sandbox.globalThis = sandbox;
    vm.createContext(sandbox);
    const source = readFileSync(ARK_COMPONENT_JS, 'utf-8') + `
;globalThis.__test = {
    ArkNavBackButton,
    BackButtonIconModifier,
    NavDestinationBackButtonIconModifier,
    ArkNavigationComponent,
    ArkNavDestinationComponent,
};`;
    vm.runInContext(source, sandbox, { filename: 'arkComponent.js' });
    return { classes: sandbox.__test, nativeCalls };
}

test('ArkNavBackButton initializes options to undefined and compares it in isEqual', () => {
    const { ArkNavBackButton } = loadArkComponent().classes;
    const button = new ArkNavBackButton();
    assert.equal(button.options, undefined);

    const a = new ArkNavBackButton();
    const b = new ArkNavBackButton();
    assert.equal(a.isEqual(b), true);
    a.options = { materialColor: '#FF0000' };
    assert.equal(a.isEqual(b), false);
    b.options = a.options;
    assert.equal(a.isEqual(b), true);
    b.options = { materialColor: '#FF0000' };
    assert.equal(a.isEqual(b), false);
});

test('backButtonIcon stores options in the modifier value', () => {
    const { ArkNavigationComponent, ArkNavDestinationComponent,
        BackButtonIconModifier, NavDestinationBackButtonIconModifier } = loadArkComponent().classes;
    const options = { materialColor: '#123456' };

    const nav = new ArkNavigationComponent();
    nav.backButtonIcon('icon.png', 'back', options);
    assert.strictEqual(nav._modifiersWithKeys.get(BackButtonIconModifier.identity).value.options, options);

    const dest = new ArkNavDestinationComponent();
    dest.backButtonIcon('icon.png', 'back', options);
    assert.strictEqual(
        dest._modifiersWithKeys.get(NavDestinationBackButtonIconModifier.identity).value.options, options);
});

test('backButtonIcon leaves options undefined when not provided', () => {
    const { ArkNavigationComponent, BackButtonIconModifier } = loadArkComponent().classes;
    const nav = new ArkNavigationComponent();
    nav.backButtonIcon('icon.png', 'back');
    assert.equal(nav._modifiersWithKeys.get(BackButtonIconModifier.identity).value.options, undefined);
});

test('applyPeer forwards icon, text and options to native setBackButtonIcon', () => {
    const { classes, nativeCalls } = loadArkComponent();
    const options = { materialColor: '#00FF00' };

    new classes.BackButtonIconModifier({ icon: 'i.png', text: 't', options }).applyPeer(42, false);
    const navCall = nativeCalls.find((c) => c.module === 'navigation' && !c.reset);
    assert.deepEqual(navCall.args, [42, 'i.png', 't', options]);

    new classes.NavDestinationBackButtonIconModifier({ icon: 'i.png', text: 't', options }).applyPeer(43, false);
    const destCall = nativeCalls.find((c) => c.module === 'navDestination' && !c.reset);
    assert.deepEqual(destCall.args, [43, 'i.png', 't', options]);
});
