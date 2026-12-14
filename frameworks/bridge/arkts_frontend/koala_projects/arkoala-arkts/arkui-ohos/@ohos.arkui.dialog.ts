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

import { ResourceColor, Offset, Dimension, EdgeStyles, EdgeColors, EdgeWidths,
    BorderRadiuses, ColorFilter } from 'arkui/framework';
import { BlurStyle, ShadowOptions, ShadowStyle, HoverModeAreaType, Rectangle, TransitionEffect, KeyboardAvoidMode,
    DismissReason, BackgroundBlurStyleOptions, BackgroundEffectOptions, DistortionMode, EdgeLightMode } from 'arkui/framework';
import { BorderStyle, DialogDisplayMode } from 'arkui/framework';
import { LocalizedEdgeColors, LocalizedEdgeWidths, LocalizedBorderRadiuses } from 'arkui/component/units';
import { WordBreak, DialogButtonStyle } from 'arkui/component/enums';
import { LevelMode, ImmersiveMode, LevelOrder } from '@ohos/promptAction';
import { Callback } from '@ohos.base';
import { KPointer } from '@koalaui/interop';
import { Resource } from 'global.resource';
import { LengthMetrics } from 'arkui/Graphics';
import { int32 } from '@koalaui/compat';
import { default as uiMaterial } from '@ohos.arkui.uiMaterial';

export enum HandednessFollowMode {
    NONE = 0,
    FOLLOW_ANCHOR = 1,
    FOLLOW_GRIP_HAND = 2,
}

export enum DialogBaseAlignment {
    TOP = 0,
    CENTER = 1,
    BOTTOM = 2,
    DEFAULT = 3,
    TOP_START = 4,
    TOP_END = 5,
    CENTER_START = 6,
    CENTER_END = 7,
    BOTTOM_START = 8,
    BOTTOM_END = 9
}

export enum DialogButtonOrientation {
    AUTO = 0,
    HORIZONTAL = 1,
    VERTICAL = 2
}

export enum DialogState {
    UNINITIALIZED = 0,
    INITIALIZED = 1,
    APPEARING = 2,
    APPEARED = 3,
    DISAPPEARING = 4,
    DISAPPEARED = 5
}

export interface DialogResult {
    dialogId: int32;
}

export interface DialogDismissal {
    dismiss: (() => void);
    reason: DismissReason;
}

export declare class DialogBaseController {
    constructor();
    close(): void;
    getState(): DialogState;
}

declare namespace dialog {
    export interface DialogTextStyleOptions {
        wordBreak?: WordBreak;
    }

    export interface DialogButton {
        value: string | Resource;
        fontColor?: ResourceColor;
        backgroundColor?: ResourceColor;
        enabled?: boolean;
        defaultFocus?: boolean;
        primary?: boolean;
        style?: DialogButtonStyle;
        action: (() => void);
    }

    export interface DialogSheet {
        title: string | Resource;
        icon?: string | Resource;
        action: (() => void);
    }

    export interface DialogBaseOptions {
        controller?: DialogBaseController;
        width?: Dimension;
        height?: Dimension;
        backgroundColor?: ResourceColor;
        backgroundBlurStyle?: BlurStyle;
        backgroundBlurStyleOptions?: BackgroundBlurStyleOptions;
        backgroundEffect?: BackgroundEffectOptions;
        borderRadius?: Dimension | BorderRadiuses | LocalizedBorderRadiuses;
        borderWidth?: Dimension | EdgeWidths | LocalizedEdgeWidths;
        borderColor?: ResourceColor | EdgeColors | LocalizedEdgeColors;
        borderStyle?: BorderStyle | EdgeStyles;
        shadow?: ShadowOptions | ShadowStyle;
        alignment?: DialogBaseAlignment;
        offset?: Offset;
        maskRect?: Rectangle;
        maskColor?: ResourceColor;
        isModal?: boolean;
        showInSubWindow?: boolean;
        displayModeInSubWindow?: DialogDisplayMode;
        autoCancel?: boolean;
        focusable?: boolean;
        dialogTransition?: TransitionEffect;
        maskTransition?: TransitionEffect;
        keyboardAvoidMode?: KeyboardAvoidMode;
        keyboardAvoidDistance?: LengthMetrics;
        onWillAppear?: (() => void);
        onDidAppear?: (() => void);
        onWillDisappear?: (() => void);
        onDidDisappear?: (() => void);
        onWillDismiss?: Callback<DialogDismissal>;
        enableHoverMode?: boolean;
        hoverModeArea?: HoverModeAreaType;
        levelMode?: LevelMode;
        levelUniqueId?: int32;
        immersiveMode?: ImmersiveMode;
        levelOrder?: LevelOrder;
        systemMaterial?: uiMaterial.Material;
        distortionMode?: DistortionMode;
        edgeLightMode?: EdgeLightMode;
        adaptToHandedness?: HandednessFollowMode;
        colorFilterEffect?: ColorFilter;
    }

    export interface DialogBaseOptionsInternal {
        dialogTransition?: KPointer;
        maskTransition?: KPointer;
        levelOrder?: number;
        systemMaterial?: KPointer;
        colorFilterEffect?: KPointer;
    }

    export interface DialogMessage extends DialogTextStyleOptions {
        content: string | Resource;
    }

    export interface DialogStyleOptions extends DialogBaseOptions {
        title?: string | Resource;
        subtitle?: string | Resource;
        message?: DialogMessage;
        buttons?: Array<DialogButton>;
        buttonDirection?: DialogButtonOrientation;
        sheets?: Array<DialogSheet>;
        gridCount?: int32;
    }

    export interface DialogCustomOptions extends DialogBaseOptions {
        customStyle?: boolean;
    }

    export interface DialogBuilderOptions {
        builder?: KPointer;
        destroyFunc?: ((ptr: KPointer) => void);
        builderWithId?: ((dialogId: int32) => KPointer);
    }

    export function presentDialog(options?: DialogStyleOptions, optionsInternal?: DialogBaseOptionsInternal):
        Promise<DialogResult>;

    export function presentCustomDialog1(content: KPointer, options?: DialogCustomOptions,
        optionsInternal?: DialogBaseOptionsInternal): Promise<DialogResult>;

    export function presentCustomDialog(builderOptions: DialogBuilderOptions, options?: DialogCustomOptions,
        optionsInternal?: DialogBaseOptionsInternal): Promise<DialogResult>;

    export function updateCustomDialog(content: KPointer, options?: DialogBaseOptions): Promise<void>;

    export function dismissDialog1(content: KPointer): Promise<void>;

    export function dismissDialog(dialogId: int32): Promise<void>;
}

export default dialog;
