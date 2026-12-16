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

import { generateContent } from './generateContent';
import { MockBuffer } from '../types';

export function generateBootstrap(buffers: MockBuffer[], commonBuffer?: MockBuffer): string {
  const lines = generateContent(buffers, commonBuffer);
  // Keep the mock internals out of the global scope: only the globalThis registrations
  // stay visible to the application.
  return ['(() => {', ...lines, '})();', ''].join('\n');
}

export function generateLazyPayload(buffer: MockBuffer): string {
  if (buffer.kind !== 'module') {
    throw new Error(`Lazy payload must be a NAPI module: ${buffer.component}`);
  }
  const lines = generateContent([buffer]);
  return lines.join('\n');
}
