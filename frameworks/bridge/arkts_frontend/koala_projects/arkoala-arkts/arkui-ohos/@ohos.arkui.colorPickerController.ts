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

import { BusinessError } from '@ohos.base';
import { KInt, KLong, KDouble, KBoolean } from '@koalaui/interop';
import { int64to32, int64 } from '@koalaui/common';
import { ArkUIAniModule } from 'arkui.ani';

// Sentinel passed to the native side for an optional coordinate the caller
// did not provide: the native side resolves it to the default initial
// position, the center of the default screen with the fixed 100 fallback
// when the display is unreachable.
const PICK_POSITION_UNSET: KInt = -2147483648;

const ALPHA_SHIFT = 24;
const RED_SHIFT = 16;
const GREEN_SHIFT = 8;
const COLOR_CHANNEL_MASK = 0xFF;

export namespace colorPickerController {
    export interface Color {
        alpha: number;
        red: number;
        green: number;
        blue: number;
    }

    export interface PickedColorInfo {
        color: Color;
        colorSpace: number;
        timestamp: int64;
        brightness?: number;
    }

    export function pickForResult(x?: int, y?: int, showValue?: boolean): Promise<PickedColorInfo> {
        let positionX: KInt = PICK_POSITION_UNSET;
        let positionY: KInt = PICK_POSITION_UNSET;
        let showValueTag: KBoolean = 0;
        if (x !== undefined) {
            positionX = x;
        }
        if (y !== undefined) {
            positionY = y;
        }
        if (showValue !== undefined) {
            showValueTag = showValue ? 1 : 0;
        }
        return new Promise<PickedColorInfo>((resolve, reject) => {
            ArkUIAniModule._ColorPickerController_pickForResult(positionX, positionY, showValueTag,
                (colorValue: KLong, colorSpace: KInt, timestamp: KLong, brightness: KDouble): void => {
                    const info: PickedColorInfo = {
                        color: {
                            alpha: int64to32((colorValue >> ALPHA_SHIFT) & COLOR_CHANNEL_MASK),
                            red: int64to32((colorValue >> RED_SHIFT) & COLOR_CHANNEL_MASK),
                            green: int64to32((colorValue >> GREEN_SHIFT) & COLOR_CHANNEL_MASK),
                            blue: int64to32(colorValue & COLOR_CHANNEL_MASK)
                        },
                        colorSpace: colorSpace,
                        timestamp: timestamp,
                        brightness: brightness
                    };
                    resolve(info);
                },
                (errCode: KInt, message: string): void => {
                    reject(new BusinessError(errCode, message));
                });
        });
    }
}
export default colorPickerController;
