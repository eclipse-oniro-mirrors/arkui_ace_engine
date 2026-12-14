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

import { ResourceColor, Offset, Dimension, EdgeStyles, EdgeColors, EdgeWidths,
    LocalizedEdgeColors, LocalizedEdgeWidths, LocalizedBorderRadiuses, BorderRadiuses, ColorFilter } from 'arkui.component.units';
import { Callback } from '@ohos.base';
import { BlurStyle, ShadowOptions, ShadowStyle, HoverModeAreaType, Rectangle, TransitionEffect, KeyboardAvoidMode,
    DismissReason, BackgroundBlurStyleOptions, BackgroundEffectOptions, DistortionMode, EdgeLightMode } from 'arkui.component.common';
import { WordBreak, DialogButtonStyle, BorderStyle, Alignment, DialogDisplayMode } from 'arkui.component.enums';
import { LevelMode, ImmersiveMode, LevelOrder } from '@ohos.promptAction';
import { Resource } from 'global.resource';
import { LengthMetrics } from 'arkui.Graphics';
import { default as uiMaterial } from '@ohos.arkui.uiMaterial';

/**
 * Indicates how a dialog follows the handedness.
 */
export enum HandednessFollowMode {
    NONE = 0,
    FOLLOW_ANCHOR = 1,
    FOLLOW_GRIP_HAND = 2,
}

/**
 * The alignment of dialog.
 */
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

/**
 * The arrangement of buttons in dialog.
 */
export enum DialogButtonOrientation {
    AUTO = 0,
    HORIZONTAL = 1,
    VERTICAL = 2
}

/**
 * Enum for dialog state.
 */
export enum DialogState {
    UNINITIALIZED = 0,
    INITIALIZED = 1,
    APPEARING = 2,
    APPEARED = 3,
    DISAPPEARING = 4,
    DISAPPEARED = 5
}

export interface DialogResult {
    dialogId: int;
}

class DialogResultInner implements DialogResult {
    dialogId: int = 0;
}

export interface DialogDismissal {
    dismiss: (() => void);
    reason: DismissReason;
}

class DialogDismissalInner implements DialogDismissal {
    nativePtr: long = 0;
    dismiss: (() => void) = (): void => {
        this.dismissInternal();
    };
    constructor(nativePtr: long) {
        if (this.nativePtr == 0) {
            this.nativePtr = nativePtr;
        }
    }

    native dismissInternal(): void;
    reason: DismissReason = DismissReason.PRESS_BACK;
}

export class Cleaner {
    private ptr: long = 0;
    constructor(ptr: long) {
        this.ptr = ptr;
    }
    native clean(): void;
}

export function callback(cleaner: Cleaner): void {
    cleaner.clean();
}

let destroyRegister = new FinalizationRegistry<Cleaner>(callback);
let unregisterToken = new object();

export class DialogBaseController {
    static { loadLibrary('dialog_ani'); }

    private nativePtr: long = 0;
    private cleaner: Cleaner | null = null;

    constructor() {
        if (this.nativePtr == 0) {
            this.nativePtr = this.createPtr();
        }
        this.registerCleaner(this.nativePtr);
    }

    registerCleaner(ptr: long): void {
        this.cleaner = new Cleaner(ptr);
        destroyRegister.register(this, this.cleaner!, unregisterToken);
    }

    unregisterCleaner(): void {
        destroyRegister.unregister(unregisterToken);
    }

    native createPtr(): long;
    native close(): void;
    native getState(): DialogState;
}

export default namespace dialog {
    static { loadLibrary('dialog_ani'); }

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
        levelUniqueId?: int;
        immersiveMode?: ImmersiveMode;
        levelOrder?: LevelOrder;
        systemMaterial?: uiMaterial.Material;
        distortionMode?: DistortionMode;
        edgeLightMode?: EdgeLightMode;
        adaptToHandedness?: HandednessFollowMode;
        colorFilterEffect?: ColorFilter;
    }

    export interface DialogBaseOptionsInternal {
        dialogTransition?: long;
        maskTransition?: long;
        levelOrder?: number;
        systemMaterial?: long;
        colorFilterEffect?: long;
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
        gridCount?: int;
    }

    export interface DialogCustomOptions extends DialogBaseOptions {
        customStyle?: boolean;
    }

    export interface DialogBuilderOptions {
        builder?: long;
        destroyFunc?: ((ptr: long) => void);
        builderWithId?: ((dialogId: int) => long);
    }

    export native function presentDialog(options?: DialogStyleOptions,
        optionsInternal?: DialogBaseOptionsInternal): Promise<DialogResult>;

    export native function presentCustomDialog1(content: long, options?: DialogCustomOptions,
        optionsInternal?: DialogBaseOptionsInternal): Promise<DialogResult>;

    export native function presentCustomDialog(builderOptions: DialogBuilderOptions, options?: DialogCustomOptions,
        optionsInternal?: DialogBaseOptionsInternal): Promise<DialogResult>;

    export native function updateCustomDialog(content: long, options?: DialogBaseOptions): Promise<void>;

    export native function dismissDialog1(content: long): Promise<void>;

    export native function dismissDialog(dialogId: int): Promise<void>;
}
