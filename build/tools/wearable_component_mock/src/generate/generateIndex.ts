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

import { MockBuffer } from '../types';

export function moduleFileName(requestName: string): string {
  return `ohos_${requestName.replace(/\./g, '_')}`;
}

function moduleRequestName(buffer: MockBuffer): string {
  return buffer.artifact?.requestName || buffer.component;
}

function emitIndexImports(modules: MockBuffer[]): string[] {
  return modules.map(buffer => {
    return `import { mock${buffer.component} } from './${moduleFileName(moduleRequestName(buffer))}';`;
  });
}

function emitMockRequireNapiFun(modules: MockBuffer[]): string[] {
  const lines = [
    '',
    'export function mockRequireNapiFun() {',
    '  const originalRequireNapi = globalThis.requireNapi;',
    '  const mockModules = {};',
    '  globalThis.requireNapi = function(...args) {',
    '    let nativeResult;',
    '    let nativeError;',
    "    if (typeof originalRequireNapi === 'function') {",
    '      try {',
    '        nativeResult = originalRequireNapi(...args);',
    '      } catch (error) {',
    '        nativeError = error;',
    '      }',
    '    }',
    '    if (nativeResult !== undefined && nativeResult !== null) {',
    '      return nativeResult;',
    '    }',
    '    if (Object.prototype.hasOwnProperty.call(mockModules, args[0])) {',
    '      return mockModules[args[0]];',
    '    }',
    '    switch (args[0]) {'
  ];
  modules.forEach(buffer => {
    lines.push(
      `      case ${JSON.stringify(moduleRequestName(buffer))}:`,
      `        mockModules[args[0]] = mock${buffer.component}();`,
      '        return mockModules[args[0]];'
    );
  });
  lines.push(
    '    }',
    '    if (nativeError) {',
    '      throw nativeError;',
    '    }',
    '    return nativeResult;',
    '  };',
    '}',
    '',
    'mockRequireNapiFun();',
    ''
  );
  return lines;
}

export function generateIndex(buffers: MockBuffer[]): string[] {
  const modules = buffers.filter(buffer => buffer.kind === 'module');
  if (!modules.length) {
    return [];
  }
  return [...emitIndexImports(modules), ...emitMockRequireNapiFun(modules)];
}
