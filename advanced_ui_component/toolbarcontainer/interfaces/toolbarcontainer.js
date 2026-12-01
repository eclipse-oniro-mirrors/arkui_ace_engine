/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the 'License');
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an 'AS IS' BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

var __decorate = (this && this.__decorate) || function (decorators, target, key, desc) {
    var c = arguments.length,
        r = c < 3 ? target : desc === null ? desc = Object.getOwnPropertyDescriptor(target, key) : desc, d;
    if (typeof Reflect === 'object' && typeof Reflect.decorate === 'function')
        r = Reflect.decorate(decorators, target, key, desc); else
        for (var i = decorators.length - 1; i >= 0; i--)
            if (d = decorators[i])
                r = (c < 3 ? d(r) : c > 3 ? d(target, key, r) : d(target, key)) || r;
    return c > 3 && r && Object.defineProperty(target, key, r), r;
};
if (!('finalizeConstruction' in ViewPU.prototype)) {
    Reflect.set(ViewPU.prototype, 'finalizeConstruction', () => {
    });
}
const LengthMetrics = requireNapi('arkui.node').LengthMetrics;
const LengthUnit = requireNapi('arkui.node').LengthUnit;
const SymbolGlyphModifier = requireNapi('arkui.modifier').SymbolGlyphModifier;
const ToolBarV2 = requireNapi('arkui.advanced.ToolBarV2').ToolBarV2;
const AdvancedToolBarV2Modifier = requireNapi('arkui.advanced.ToolBarV2').AdvancedToolBarV2Modifier;
const ToolBarV2ItemState = requireNapi('arkui.advanced.ToolBarV2').ToolBarV2ItemState;
const ToolBarV2SymbolGlyph = requireNapi('arkui.advanced.ToolBarV2').ToolBarV2SymbolGlyph;
const ToolBarV2ItemPlacement = requireNapi('arkui.advanced.ToolBarV2').ToolBarV2ItemPlacement;
const curves = requireNativeModule('ohos.curves');

const DEFAULT_DOCK_OFFSET = 16;
const DEFAULT_GUTTER = 8;
const DEFAULT_BUOY_SIZE = 48;
const DEFAULT_BUOY_ICON_SIZE = 24;
const RESOURCE_TYPE_SYMBOL = 40000;
const HANDEDNESS_SPRING_VELOCITY = 0;
const HANDEDNESS_SPRING_MASS = 1;
const HANDEDNESS_STIFFNESS = 224;
const HANDEDNESS_DAMPING = 25;
const HANDEDNESS_SCALE_DURATION = 150;
const HANDEDNESS_ITEM_X_SCALE = 1.15;
const HANDEDNESS_ITEM_Y_SCALE = 0.85;
const HANDEDNESS_NORMAL_SCALE = 1;
const DEFAULT_HIDE_OFFSET_THRESHOLD_VP = 56;
const HIDE_ANIM_PHASE_MS = 200;
const HIDE_ANIM_FINISH_DELAY_MS = 220;
const HIDE_ANIM_SCALE_X = 0.95;
const HIDE_ANIM_SCALE_Y = 1.05;
const HIDE_ANIM_SCALE_END = 0.4;
const HIDE_ANIM_SLIDE_RATIO = 0.25;
const HIDE_ANIM_SPRING_STIFFNESS = 228;
const HIDE_ANIM_SPRING_DAMPING = 20;
const BUOY_ANIM_SPRING_STIFFNESS = 128;
const BUOY_ANIM_SPRING_DAMPING = 18;

export var ToolBarState;
(function (ToolBarState) {
    ToolBarState[ToolBarState['FIXED'] = 0] = 'FIXED';
    ToolBarState[ToolBarState['FLOATING'] = 1] = 'FLOATING';
    ToolBarState[ToolBarState['MINIMIZED'] = 2] = 'MINIMIZED';
})(ToolBarState || (ToolBarState = {}));

export var DockArea;
(function (DockArea) {
    DockArea[DockArea['TOP'] = 0] = 'TOP';
    DockArea[DockArea['BOTTOM'] = 1] = 'BOTTOM';
    DockArea[DockArea['LEFT'] = 2] = 'LEFT';
    DockArea[DockArea['RIGHT'] = 3] = 'RIGHT';
    DockArea[DockArea['TOP_LEFT'] = 4] = 'TOP_LEFT';
    DockArea[DockArea['TOP_RIGHT'] = 5] = 'TOP_RIGHT';
    DockArea[DockArea['BOTTOM_LEFT'] = 6] = 'BOTTOM_LEFT';
    DockArea[DockArea['BOTTOM_RIGHT'] = 7] = 'BOTTOM_RIGHT';
})(DockArea || (DockArea = {}));

export var DockCornerMode;
(function (DockCornerMode) {
    DockCornerMode[DockCornerMode['MINIMIZE'] = 0] = 'MINIMIZE';
    DockCornerMode[DockCornerMode['EXPAND'] = 1] = 'EXPAND';
})(DockCornerMode || (DockCornerMode = {}));

export var ToolBarHideMode;
(function (ToolBarHideMode) {
    ToolBarHideMode[ToolBarHideMode['DEFAULT'] = 0] = 'DEFAULT';
    ToolBarHideMode[ToolBarHideMode['SCROLL_UP'] = 1] = 'SCROLL_UP';
    ToolBarHideMode[ToolBarHideMode['SCROLL_DOWN'] = 2] = 'SCROLL_DOWN';
    ToolBarHideMode[ToolBarHideMode['SCROLL_UP_WITHMINI'] = 3] = 'SCROLL_UP_WITHMINI';
    ToolBarHideMode[ToolBarHideMode['SCROLL_DOWN_WITHMINI'] = 4] = 'SCROLL_DOWN_WITHMINI';
})(ToolBarHideMode || (ToolBarHideMode = {}));

export var HandednessAdaptationMode;
(function (HandednessAdaptationMode) {
    HandednessAdaptationMode[HandednessAdaptationMode['NONE'] = 0] = 'NONE';
    HandednessAdaptationMode[HandednessAdaptationMode['DEFAULT'] = 1] = 'DEFAULT';
})(HandednessAdaptationMode || (HandednessAdaptationMode = {}));
var DockAreaType;
(function (DockAreaType) {
    DockAreaType[DockAreaType['CORNER'] = 0] = 'CORNER';
    DockAreaType[DockAreaType['SIDE'] = 1] = 'SIDE';
    DockAreaType[DockAreaType['EDGE'] = 2] = 'EDGE';
})(DockAreaType || (DockAreaType = {}));
var ToolBarLayoutChangeReason;
(function (ToolBarLayoutChangeReason) {
    ToolBarLayoutChangeReason[ToolBarLayoutChangeReason['INIT'] = 0] = 'INIT';
    ToolBarLayoutChangeReason[ToolBarLayoutChangeReason['COMMAD'] = 1] = 'COMMAD';
    ToolBarLayoutChangeReason[ToolBarLayoutChangeReason['DRAG_START'] = 2] = 'DRAG_START';
    ToolBarLayoutChangeReason[ToolBarLayoutChangeReason['DRAG_END'] = 3] = 'DRAG_END';
    ToolBarLayoutChangeReason[ToolBarLayoutChangeReason['DRAG_CANCEL'] = 4] = 'DRAG_CANCEL';
    ToolBarLayoutChangeReason[ToolBarLayoutChangeReason['CONTAINER_AREA_CHANGE'] = 5] = 'CONTAINER_AREA_CHANGE';
    ToolBarLayoutChangeReason[ToolBarLayoutChangeReason['ADV_AREA_CHANGE'] = 6] = 'ADV_AREA_CHANGE';
    ToolBarLayoutChangeReason[ToolBarLayoutChangeReason['DOCKOFFSET_CHANGE'] = 7] = 'DOCKOFFSET_CHANGE';
    ToolBarLayoutChangeReason[ToolBarLayoutChangeReason['GUTTER_CHANGE'] = 8] = 'GUTTER_CHANGE';
})(ToolBarLayoutChangeReason || (ToolBarLayoutChangeReason = {}));

export class ToolBarCallbacks {
}
let ToolBarFloatingConfigs = class ToolBarFloatingConfigs {
    constructor(options) {
        this.draggable = options?.draggable;
        this.dockAreas = options?.dockAreas;
        this.minimizeConfigs = options?.minimizeConfigs;
        this.cornerMode = options?.cornerMode ?? DockCornerMode.MINIMIZE;
    }
};
__decorate([
    Trace
], ToolBarFloatingConfigs.prototype, 'draggable', void 0);
__decorate([
    Trace
], ToolBarFloatingConfigs.prototype, 'dockAreas', void 0);
__decorate([
    Trace
], ToolBarFloatingConfigs.prototype, 'minimizeConfigs', void 0);
__decorate([
    Trace
], ToolBarFloatingConfigs.prototype, 'cornerMode', void 0);
ToolBarFloatingConfigs = __decorate([
    ObservedV2
], ToolBarFloatingConfigs);

export { ToolBarFloatingConfigs };
let ToolBarMinimizeConfigs = class ToolBarMinimizeConfigs {
    constructor(options) {
        this.text = options?.text;
        this.icon = options?.icon;
        this.textColor = options?.textColor;
        this.iconColor = options?.iconColor;
        this.builder = options?.builder;
        this.iconSize = options?.iconSize;
        this.buoySize = options?.buoySize;
    }
};
__decorate([
    Trace
], ToolBarMinimizeConfigs.prototype, 'text', void 0);
__decorate([
    Trace
], ToolBarMinimizeConfigs.prototype, 'icon', void 0);
__decorate([
    Trace
], ToolBarMinimizeConfigs.prototype, 'textColor', void 0);
__decorate([
    Trace
], ToolBarMinimizeConfigs.prototype, 'iconColor', void 0);
__decorate([
    Trace
], ToolBarMinimizeConfigs.prototype, 'builder', void 0);
__decorate([
    Trace
], ToolBarMinimizeConfigs.prototype, 'iconSize', void 0);
__decorate([
    Trace
], ToolBarMinimizeConfigs.prototype, 'buoySize', void 0);
ToolBarMinimizeConfigs = __decorate([
    ObservedV2
], ToolBarMinimizeConfigs);

export { ToolBarMinimizeConfigs };

export class ToolBarController {
    setDock(area, direction) {
        this.doSetDock?.(area, direction);
    }

    pin() {
        this.doPin?.();
    }

    unpin() {
        this.doUnpin?.();
    }

    minimize() {
        this.doMinimize?.();
    }

    restore() {
        this.doRestore?.();
    }

    getState() {
        return this.doGetState ? this.doGetState() : ToolBarState.FLOATING;
    }

    getDockArea() {
        return this.doGetDockArea ? this.doGetDockArea() : DockArea.BOTTOM;
    }

    getDirection() {
        return this.doGetDirection ? this.doGetDirection() : Axis.Horizontal;
    }

    __bindToToolBar(doSetDock, doPin, doUnpin, doMinimize, doRestore, doGetState, doGetDockArea, doGetDirection) {
        this.doSetDock = doSetDock;
        this.doPin = doPin;
        this.doUnpin = doUnpin;
        this.doMinimize = doMinimize;
        this.doRestore = doRestore;
        this.doGetState = doGetState;
        this.doGetDockArea = doGetDockArea;
        this.doGetDirection = doGetDirection;
    }
}

export class ToolBarHideController {
    getVisibility() {
        return this.doGetVisibility ? this.doGetVisibility() : Visibility.Visible;
    }

    hide() {
        this.doHide?.(false);
    }

    show() {
        this.doShow?.(false);
    }

    hideByScroll() {
        this.doHide?.(true);
    }

    showByScroll() {
        this.doShow?.(true);
    }

    getStateValue() {
        return this.doGetState ? this.doGetState() : ToolBarState.FLOATING;
    }

    getDirectionValue() {
        return this.doGetDirection ? this.doGetDirection() : Axis.Horizontal;
    }

    __bindToToolBar(doGetVisibility, doHide, doShow, doGetState, doGetDirection) {
        this.doGetVisibility = doGetVisibility;
        this.doHide = doHide;
        this.doShow = doShow;
        this.doGetState = doGetState;
        this.doGetDirection = doGetDirection;
    }
}
let ToolBarScrollController = class ToolBarScrollController extends ToolBarHideController {
    constructor(hideMode, scroller, hideOffsetThreshold) {
        super();
        this.hideMode = ToolBarHideMode.DEFAULT;
        this.scroller = undefined;
        this.hideOffsetThreshold = LengthMetrics.vp(DEFAULT_HIDE_OFFSET_THRESHOLD_VP);
        this.onWillScroll = (scrollOffset, scrollState, scrollSource) => {
            if (this.getEffectiveHideMode() === ToolBarHideMode.DEFAULT) {
                return;
            }
            if (!this.isScrollSupported()) {
                return;
            }
            if (this.scroller !== undefined) {
                const currentY = this.scroller.currentOffset().yOffset;
                if (currentY < 0 || this.scroller.isAtEnd()) {
                    this.showScroll(false);
                    return;
                }
            }
            const threshold = this.getHideOffsetThresholdVp();
            this.offset += scrollOffset;
            if (scrollSource === ScrollSource.EDGE_EFFECT) {
                this.showScroll(true);
                return;
            }
            if (this.isScrollUpMode()) {
                if (this.offset > threshold) {
                    this.offset = threshold;
                    this.hideByScrollInternal();
                } else if (this.offset < 0) {
                    this.offset = 0;
                    this.showScroll(false);
                }
            } else {
                if (this.offset > threshold) {
                    this.offset = threshold;
                    this.showScroll(false);
                } else if (this.offset < 0) {
                    this.offset = 0;
                    this.hideByScrollInternal();
                }
            }
        };
        this.onScrollStop = () => {
            if (this.getEffectiveHideMode() === ToolBarHideMode.DEFAULT) {
                return;
            }
            if (!this.isScrollSupported()) {
                return;
            }
            const threshold = this.getHideOffsetThresholdVp();
            if (this.offset > 0 && this.offset < threshold) {
                const visible = this.getVisibility() === Visibility.Visible;
                if (this.isScrollUpMode()) {
                    this.offset = visible ? 0 : threshold;
                } else {
                    this.offset = visible ? threshold : 0;
                }
            }
        };
        this.onScrollEdge = (side) => {
            if (this.getEffectiveHideMode() === ToolBarHideMode.DEFAULT) {
                return;
            }
            if (!this.isScrollSupported()) {
                return;
            }
            if (side === Edge.Top || side === Edge.Bottom) {
                this.showScroll(true);
            }
        };
        this.offset = 0;
        this.scroller = scroller;
        if (hideOffsetThreshold !== undefined) {
            this.hideOffsetThreshold = hideOffsetThreshold;
        }
        this.hideMode = hideMode ?? ToolBarHideMode.DEFAULT;
        this.offset = this.getInitialOffset();
    }

    onHideModeChange(monitor) {
        this.show();
    }

    getEffectiveHideMode() {
        if (this.hideMode === ToolBarHideMode.SCROLL_UP ||
            this.hideMode === ToolBarHideMode.SCROLL_DOWN ||
            this.hideMode === ToolBarHideMode.SCROLL_UP_WITHMINI ||
            this.hideMode === ToolBarHideMode.SCROLL_DOWN_WITHMINI) {
            return this.hideMode;
        }
        return ToolBarHideMode.DEFAULT;
    }

    show() {
        this.offset = this.getInitialOffset();
        super.show();
    }

    hideByScrollInternal() {
        super.hideByScroll();
    }

    showScroll(resetOffset) {
        if (resetOffset) {
            this.offset = this.getInitialOffset();
        }
        super.showByScroll();
    }

    getHideOffsetThresholdVp() {
        const value = CommonUtils.lengthMetricsToVp(this.hideOffsetThreshold);
        if (!Number.isFinite(value) || value < 0) {
            return DEFAULT_HIDE_OFFSET_THRESHOLD_VP;
        }
        return value;
    }

    isScrollUpMode() {
        const mode = this.getEffectiveHideMode();
        return mode === ToolBarHideMode.SCROLL_UP || mode === ToolBarHideMode.SCROLL_UP_WITHMINI;
    }

    isScrollDownMode() {
        const mode = this.getEffectiveHideMode();
        return mode === ToolBarHideMode.SCROLL_DOWN || mode === ToolBarHideMode.SCROLL_DOWN_WITHMINI;
    }

    isWithMiniMode() {
        const mode = this.getEffectiveHideMode();
        return mode === ToolBarHideMode.SCROLL_UP_WITHMINI || mode === ToolBarHideMode.SCROLL_DOWN_WITHMINI;
    }

    isScrollSupported() {
        if (this.getDirectionValue() === Axis.Vertical) {
            return false;
        }
        const state = this.getStateValue();
        if (state === ToolBarState.MINIMIZED) {
            return this.isWithMiniMode();
        }
        return true;
    }

    getInitialOffset() {
        return this.isScrollDownMode() ? this.getHideOffsetThresholdVp() : 0;
    }
};
__decorate([
    Trace
], ToolBarScrollController.prototype, 'hideMode', void 0);
__decorate([
    Monitor('hideMode')
], ToolBarScrollController.prototype, 'onHideModeChange', null);
ToolBarScrollController = __decorate([
    ObservedV2
], ToolBarScrollController);

export { ToolBarScrollController };
let ToolBarConfigs = class ToolBarConfigs {
    constructor(params) {
        this.toolBarList = params.toolBarList;
        this.initialParams = params.initialParams;
        this.advancedToolBarModifier = params.advancedToolBarModifier ?? new AdvancedToolBarV2Modifier();
        this.floatingConfigs = params.floatingConfigs;
        this.controller = params.controller;
        this.callbacks = params.callbacks;
        this.hideController = params.hideController;
    }
};
__decorate([
    Trace
], ToolBarConfigs.prototype, 'toolBarList', void 0);
__decorate([
    Trace
], ToolBarConfigs.prototype, 'advancedToolBarModifier', void 0);
__decorate([
    Trace
], ToolBarConfigs.prototype, 'floatingConfigs', void 0);
__decorate([
    Trace
], ToolBarConfigs.prototype, 'callbacks', void 0);
ToolBarConfigs = __decorate([
    ObservedV2
], ToolBarConfigs);

export { ToolBarConfigs };

export var ToolBarSafeAreaMode;
(function (ToolBarSafeAreaMode) {
    ToolBarSafeAreaMode[ToolBarSafeAreaMode['NONE'] = 0] = 'NONE';
    ToolBarSafeAreaMode[ToolBarSafeAreaMode['PADDING'] = 1] = 'PADDING';
    ToolBarSafeAreaMode[ToolBarSafeAreaMode['SAFEAREA_PADDING'] = 2] = 'SAFEAREA_PADDING';
})(ToolBarSafeAreaMode || (ToolBarSafeAreaMode = {}));
let ToolBarContainerConfigs = class ToolBarContainerConfigs {
    constructor(options) {
        this.dockOffset = options?.dockOffset;
        this.gutter = options?.gutter;
        this.safeArea = options?.safeArea;
        this.adaptToHandedness = options?.adaptToHandedness;
    }
};
__decorate([
    Trace
], ToolBarContainerConfigs.prototype, 'dockOffset', void 0);
__decorate([
    Trace
], ToolBarContainerConfigs.prototype, 'gutter', void 0);
__decorate([
    Trace
], ToolBarContainerConfigs.prototype, 'safeArea', void 0);
__decorate([
    Trace
], ToolBarContainerConfigs.prototype, 'adaptToHandedness', void 0);
__decorate([
    Trace
], ToolBarContainerConfigs.prototype, 'debugMode', void 0);
__decorate([
    Trace
], ToolBarContainerConfigs.prototype, 'debugAnimationMode', void 0);
ToolBarContainerConfigs = __decorate([
    ObservedV2
], ToolBarContainerConfigs);

export { ToolBarContainerConfigs };

class ToolBarRect {
    contains(localX, localY) {
        return this.x <= localX && localX <= this.x + this.w && this.y <= localY && localY <= this.y + this.h;
    }

    inflate(v) {
        return new ToolBarRect(this.x - v, this.y - v, this.w + v * 2, this.h + v * 2);
    }

    intersects(other) {
        return this.x < other.x + other.w && this.x + this.w > other.x &&
            this.y < other.y + other.h && this.y + this.h > other.y;
    }

    constructor(x, y, w, h) {
        this.x = x;
        this.y = y;
        this.w = w;
        this.h = h;
    }
}

class ToolBarDockOffset {
    constructor(top, bottom, left, right) {
        this.top = top;
        this.bottom = bottom;
        this.left = left;
        this.right = right;
    }
}

class AdvAreaRect extends ToolBarRect {
    constructor(placement, x, y, w, h) {
        super(x, y, w, h);
        this.placement = placement;
        this.label = AdvAreaRect.PLACEMENT_LABELS.get(placement) ?? 'X';
    }
}

AdvAreaRect.PLACEMENT_LABELS = new Map([
    [ToolBarV2ItemPlacement.LEADING, 'L'],
    [ToolBarV2ItemPlacement.MAIN, 'M'],
    [ToolBarV2ItemPlacement.TRAILING, 'T'],
]);

class DockAreaRect extends ToolBarRect {
    constructor(dockArea, x, y, w, h) {
        super(x, y, w, h);
        this.dockArea = dockArea;
        this.label = DockAreaRect.DOCKAREA_LABELS.get(dockArea) ?? 'UND';
    }
}

DockAreaRect.DOCKAREA_LABELS = new Map([
    [DockArea.TOP, 'TOP'],
    [DockArea.BOTTOM, 'BOTTOM'],
    [DockArea.LEFT, 'LEFT'],
    [DockArea.RIGHT, 'RIGHT'],
    [DockArea.TOP_LEFT, 'TL'],
    [DockArea.TOP_RIGHT, 'TR'],
    [DockArea.BOTTOM_LEFT, 'BL'],
    [DockArea.BOTTOM_RIGHT, 'BR']
]);

class CommonUtils {
    static lengthMetricsToVp(lengthMetrics, percentRefVp) {
        if (!Number.isFinite(lengthMetrics.value)) {
            return Number.NEGATIVE_INFINITY;
        }
        switch (lengthMetrics.unit) {
            case LengthUnit.PX:
                return px2vp(lengthMetrics.value);
            case LengthUnit.VP:
                return lengthMetrics.value;
            case LengthUnit.FP:
                return px2vp(fp2px(lengthMetrics.value));
            case LengthUnit.PERCENT:
                if (percentRefVp !== undefined) {
                    return percentRefVp * lengthMetrics.value;
                }
                return Number.NEGATIVE_INFINITY;
            case LengthUnit.LPX:
                return px2vp(lpx2px(lengthMetrics.value));
            default:
                return lengthMetrics.value;
        }
    }
}

let ToolBarContainerBridge = class ToolBarContainerBridge {
    constructor() {
        this.leadingRect = undefined;
        this.mainRect = undefined;
        this.trailingRect = undefined;
        this.animScaleX = 1;
        this.animScaleY = 1;
        this.directionValue = Axis.Horizontal;
        this.buoyMinimized = false;
        this.buoyDragging = false;
        this.buoyVisible = false;
        this.buoyDraggable = true;
        this.buoySizeVp = 48;
        this.buoyIconSizeVp = 24;
        this.buoyIcon = undefined;
        this.buoySymbolModifier = undefined;
        this.buoyIconColor = undefined;
        this.buoyText = undefined;
        this.buoyTextColor = undefined;
        this.buoyBuilder = undefined;
        this.buoyHasBuilder = false;
        this.isFixedState = false;
    }

    _setAreaRect(placement, x, y, w, h) {
        const rect = new AdvAreaRect(placement, x, y, w, h);
        if (placement === ToolBarV2ItemPlacement.LEADING) {
            this.leadingRect = rect;
        } else if (placement === ToolBarV2ItemPlacement.TRAILING) {
            this.trailingRect = rect;
        } else {
            this.mainRect = rect;
        }
    }

    contains(localX, localY) {
        return this.mainRect?.contains(localX, localY) ||
            this.leadingRect?.contains(localX, localY) ||
            this.trailingRect?.contains(localX, localY) ||
            false;
    }

    getAdvAreaRects() {
        const result = [];
        if (this.leadingRect) {
            result.push(this.leadingRect);
        }
        if (this.mainRect) {
            result.push(this.mainRect);
        }
        if (this.trailingRect) {
            result.push(this.trailingRect);
        }
        return result;
    }

    getAdvAreaBound(dir) {
        let min = 0;
        let max = 0;
        let found = false;
        const rects = this.getAdvAreaRects();
        for (let i = 0; i < rects.length; i++) {
            const rect = rects[i];
            const size = dir === Axis.Horizontal ? rect.w : rect.h;
            if (size > 0) {
                const start = dir === Axis.Horizontal ? rect.x : rect.y;
                min = found ? Math.min(min, start) : start;
                max = found ? Math.max(max, start + size) : start + size;
                found = true;
            }
        }
        return [min, max];
    }
};
__decorate([
    Trace
], ToolBarContainerBridge.prototype, 'leadingRect', void 0);
__decorate([
    Trace
], ToolBarContainerBridge.prototype, 'mainRect', void 0);
__decorate([
    Trace
], ToolBarContainerBridge.prototype, 'trailingRect', void 0);
__decorate([
    Trace
], ToolBarContainerBridge.prototype, 'animScaleX', void 0);
__decorate([
    Trace
], ToolBarContainerBridge.prototype, 'animScaleY', void 0);
__decorate([
    Trace
], ToolBarContainerBridge.prototype, 'directionValue', void 0);
__decorate([
    Trace
], ToolBarContainerBridge.prototype, 'buoyMinimized', void 0);
__decorate([
    Trace
], ToolBarContainerBridge.prototype, 'buoyDragging', void 0);
__decorate([
    Trace
], ToolBarContainerBridge.prototype, 'buoyVisible', void 0);
__decorate([
    Trace
], ToolBarContainerBridge.prototype, 'buoyDraggable', void 0);
__decorate([
    Trace
], ToolBarContainerBridge.prototype, 'buoySizeVp', void 0);
__decorate([
    Trace
], ToolBarContainerBridge.prototype, 'buoyIconSizeVp', void 0);
__decorate([
    Trace
], ToolBarContainerBridge.prototype, 'buoyIcon', void 0);
__decorate([
    Trace
], ToolBarContainerBridge.prototype, 'buoySymbolModifier', void 0);
__decorate([
    Trace
], ToolBarContainerBridge.prototype, 'buoyIconColor', void 0);
__decorate([
    Trace
], ToolBarContainerBridge.prototype, 'buoyText', void 0);
__decorate([
    Trace
], ToolBarContainerBridge.prototype, 'buoyTextColor', void 0);
__decorate([
    Trace
], ToolBarContainerBridge.prototype, 'buoyHasBuilder', void 0);
__decorate([
    Trace
], ToolBarContainerBridge.prototype, 'isFixedState', void 0);
ToolBarContainerBridge = __decorate([
    ObservedV2
], ToolBarContainerBridge);

class ToolBarBridgeProvider extends ViewV2 {
    constructor(parent, params, __localStorage, elmtId = -1, paramsLambda, extraInfo) {
        super(parent, elmtId, extraInfo);
        this.initParam('toolBarList', (params && 'toolBarList' in params) ? params.toolBarList : undefined);
        this.initParam('advancedToolBarModifier',
            (params && 'advancedToolBarModifier' in params) ? params.advancedToolBarModifier : undefined);
        this.initParam('bridge', (params && 'bridge' in params) ? params.bridge : undefined);
        this.provideBridge = this.bridge;
        this.finalizeConstruction();
    }

    resetStateVarsOnReuse(params) {
        this.resetParam('toolBarList', (params && 'toolBarList' in params) ? params.toolBarList : undefined);
        this.resetParam('advancedToolBarModifier',
            (params && 'advancedToolBarModifier' in params) ? params.advancedToolBarModifier : undefined);
        this.resetParam('bridge', (params && 'bridge' in params) ? params.bridge : undefined);
        this.provideBridge = this.bridge;
    }

    initialRender() {
        {
            this.observeComponentCreation2((elmtId, isInitialRender) => {
                if (isInitialRender) {
                    let componentCall = new ToolBarV2(this, {
                        toolBarList: this.toolBarList,
                        advancedToolBarModifier: this.advancedToolBarModifier,
                    }, undefined, elmtId, () => {
                    }, { page: 'library/src/main/ets/components/ToolBarContainer.ets', line: 776, col: 5 });
                    ViewV2.create(componentCall);
                    let paramsLambda = () => {
                        return {
                            toolBarList: this.toolBarList,
                            advancedToolBarModifier: this.advancedToolBarModifier
                        };
                    };
                    componentCall.paramsGenerator_ = paramsLambda;
                } else {
                    this.updateStateVarsOfChildByElmtId(elmtId, {
                        toolBarList: this.toolBarList,
                        advancedToolBarModifier: this.advancedToolBarModifier
                    });
                }
            }, { name: 'ToolBarV2' });
        }
    }

    updateStateVars(params) {
        if (params === undefined) {
            return;
        }
        if ('toolBarList' in params) {
            this.updateParam('toolBarList', params.toolBarList);
        }
        if ('advancedToolBarModifier' in params) {
            this.updateParam('advancedToolBarModifier', params.advancedToolBarModifier);
        }
        if ('bridge' in params) {
            this.updateParam('bridge', params.bridge);
        }
    }

    rerender() {
        this.updateDirtyElements();
    }
}

__decorate([
    Param
], ToolBarBridgeProvider.prototype, 'toolBarList', void 0);
__decorate([
    Param
], ToolBarBridgeProvider.prototype, 'advancedToolBarModifier', void 0);
__decorate([
    Param
], ToolBarBridgeProvider.prototype, 'bridge', void 0);
__decorate([
    Provider('__ToolBarContainerBridge')
], ToolBarBridgeProvider.prototype, 'provideBridge', void 0);

class DockAreaUtils {
    static getDockAreaType(area) {
        switch (area) {
            case DockArea.TOP_LEFT:
            case DockArea.TOP_RIGHT:
            case DockArea.BOTTOM_LEFT:
            case DockArea.BOTTOM_RIGHT:
                return DockAreaType.CORNER;
            case DockArea.LEFT:
            case DockArea.RIGHT:
                return DockAreaType.SIDE;
            case DockArea.TOP:
            case DockArea.BOTTOM:
                return DockAreaType.EDGE;
            default:
                console.error('ToolBarContainer: Unexpected branch! DockAreaUtils.getDockAreaType area' + area);
                return DockAreaType.CORNER;
        }
    }

    static isCorner(area) {
        return DockAreaUtils.getDockAreaType(area) === DockAreaType.CORNER;
    }

    static getDirectionFromDockArea(area, dir) {
        switch (DockAreaUtils.getDockAreaType(area)) {
            case DockAreaType.SIDE:
                return Axis.Vertical;
            case DockAreaType.EDGE:
                return Axis.Horizontal;
            default:
                if (dir === undefined) {
                    console.error(
                        'ToolBarContainer: Unexpected branch! DockAreaUtils.getDirectionFromDockArea area:' + area +
                            ' dir:' + dir);
                    return Axis.Horizontal;
                }
                return dir;
        }
    }

    static getAdjacentEdgesForCorner(area, isHorizontal) {
        if (!DockAreaUtils.isCorner(area)) {
            return [area, area];
        }
        const horizontalEdge = (area === DockArea.TOP_LEFT || area === DockArea.TOP_RIGHT)
            ? DockArea.TOP : DockArea.BOTTOM;
        const verticalEdge = (area === DockArea.TOP_LEFT || area === DockArea.BOTTOM_LEFT)
            ? DockArea.LEFT : DockArea.RIGHT;
        return isHorizontal
            ? [horizontalEdge, verticalEdge]
            : [verticalEdge, horizontalEdge];
    }

    static getBelongingEdgeDockArea(area, dir) {
        return DockAreaUtils.getAdjacentEdgesForCorner(area, dir !== Axis.Vertical)[0];
    }

    static isDockAreaEnabled(area, dockAreas) {
        return dockAreas.includes(area);
    }

    static isCornerNeedExtend(area, dockAreas) {
        if (area === DockArea.TOP_LEFT || area === DockArea.BOTTOM_LEFT) {
            return !DockAreaUtils.isDockAreaEnabled(DockArea.LEFT, dockAreas);
        } else if (area === DockArea.TOP_RIGHT || area === DockArea.BOTTOM_RIGHT) {
            return !DockAreaUtils.isDockAreaEnabled(DockArea.RIGHT, dockAreas);
        } else {
            return false;
        }
    }

    static getDockAreaRect(area, cw, ch, cornerExtend) {
        const leftBorder = cw * DockAreaUtils.SNAP_SIDE_RATIO;
        const rightBorder = cw * (1 - DockAreaUtils.SNAP_SIDE_RATIO);
        const middleBorder = ch * DockAreaUtils.SNAP_MIDDLE_LINE;
        const topBorder = ch * DockAreaUtils.SNAP_SIDE_RATIO;
        const bottomBorder = ch * (1 - DockAreaUtils.SNAP_SIDE_RATIO);
        switch (area) {
            case DockArea.TOP:
                return new DockAreaRect(area, leftBorder, 0, rightBorder - leftBorder, middleBorder - 0);
            case DockArea.BOTTOM:
                return new DockAreaRect(area, leftBorder, middleBorder, rightBorder - leftBorder, ch - middleBorder);
            case DockArea.LEFT:
                return new DockAreaRect(area, 0, topBorder, leftBorder - 0, bottomBorder - topBorder);
            case DockArea.RIGHT:
                return new DockAreaRect(area, rightBorder, topBorder, cw - rightBorder, bottomBorder - topBorder);
            case DockArea.TOP_LEFT:
                return new DockAreaRect(area, 0, 0, leftBorder - 0, cornerExtend ? middleBorder - 0 : topBorder - 0);
            case DockArea.TOP_RIGHT:
                return new DockAreaRect(area, rightBorder, 0, cw - rightBorder,
                    cornerExtend ? middleBorder - 0 : topBorder - 0);
            case DockArea.BOTTOM_LEFT:
                return new DockAreaRect(area, 0, cornerExtend ? middleBorder : bottomBorder, leftBorder - 0,
                    cornerExtend ? ch - middleBorder : ch - bottomBorder);
            case DockArea.BOTTOM_RIGHT:
                return new DockAreaRect(area, rightBorder, cornerExtend ? middleBorder : bottomBorder, cw - rightBorder,
                    cornerExtend ? ch - middleBorder : ch - bottomBorder);
            default:
                console.error('ToolBarContainer: Unexpected branch! DockAreaUtils.getDockAreaRect area ' + area);
                return new DockAreaRect(-1, 0, 0, cw, ch);
        }
    }

    static getDockAreaFromPosition(cw, ch, x, y, dockAreas) {
        if (x <= cw * DockAreaUtils.SNAP_SIDE_RATIO) {
            const cornerHeightRatio =
                DockAreaUtils.isDockAreaEnabled(DockArea.LEFT, dockAreas) ? DockAreaUtils.SNAP_SIDE_RATIO :
                    DockAreaUtils.SNAP_MIDDLE_LINE;
            if (y <= ch * cornerHeightRatio) {
                return DockArea.TOP_LEFT;
            } else if (y >= ch * (1 - cornerHeightRatio)) {
                return DockArea.BOTTOM_LEFT;
            } else {
                return DockArea.LEFT;
            }
        } else if (x >= cw * (1.0 - DockAreaUtils.SNAP_SIDE_RATIO)) {
            const cornerHeightRatio =
                DockAreaUtils.isDockAreaEnabled(DockArea.RIGHT, dockAreas) ? DockAreaUtils.SNAP_SIDE_RATIO :
                    DockAreaUtils.SNAP_MIDDLE_LINE;
            if (y <= ch * cornerHeightRatio) {
                return DockArea.TOP_RIGHT;
            } else if (y >= ch * (1 - cornerHeightRatio)) {
                return DockArea.BOTTOM_RIGHT;
            } else {
                return DockArea.RIGHT;
            }
        } else {
            if (y < ch * DockAreaUtils.SNAP_MIDDLE_LINE) {
                return DockArea.TOP;
            } else {
                return DockArea.BOTTOM;
            }
        }
    }

    static getDockAreaAdvAlign(area, dir) {
        if (dir === Axis.Horizontal) {
            switch (area) {
                case DockArea.TOP_LEFT:
                case DockArea.BOTTOM_LEFT:
                    return ToolBarV2ItemPlacement.LEADING;
                case DockArea.TOP_RIGHT:
                case DockArea.BOTTOM_RIGHT:
                    return ToolBarV2ItemPlacement.TRAILING;
                default:
                    return ToolBarV2ItemPlacement.MAIN;
            }
        } else {
            switch (area) {
                case DockArea.TOP_LEFT:
                case DockArea.TOP_RIGHT:
                    return ToolBarV2ItemPlacement.LEADING;
                case DockArea.BOTTOM_LEFT:
                case DockArea.BOTTOM_RIGHT:
                    return ToolBarV2ItemPlacement.TRAILING;
                default:
                    return ToolBarV2ItemPlacement.MAIN;
            }
        }
    }
}

DockAreaUtils.ALL_DOCKAREAS = [
    DockArea.TOP,
    DockArea.BOTTOM,
    DockArea.LEFT,
    DockArea.RIGHT,
    DockArea.TOP_LEFT,
    DockArea.TOP_RIGHT,
    DockArea.BOTTOM_LEFT,
    DockArea.BOTTOM_RIGHT,
];
DockAreaUtils.SNAP_SIDE_RATIO = 0.2;
DockAreaUtils.SNAP_MIDDLE_LINE = 0.5;

class ToolBarPositionUtils {
    static getBreakpointSideDockOffset(cw) {
        if (cw <= 440) {
            return 16;
        }
        if (cw <= 600) {
            return 16;
        }
        if (cw <= 840) {
            return 24;
        }
        if (cw <= 1140) {
            return 32;
        }
        return 32;
    }

    static getBreakpointGutter(cw) {
        if (cw <= 440) {
            return 8;
        }
        if (cw <= 660) {
            return 16;
        }
        if (cw <= 840) {
            return 12;
        }
        if (cw <= 1140) {
            return 16;
        }
        return 20;
    }

    static getEffectiveGutter(containerWidth, gutter) {
        if (gutter !== undefined) {
            const v = CommonUtils.lengthMetricsToVp(gutter, undefined);
            if (v >= 0) {
                return v;
            }
        }
        return ToolBarPositionUtils.getBreakpointGutter(containerWidth);
    }

    static getEffectiveDockOffset(containerWidth, containerHeight, dockOffset) {
        const bpsdo = ToolBarPositionUtils.getBreakpointSideDockOffset(containerWidth);
        if (dockOffset === undefined) {
            return new ToolBarDockOffset(DEFAULT_DOCK_OFFSET, DEFAULT_DOCK_OFFSET, bpsdo, bpsdo);
        }
        const top = dockOffset.top ? CommonUtils.lengthMetricsToVp(dockOffset.top, containerHeight) : -1;
        const bottom = dockOffset.bottom ? CommonUtils.lengthMetricsToVp(dockOffset.bottom, containerHeight) : -1;
        const left = dockOffset.left ? CommonUtils.lengthMetricsToVp(dockOffset.left, containerWidth) : -1;
        const right = dockOffset.right ? CommonUtils.lengthMetricsToVp(dockOffset.right, containerWidth) : -1;
        return new ToolBarDockOffset(top >= 0 ? top : DEFAULT_DOCK_OFFSET, bottom >= 0 ? bottom : DEFAULT_DOCK_OFFSET,
            left >= 0 ? left : bpsdo, right >= 0 ? right : bpsdo);
    }

    static mergeToolPadding(base, dir, occupy) {
        if (occupy === undefined || dir === undefined) {
            return base;
        }
        if (dir === Axis.Horizontal) {
            return new ToolBarDockOffset(base.top, base.bottom, base.left + Math.max(0, occupy.left),
                base.right + Math.max(0, occupy.right));
        } else {
            return new ToolBarDockOffset(base.top + Math.max(0, occupy.top), base.bottom + Math.max(0, occupy.bottom),
                base.left, base.right);
        }
    }

    static getContainerRectWithDockOffsetApplied(cw, ch, dockOffset, dir, occupy) {
        const offset0 = ToolBarPositionUtils.getEffectiveDockOffset(cw, ch, dockOffset);
        const offset = ToolBarPositionUtils.mergeToolPadding(offset0, dir, occupy);
        if (ch < 0 || cw < 0) {
            return new ToolBarRect(0, 0, 0, 0);
        }
        if (offset.left + offset.right >= cw || offset.top + offset.bottom >= ch) {
            return new ToolBarRect(cw / 2, ch / 2, 0, 0);
        }
        return new ToolBarRect(offset.left, offset.top, Math.max(0, cw - offset.left - offset.right),
            Math.max(0, ch - offset.top - offset.bottom));
    }

    static getToolBarRectForDock(cw, ch, tw, th, area) {
        switch (area) {
            case DockArea.TOP:
                return new ToolBarRect((cw - tw) / 2, 0, tw, th);
            case DockArea.BOTTOM:
                return new ToolBarRect((cw - tw) / 2, ch - th, tw, th);
            case DockArea.LEFT:
                return new ToolBarRect(0, (ch - th) / 2, tw, th);
            case DockArea.RIGHT:
                return new ToolBarRect(cw - tw, (ch - th) / 2, tw, th);
            case DockArea.TOP_LEFT:
                return new ToolBarRect(0, 0, tw, th);
            case DockArea.TOP_RIGHT:
                return new ToolBarRect(cw - tw, 0, tw, th);
            case DockArea.BOTTOM_LEFT:
                return new ToolBarRect(0, ch - th, tw, th);
            case DockArea.BOTTOM_RIGHT:
                return new ToolBarRect(cw - tw, ch - th, tw, th);
            default:
                console.error(
                    'ToolBarContainer: Unexpected branch! ToolBarPositionUtils.getToolBarRectForDock area ' + area);
                return new ToolBarRect((cw - tw) / 2, (ch - th) / 2, tw, th);
        }
    }

    static clampToolBarRect(rect, offsetRect) {
        const w = Math.min(rect.w, offsetRect.w);
        const h = Math.min(rect.h, offsetRect.h);
        const maxX = offsetRect.x + offsetRect.w - w;
        const maxY = offsetRect.y + offsetRect.h - h;
        const x = Math.max(offsetRect.x, Math.min(maxX, rect.x));
        const y = Math.max(offsetRect.y, Math.min(maxY, rect.y));
        return new ToolBarRect(x, y, w, h);
    }

    static getToolBarRectForDockExpanded(cw, ch, main, cross, area, dir, dockOffset, occupy) {
        const cwSafe = Number.isFinite(cw) && cw > 0 ? cw : 0;
        const chSafe = Number.isFinite(ch) && ch > 0 ? ch : 0;
        const mainSafe = Number.isFinite(main) && main > 0 ? main : 0;
        const crossSafe = Number.isFinite(cross) && cross > 0 ? cross : 0;
        const horizontal = DockAreaUtils.getDirectionFromDockArea(area, dir);
        const tw = dir === Axis.Horizontal ? mainSafe : crossSafe;
        const th = dir === Axis.Horizontal ? crossSafe : mainSafe;
        const rect = ToolBarPositionUtils.getToolBarRectForDock(cwSafe, chSafe, tw, th, area);
        const offsetRect =
            ToolBarPositionUtils.getContainerRectWithDockOffsetApplied(cwSafe, chSafe, dockOffset, dir, occupy);
        return ToolBarPositionUtils.clampToolBarRect(rect, offsetRect);
    }

    static getToolBarRectForDockMinimized(cw, ch, buoySize, area, dockOffset) {
        const cwSafe = Number.isFinite(cw) && cw > 0 ? cw : 0;
        const chSafe = Number.isFinite(ch) && ch > 0 ? ch : 0;
        const buoySafe = Number.isFinite(buoySize) && buoySize > 0 ? buoySize : 0;
        const rect = ToolBarPositionUtils.getToolBarRectForDock(cwSafe, chSafe, buoySafe, buoySafe, area);
        const offsetRect = ToolBarPositionUtils.getContainerRectWithDockOffsetApplied(cwSafe, chSafe, dockOffset);
        return ToolBarPositionUtils.clampToolBarRect(rect, offsetRect);
    }
}

class AnimateUtils {
    static getAnimationDuration() {
        return AnimateUtils.ANIMATION_DURATION;
    }

    static getSnapDuration() {
        return AnimateUtils.SNAP_DURATION;
    }

    static getMoveSpringDuration() {
        return AnimateUtils.MOVE_SPRING_DURATION;
    }
}

AnimateUtils.ANIMATION_DURATION = 500;
AnimateUtils.SNAP_DURATION = 200;
AnimateUtils.MOVE_SPRING_DURATION = 300;

class ToolBarContainerDebugOverlay extends ViewV2 {
    constructor(parent, params, __localStorage, elmtId = -1, paramsLambda, extraInfo) {
        super(parent, elmtId, extraInfo);
        this.initParam('containerWidth', (params && 'containerWidth' in params) ? params.containerWidth : undefined);
        this.initParam('containerHeight', (params && 'containerHeight' in params) ? params.containerHeight : undefined);
        this.initParam('containerConfigs',
            (params && 'containerConfigs' in params) ? params.containerConfigs : undefined);
        this.initParam('toolbars', (params && 'toolbars' in params) ? params.toolbars : undefined);
        this.initParam('runtimeStates', (params && 'runtimeStates' in params) ? params.runtimeStates : undefined);
        this.initParam('bridges', (params && 'bridges' in params) ? params.bridges : undefined);
        this.finalizeConstruction();
    }

    resetStateVarsOnReuse(params) {
        this.resetParam('containerWidth', (params && 'containerWidth' in params) ? params.containerWidth : undefined);
        this.resetParam('containerHeight',
            (params && 'containerHeight' in params) ? params.containerHeight : undefined);
        this.resetParam('containerConfigs',
            (params && 'containerConfigs' in params) ? params.containerConfigs : undefined);
        this.resetParam('toolbars', (params && 'toolbars' in params) ? params.toolbars : undefined);
        this.resetParam('runtimeStates', (params && 'runtimeStates' in params) ? params.runtimeStates : undefined);
        this.resetParam('bridges', (params && 'bridges' in params) ? params.bridges : undefined);
    }

    getDockAreaDebugZoneColor(area) {
        switch (DockAreaUtils.getDockAreaType(area)) {
            case DockAreaType.CORNER:
                return 0xFF44DD44;
            case DockAreaType.EDGE:
                return 0xFFFF66AA;
            case DockAreaType.SIDE:
                return 0xFF4488FF;
            default:
                console.error(
                    'ToolBarContainer: Unexpected branch! DockAreaUtils.getDockAreaDebugZoneColor area' + area);
                return 0xFF000000;
        }
    }

    getDockAreaDebugZoneBgColor(area) {
        return 0x1A000000 | (this.getDockAreaDebugZoneColor(area) & 0x00FFFFFF);
    }

    getDockAreaRectsForDebug(cw, ch, dockAreas) {
        const result = [];
        for (let i = 0; i < dockAreas.length; i++) {
            const area = dockAreas[i];
            result.push(DockAreaUtils.getDockAreaRect(area, cw, ch, DockAreaUtils.isCornerNeedExtend(area, dockAreas)));
        }
        return result;
    }

    getBuoyIconSize(index) {
        const size = this.toolbars[index]?.floatingConfigs?.minimizeConfigs?.buoySize;
        const crossAxis = this.bridges[index]?.getEffectiveCrossAxisVp?.() ?? DEFAULT_BUOY_SIZE;
        const fallback = crossAxis > 0 ? crossAxis : DEFAULT_BUOY_SIZE;
        const maxSize = Math.max(36, crossAxis > 0 ? crossAxis : DEFAULT_BUOY_SIZE);
        const requested = size !== undefined ? CommonUtils.lengthMetricsToVp(size) : fallback;
        const value = Number.isFinite(requested) ? requested : fallback;
        return Math.max(36, Math.min(maxSize, value));
    }

    getDockAreas(index) {
        return this.toolbars[index].floatingConfigs?.dockAreas ?? DockAreaUtils.ALL_DOCKAREAS;
    }

    isMinimized(index) {
        return this.runtimeStates[index].state === ToolBarState.MINIMIZED;
    }

    getToolBarLabel(index) {
        const rs = this.runtimeStates[index];
        const isMin = this.isMinimized(index);
        const bw = Math.round(isMin ? this.getBuoyIconSize(0) : rs.width);
        const bh = Math.round(isMin ? this.getBuoyIconSize(0) : rs.height);
        const tag = rs.state === ToolBarState.MINIMIZED ? 'MIN'
            : rs.state === ToolBarState.FLOATING ? 'FLT' : 'FIX';
        const area = DockAreaRect.DOCKAREA_LABELS.get(rs.dockArea) ?? 'UND';
        const dir = rs.direction === Axis.Vertical ? 'V' : 'H';
        const isDraggable = (this.toolbars[index].floatingConfigs?.draggable ?? true) ? 'drag' : 'nodrag';
        const cornerMode = this.toolbars[index].floatingConfigs?.cornerMode ?? 'und';
        return `${tag}, ${area}, ${dir}, ${bw}x${bh}, ${isDraggable}, CM:${cornerMode}`;
    }

    lengthMetricsToString(lm) {
        if (lm === undefined) {
            return 'und';
        }
        switch (lm.unit) {
            case LengthUnit.PX:
                return `${lm.value}px`;
            case LengthUnit.VP:
                return `${lm.value}vp`;
            case LengthUnit.FP:
                return `${lm.value}fp`;
            case LengthUnit.PERCENT:
                return `${lm.value}%`;
            case LengthUnit.LPX:
                return `${lm.value}lpx`;
            default:
                return `${lm.value}?unit=${lm.unit}`;
        }
    }

    getSafeAreaModeText(mode) {
        if (mode === undefined) {
            return 'und';
        }
        switch (mode) {
            case ToolBarSafeAreaMode.PADDING:
                return 'PAD';
            case ToolBarSafeAreaMode.SAFEAREA_PADDING:
                return 'SAFE';
            case ToolBarSafeAreaMode.NONE:
                return 'NONE';
            default:
                return '?' + mode;
        }
    }

    getToolBarCount() {
        return Math.min(this.toolbars.length, this.runtimeStates.length, this.bridges.length, getMaxToolBars());
    }

    getToolBarContainerLabel() {
        const cw = this.containerWidth;
        const ch = this.containerHeight;
        const dockOffset = `T: ${this.lengthMetricsToString(this.containerConfigs.dockOffset?.top)}, ` +
            `B: ${this.lengthMetricsToString(this.containerConfigs.dockOffset?.bottom)}, ` +
            `L: ${this.lengthMetricsToString(this.containerConfigs.dockOffset?.left)}, ` +
            `R: ${this.lengthMetricsToString(this.containerConfigs.dockOffset?.right)}`;
        const safeArea = `T: ${this.getSafeAreaModeText(this.containerConfigs.safeArea?.top)}, ` +
            `B: ${this.getSafeAreaModeText(this.containerConfigs.safeArea?.bottom)}, ` +
            `L: ${this.getSafeAreaModeText(this.containerConfigs.safeArea?.left)}, ` +
            `R: ${this.getSafeAreaModeText(this.containerConfigs.safeArea?.right)}`;
        return `ContainerSize: ${cw}x${ch}\n` +
            `DockOffset: ${dockOffset}\n` +
            `SafeArea: ${safeArea}\n` +
            `Gutter: ${this.lengthMetricsToString(this.containerConfigs.gutter)}\n` +
            `ToolBars: ${this.getToolBarCount()}, Handedness: ${this.containerConfigs.adaptToHandedness}`;
    }

    getAdvAreasForDebug(index) {
        return this.bridges[index]?.getAdvAreaRects() || [];
    }

    toolBarDebugOverlay(index, parent = null) {
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            If.create();
            if (this.runtimeStates[index].isDragging) {
                this.ifElseBranchUpdateFunction(0, () => {
                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                        ForEach.create();
                        const forEachItemGenFunction = _item => {
                            const rect = _item;
                            this.observeComponentCreation2((elmtId, isInitialRender) => {
                                Stack.create();
                                Stack.width(rect.w);
                                Stack.height(rect.h);
                                Stack.offset({ x: rect.x, y: rect.y });
                                Stack.borderWidth(2);
                                Stack.borderColor(this.getDockAreaDebugZoneColor(rect.dockArea));
                                Stack.backgroundColor(this.getDockAreaDebugZoneBgColor(rect.dockArea));
                                Stack.hitTestBehavior(HitTestMode.None);
                                Stack.zIndex(1);
                            }, Stack);
                            this.observeComponentCreation2((elmtId, isInitialRender) => {
                                Text.create(rect.label);
                                Text.fontSize(14);
                                Text.fontWeight(FontWeight.Bold);
                                Text.fontColor(this.getDockAreaDebugZoneColor(rect.dockArea));
                            }, Text);
                            Text.pop();
                            Stack.pop();
                        };
                        this.forEachUpdateFunction(elmtId,
                            this.getDockAreaRectsForDebug(this.containerWidth, this.containerHeight,
                                this.getDockAreas(index)), forEachItemGenFunction, (rect,
                                rectIndex) => `snapzone_${index}_${rect.dockArea}_${rect.x}_${rect.y}_${rect.w}_${rect.h}`,
                            false, true);
                    }, ForEach);
                    ForEach.pop();
                });
            } else {
                this.ifElseBranchUpdateFunction(1, () => {
                });
            }
        }, If);
        If.pop();
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            If.create();
            if (this.runtimeStates[index].width > 0 && this.runtimeStates[index].height > 0) {
                this.ifElseBranchUpdateFunction(0, () => {
                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                        Stack.create();
                        Stack.width(
                            this.isMinimized(index) ? this.getBuoyIconSize(index) : this.runtimeStates[index].width);
                        Stack.height(
                            this.isMinimized(index) ? this.getBuoyIconSize(index) : this.runtimeStates[index].height);
                        Stack.offset({
                            x: this.runtimeStates[index].offsetX + this.runtimeStates[index].hiddenOffsetX,
                            y: this.runtimeStates[index].offsetY + this.runtimeStates[index].hiddenOffsetY
                        });
                        Stack.borderWidth(2);
                        Stack.borderColor(0xFFFF8800);
                        Stack.borderStyle(BorderStyle.Dashed);
                        Stack.hitTestBehavior(HitTestMode.Transparent);
                        Stack.zIndex(3);
                        Stack.alignContent(Alignment.TopStart);
                    }, Stack);
                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                        Text.create(this.getToolBarLabel(index));
                        Text.fontSize(10);
                        Text.fontWeight(FontWeight.Bold);
                        Text.offset({ x: 0, y: -14 });
                        Text.fontColor(0xFFFF8800);
                        Text.hitTestBehavior(HitTestMode.Transparent);
                        Text.zIndex(3);
                        Text.backgroundColor(0x7FFFFFFF);
                        Text.width(LayoutPolicy.fixAtIdealSize);
                    }, Text);
                    Text.pop();
                    Stack.pop();
                });
            } else {
                this.ifElseBranchUpdateFunction(1, () => {
                });
            }
        }, If);
        If.pop();
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            ForEach.create();
            const forEachItemGenFunction = (_item, rectIndex) => {
                const entry = _item;
                this.observeComponentCreation2((elmtId, isInitialRender) => {
                    Stack.create();
                    Stack.width(entry.w);
                    Stack.height(entry.h);
                    Stack.offset({
                        x: this.runtimeStates[index].offsetX + entry.x,
                        y: this.runtimeStates[index].offsetY + entry.y
                    });
                    Stack.borderWidth(2);
                    Stack.borderColor(0xFF00DDDD);
                    Stack.backgroundColor(0x3300DDDD);
                    Stack.hitTestBehavior(HitTestMode.Transparent);
                    Stack.zIndex(3);
                }, Stack);
                this.observeComponentCreation2((elmtId, isInitialRender) => {
                    Text.create(entry.label);
                    Text.fontSize(10);
                    Text.fontWeight(FontWeight.Bold);
                    Text.fontColor(0xFF00DDDD);
                }, Text);
                Text.pop();
                Stack.pop();
            };
            this.forEachUpdateFunction(elmtId, this.getAdvAreasForDebug(index), forEachItemGenFunction,
                (entry, rectIndex) => `draggable_${index}_${entry.label}_${entry.x}_${entry.y}_${entry.w}_${entry.h}`,
                true, true);
        }, ForEach);
        ForEach.pop();
    }

    initialRender() {
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            Stack.create();
            Stack.width('100%');
            Stack.height('100%');
            Stack.alignContent(Alignment.TopStart);
            Stack.hitTestBehavior(HitTestMode.Transparent);
        }, Stack);
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            ForEach.create();
            const forEachItemGenFunction = (_item, index) => {
                const config = _item;
                this.toolBarDebugOverlay.bind(this)(index);
            };
            this.forEachUpdateFunction(elmtId, this.toolbars.slice(0, this.getToolBarCount()), forEachItemGenFunction,
                (config, index) => `debug_${index}`, true, true);
        }, ForEach);
        ForEach.pop();
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            Stack.create();
            Stack.width('100%');
            Stack.height('100%');
            Stack.alignContent(Alignment.End);
        }, Stack);
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            Text.create(this.getToolBarContainerLabel());
            Text.fontSize(10);
            Text.fontWeight(FontWeight.Bold);
            Text.offset({ x: 10, y: 10 });
            Text.fontColor(0xFFFF0088);
            Text.lineHeight(14);
            Text.textAlign(TextAlign.Start);
            Text.hitTestBehavior(HitTestMode.Transparent);
            Text.zIndex(3);
            Text.backgroundColor(0x7FFFFFFF);
        }, Text);
        Text.pop();
        Stack.pop();
        Stack.pop();
    }

    updateStateVars(params) {
        if (params === undefined) {
            return;
        }
        if ('containerWidth' in params) {
            this.updateParam('containerWidth', params.containerWidth);
        }
        if ('containerHeight' in params) {
            this.updateParam('containerHeight', params.containerHeight);
        }
        if ('containerConfigs' in params) {
            this.updateParam('containerConfigs', params.containerConfigs);
        }
        if ('toolbars' in params) {
            this.updateParam('toolbars', params.toolbars);
        }
        if ('runtimeStates' in params) {
            this.updateParam('runtimeStates', params.runtimeStates);
        }
        if ('bridges' in params) {
            this.updateParam('bridges', params.bridges);
        }
    }

    rerender() {
        this.updateDirtyElements();
    }
}

__decorate([
    Param
], ToolBarContainerDebugOverlay.prototype, 'containerWidth', void 0);
__decorate([
    Param
], ToolBarContainerDebugOverlay.prototype, 'containerHeight', void 0);
__decorate([
    Param
], ToolBarContainerDebugOverlay.prototype, 'containerConfigs', void 0);
__decorate([
    Param
], ToolBarContainerDebugOverlay.prototype, 'toolbars', void 0);
__decorate([
    Param
], ToolBarContainerDebugOverlay.prototype, 'runtimeStates', void 0);
__decorate([
    Param
], ToolBarContainerDebugOverlay.prototype, 'bridges', void 0);

class HandednessAdaptationRecognizer {
    constructor(callbacks) {
        this.lastConfirmed = InteractionHand.NONE;
        this.callbacks = callbacks;
    }

    getCurrentHand() {
        return this.lastConfirmed;
    }

    updateFromTouch(touches) {
        if (touches === undefined || touches.length < 1) {
            return false;
        }
        const rawHand = touches[touches.length - 1].hand;
        const lastHand = rawHand ?? InteractionHand.NONE;
        if (lastHand === this.lastConfirmed || lastHand === InteractionHand.NONE) {
            return false;
        }
        this.lastConfirmed = lastHand;
        this.callbacks.onChange(lastHand);
        return true;
    }

    getHandednessTargetArea(currentArea, hand) {
        const isLeft = hand === InteractionHand.LEFT;
        switch (currentArea) {
            case DockArea.LEFT:
            case DockArea.RIGHT:
                return isLeft ? DockArea.LEFT : DockArea.RIGHT;
            case DockArea.TOP_LEFT:
            case DockArea.TOP_RIGHT:
            case DockArea.TOP:
                return isLeft ? DockArea.TOP_LEFT : DockArea.TOP_RIGHT;
            case DockArea.BOTTOM_LEFT:
            case DockArea.BOTTOM_RIGHT:
            case DockArea.BOTTOM:
                return isLeft ? DockArea.BOTTOM_LEFT : DockArea.BOTTOM_RIGHT;
            default:
                console.error(
                    'ToolBarContainer: Unexpected branch! HandednessAdaptationRecognizer.getHandednessTargetArea currentArea ' +
                        currentArea);
                return currentArea;
        }
    }

    reset() {
        this.lastConfirmed = InteractionHand.NONE;
    }
}

const SAFE_AREA_AVOID_GAP = 16;
const SAFE_AREA_SPRING_STIFFNESS = 228;
const SAFE_AREA_SPRING_DAMPING = 30;
let MirrorSafeAreaState = class MirrorSafeAreaState {
    constructor() {
        this.top = ToolBarSafeAreaMode.NONE;
        this.right = ToolBarSafeAreaMode.NONE;
        this.bottom = ToolBarSafeAreaMode.NONE;
        this.left = ToolBarSafeAreaMode.NONE;
    }
};
__decorate([
    Trace
], MirrorSafeAreaState.prototype, 'top', void 0);
__decorate([
    Trace
], MirrorSafeAreaState.prototype, 'right', void 0);
__decorate([
    Trace
], MirrorSafeAreaState.prototype, 'bottom', void 0);
__decorate([
    Trace
], MirrorSafeAreaState.prototype, 'left', void 0);
MirrorSafeAreaState = __decorate([
    ObservedV2
], MirrorSafeAreaState);

function getMaxToolBars() {
    return 4;
}

function getMaxDraggableToolBars() {
    return 2;
}

let ToolBarRuntimeState = class ToolBarRuntimeState {
    constructor() {
        this.state = ToolBarState.FLOATING;
        this.dockArea = DockArea.BOTTOM;
        this.direction = Axis.Horizontal;
        this.width = 0;
        this.height = 0;
        this.offsetX = 0;
        this.offsetY = 0;
        this.expectedMain = 0;
        this.expectedCross = 0;
        this.isDragging = false;
        this.dragStartPosX = 0;
        this.dragStartPosY = 0;
        this.dragOffsetX = 0;
        this.dragOffsetY = 0;
        this.lastFingerLocalX = 0;
        this.lastFingerLocalY = 0;
        this.dragVisualMinimized = false;
        this.handXScale = 1;
        this.handYScale = 1;
        this.hiddenVisibility = Visibility.Visible;
        this.hideByScroll = false;
        this.displayVisibility = Visibility.Visible;
        this.hiddenOpacity = 1;
        this.hiddenOffsetX = 0;
        this.hiddenOffsetY = 0;
        this.hideAnimTimers = [];
        this.dockAreaPriority = 0;
    }
};
__decorate([
    Trace
], ToolBarRuntimeState.prototype, 'state', void 0);
__decorate([
    Trace
], ToolBarRuntimeState.prototype, 'dockArea', void 0);
__decorate([
    Trace
], ToolBarRuntimeState.prototype, 'direction', void 0);
__decorate([
    Trace
], ToolBarRuntimeState.prototype, 'width', void 0);
__decorate([
    Trace
], ToolBarRuntimeState.prototype, 'height', void 0);
__decorate([
    Trace
], ToolBarRuntimeState.prototype, 'offsetX', void 0);
__decorate([
    Trace
], ToolBarRuntimeState.prototype, 'offsetY', void 0);
__decorate([
    Trace
], ToolBarRuntimeState.prototype, 'expectedMain', void 0);
__decorate([
    Trace
], ToolBarRuntimeState.prototype, 'expectedCross', void 0);
__decorate([
    Trace
], ToolBarRuntimeState.prototype, 'isDragging', void 0);
__decorate([
    Trace
], ToolBarRuntimeState.prototype, 'dragStartPosX', void 0);
__decorate([
    Trace
], ToolBarRuntimeState.prototype, 'dragStartPosY', void 0);
__decorate([
    Trace
], ToolBarRuntimeState.prototype, 'dragOffsetX', void 0);
__decorate([
    Trace
], ToolBarRuntimeState.prototype, 'dragOffsetY', void 0);
__decorate([
    Trace
], ToolBarRuntimeState.prototype, 'lastFingerLocalX', void 0);
__decorate([
    Trace
], ToolBarRuntimeState.prototype, 'lastFingerLocalY', void 0);
__decorate([
    Trace
], ToolBarRuntimeState.prototype, 'dragVisualMinimized', void 0);
__decorate([
    Trace
], ToolBarRuntimeState.prototype, 'handXScale', void 0);
__decorate([
    Trace
], ToolBarRuntimeState.prototype, 'handYScale', void 0);
__decorate([
    Trace
], ToolBarRuntimeState.prototype, 'hiddenVisibility', void 0);
__decorate([
    Trace
], ToolBarRuntimeState.prototype, 'displayVisibility', void 0);
__decorate([
    Trace
], ToolBarRuntimeState.prototype, 'hiddenOpacity', void 0);
__decorate([
    Trace
], ToolBarRuntimeState.prototype, 'hiddenOffsetX', void 0);
__decorate([
    Trace
], ToolBarRuntimeState.prototype, 'hiddenOffsetY', void 0);
ToolBarRuntimeState = __decorate([
    ObservedV2
], ToolBarRuntimeState);

export class ToolBarContainer extends ViewV2 {
    constructor(parent, params, __localStorage, elmtId = -1, paramsLambda, extraInfo) {
        super(parent, elmtId, extraInfo);
        this.content = 'content' in params ? params.content : undefined;
        this.initParam('toolbars', (params && 'toolbars' in params) ? params.toolbars : undefined);
        this.initParam('containerConfigs',
            (params && 'containerConfigs' in params) ? params.containerConfigs : undefined);
        this.containerWidth = 0;
        this.containerHeight = 0;
        this.runtimeStates = [];
        this.bridges = [];
        this.activeToolBarIndex = undefined;
        this.bridgeReady = [];
        this.configRefs = [];
        this.configIds = new Map();
        this.nextConfigId = 1;
        this.toolBarListInitialized = false;
        this.toolBarSyncScheduled = false;
        this.layoutOrder = [];
        this.mirrorSafeArea = new MirrorSafeAreaState();
        this.handRecognizer = new HandednessAdaptationRecognizer({
            onChange: (hand) => {
                if (this.isHandednessAdaptionEnabled()) {
                    this.applyHandednessAdjustment(0, hand);
                }
            }
        });
        this.finalizeConstruction();
    }

    resetStateVarsOnReuse(params) {
        this.content = 'content' in params ? params.content : undefined;
        this.resetParam('toolbars', (params && 'toolbars' in params) ? params.toolbars : undefined);
        this.resetParam('containerConfigs',
            (params && 'containerConfigs' in params) ? params.containerConfigs : undefined);
        this.containerWidth = 0;
        this.containerHeight = 0;
        this.runtimeStates = [];
        this.activeToolBarIndex = undefined;
        this.mirrorSafeArea = new MirrorSafeAreaState();
        this.resetComputed('toolBarConfigFingerprint');
        this.resetComputed('draggableConfigFingerprint');
        this.resetComputed('minimizeConfigFingerprint');
        this.resetMonitorsOnReuse();
    }

    getToolBarZIndex(index) {
        return index === this.activeToolBarIndex ? 2 : 1;
    }

    onAdaptToHandednessChange(mon) {
        const on = mon.value()?.now ?? HandednessAdaptationMode.NONE;
        if (on !== HandednessAdaptationMode.DEFAULT) {
            this.handRecognizer.reset();
        }
    }

    getToolBarCount() {
        return Math.min(this.toolbars.length, this.runtimeStates.length, this.bridges.length, getMaxToolBars());
    }

    getToolBarConfigKey(config) {
        let id = this.configIds.get(config);
        if (id === undefined) {
            id = this.nextConfigId++;
            this.configIds.set(config, id);
        }
        return `toolbar_${id}`;
    }

    isIndexValid(index) {
        return index >= 0 && index < this.getToolBarCount();
    }

    aboutToAppear() {
        const count = Math.min(this.toolbars.length, getMaxToolBars());
        this.runtimeStates = [];
        this.bridges = [];
        this.bridgeReady = [];
        this.configRefs = [];
        this.toolBarListInitialized = false;
        if (this.containerConfigs?.safeArea) {
            this.syncMirrorSafeArea(this.containerConfigs.safeArea);
        }
        for (let i = 0; i < count; i++) {
            this.runtimeStates.push(new ToolBarRuntimeState());
            this.bridges.push(new ToolBarContainerBridge());
            this.bridgeReady.push(false);
        }
        for (let index = 0; index < count; index++) {
            this.initRuntimeState(index);
            this.attachBridgeReady(index);
            this.bindToolBarConfig(index);
            this.setupBridgeCallbacks(index);
            this.syncBuoyBridgeState(index);
            this.configRefs.push(this.toolbars[index]);
        }
        this.toolBarListInitialized = true;
        this.initLayoutOrder();
    }

    initRuntimeState(index) {
        const config = this.toolbars[index];
        const rs = this.runtimeStates[index];
        const dockArea = config.initialParams.dockArea;
        rs.dockArea = DockAreaUtils.ALL_DOCKAREAS.includes(dockArea) ? dockArea : DockArea.BOTTOM;
        rs.state = config.initialParams.state ? config.initialParams.state : ToolBarState.FLOATING;
        const direction = DockAreaUtils.getDirectionFromDockArea(dockArea, config.initialParams.direction);
        rs.direction = direction === Axis.Horizontal || direction === Axis.Vertical ? direction : Axis.Horizontal;
    }

    attachBridgeReady(index) {
        const bridge = this.bridges[index];
        if (!bridge) {
            return;
        }
        bridge.onAccessorReady = () => {
            this.bridgeReady[index] = true;
            this.trySyncAfterAccessorsReady();
        };
    }

    trySyncAfterAccessorsReady() {
        const count = this.getToolBarCount();
        if (count <= 0) {
            return;
        }
        for (let i = 0; i < count; i++) {
            if (this.bridgeReady[i] !== true) {
                return;
            }
        }
        this.syncAllToolBarLayouts(ToolBarLayoutChangeReason.INIT);
    }

    bindToolBarConfig(index) {
        const config = this.toolbars[index];
        config.controller?.__bindToToolBar((area, direction) => this.doSetDock(index, area, direction),
            () => this.doPin(index), () => this.doUnpin(index), () => this.doMinimize(index),
            () => this.doRestore(index), () => this.doGetState(index), () => this.doGetDockArea(index),
            () => this.doGetDirection(index));
        config.hideController?.__bindToToolBar(() => this.runtimeStates[index].hiddenVisibility,
            (slide) => this.setToolBarHiddenVisibility(index, Visibility.Hidden, slide),
            (slide) => this.setToolBarHiddenVisibility(index, Visibility.Visible, slide), () => this.doGetState(index),
            () => this.doGetDirection(index));
    }

    scheduleToolBarReconcile() {
        if (this.toolBarSyncScheduled) {
            return;
        }
        this.toolBarSyncScheduled = true;
        setTimeout(() => {
            this.toolBarSyncScheduled = false;
            this.reconcileToolBars();
        }, 0);
    }

    get toolBarConfigFingerprint() {
        let fingerprint = '';
        for (let i = 0; i < this.toolbars.length; i++) {
            fingerprint += `${i}:${this.getToolBarConfigKey(this.toolbars[i])};`;
        }
        return fingerprint;
    }

    onToolBarConfigFingerprintChange() {
        this.scheduleToolBarReconcile();
    }

    onToolbarsChange() {
        this.scheduleToolBarReconcile();
    }

    onToolbarsLengthChange() {
        this.scheduleToolBarReconcile();
    }

    reconcileToolBars() {
        if (!this.toolBarListInitialized) {
            return;
        }
        const target = Math.min(this.toolbars.length, getMaxToolBars());
        const oldRefs = this.configRefs;
        const oldStates = this.runtimeStates.slice();
        const oldBridges = this.bridges.slice();
        const oldReady = this.bridgeReady.slice();
        for (let i = 0; i < oldRefs.length; i++) {
            const oldConfig = oldRefs[i];
            if (oldConfig !== undefined && this.toolbars.indexOf(oldConfig) < 0) {
                oldConfig.controller?.__bindToToolBar();
                oldConfig.hideController?.__bindToToolBar();
            }
        }
        const nextStates = [];
        const nextBridges = [];
        const nextReady = [];
        const newConfigs = [];
        const usedConfigs = [];
        const usedBridges = [];
        for (let i = 0; i < oldRefs.length; i++) {
            usedConfigs.push(false);
            usedBridges.push(false);
        }
        for (let i = 0; i < target; i++) {
            const config = this.toolbars[i];
            let oldIndex = -1;
            for (let j = 0; j < oldRefs.length; j++) {
                if (!usedConfigs[j] && oldRefs[j] === config) {
                    oldIndex = j;
                    break;
                }
            }
            if (oldIndex >= 0) {
                usedConfigs[oldIndex] = true;
                nextStates.push(oldStates[oldIndex]);
                if (!usedBridges[oldIndex]) {
                    usedBridges[oldIndex] = true;
                    nextBridges.push(oldBridges[oldIndex]);
                    nextReady.push(oldReady[oldIndex]);
                } else {
                    nextBridges.push(new ToolBarContainerBridge());
                    nextReady.push(false);
                }
                newConfigs.push(false);
            } else {
                nextStates.push(new ToolBarRuntimeState());
                let bridgeIndex = -1;
                for (let j = 0; j < oldBridges.length; j++) {
                    if (!usedBridges[j]) {
                        bridgeIndex = j;
                        break;
                    }
                }
                if (bridgeIndex >= 0) {
                    usedBridges[bridgeIndex] = true;
                    nextBridges.push(oldBridges[bridgeIndex]);
                    nextReady.push(oldReady[bridgeIndex]);
                } else {
                    nextBridges.push(new ToolBarContainerBridge());
                    nextReady.push(false);
                }
                newConfigs.push(true);
            }
        }
        for (let i = 0; i < oldRefs.length; i++) {
            if (!usedConfigs[i]) {
                this.clearToolBarHiddenAnimation(i);
                if (oldStates[i].isDragging) {
                    oldRefs[i]?.callbacks?.onDragEnd?.();
                }
            }
        }
        const activeConfig = this.activeToolBarIndex !== undefined ? oldRefs[this.activeToolBarIndex] : undefined;
        this.runtimeStates = nextStates;
        this.bridges = nextBridges;
        this.bridgeReady = nextReady;
        for (let i = 0; i < target; i++) {
            if (newConfigs[i]) {
                this.initRuntimeState(i);
            }
            this.attachBridgeReady(i);
            this.bindToolBarConfig(i);
            this.setupBridgeCallbacks(i);
            this.syncBuoyBridgeState(i);
        }
        this.configRefs = this.toolbars.slice(0, target);
        this.initLayoutOrder();
        this.activeToolBarIndex = activeConfig !== undefined ? this.configRefs.indexOf(activeConfig) : undefined;
        if (this.activeToolBarIndex !== undefined && this.activeToolBarIndex < 0) {
            this.activeToolBarIndex = undefined;
        }
        this.trySyncAfterAccessorsReady();
    }

    aboutToDisappear() {
        for (let i = 0; i < this.configRefs.length; i++) {
            const config = this.configRefs[i];
            config.controller?.__bindToToolBar();
            config.hideController?.__bindToToolBar();
        }
        for (let i = 0; i < this.runtimeStates.length; i++) {
            this.clearToolBarHiddenAnimation(i);
            const rs = this.runtimeStates[i];
            rs.isDragging = false;
            rs.dragVisualMinimized = false;
            rs.dragOffsetX = 0;
            rs.dragOffsetY = 0;
        }
        this.activeToolBarIndex = undefined;
    }

    ensureHideControllerVisibility(index, dir) {
        const controller = this.toolbars[index].hideController;
        if (!(controller instanceof ToolBarScrollController)) {
            return;
        }
        const mode = controller.getEffectiveHideMode();
        if (mode === ToolBarHideMode.DEFAULT) {
            return;
        }
        const rs = this.runtimeStates[index];
        const isWithMini = mode === ToolBarHideMode.SCROLL_UP_WITHMINI ||
            mode === ToolBarHideMode.SCROLL_DOWN_WITHMINI;
        const unsupported = dir === Axis.Vertical || (rs.state === ToolBarState.MINIMIZED && !isWithMini);
        if (unsupported && rs.hiddenVisibility !== Visibility.Visible && rs.hideByScroll) {
            this.setToolBarHiddenVisibility(index, Visibility.Visible, false);
        }
    }

    setToolBarHiddenVisibility(index, visibility, slide = false) {
        const rs = this.runtimeStates[index];
        if (visibility === rs.hiddenVisibility) {
            if (visibility === Visibility.Visible && rs.displayVisibility !== Visibility.Visible) {
                this.playToolBarShowAnimation(index, slide);
            } else if (visibility === Visibility.Hidden && !slide) {
                rs.hideByScroll = false;
            }
            return;
        }
        rs.hiddenVisibility = visibility;
        rs.hideByScroll = visibility === Visibility.Hidden ? slide : false;
        if (visibility === Visibility.Visible) {
            this.playToolBarShowAnimation(index, slide);
        } else {
            this.playToolBarHideAnimation(index, slide);
        }
    }

    clearToolBarHiddenAnimation(index) {
        const rs = this.runtimeStates[index];
        for (let i = 0; i < rs.hideAnimTimers.length; i++) {
            clearTimeout(rs.hideAnimTimers[i]);
        }
        rs.hideAnimTimers = [];
    }

    getHiddenAnimCurve() {
        return curves.interpolatingSpring(0, 1, HIDE_ANIM_SPRING_STIFFNESS, HIDE_ANIM_SPRING_DAMPING);
    }

    getHiddenAnimTempo() {
        return this.containerConfigs?.debugAnimationMode === true ? 0.05 : 1;
    }

    getHiddenPhaseDelay(durationMs) {
        return Math.max(1, Math.round(durationMs * this.getHiddenAnimTempo()));
    }

    playToolBarShowAnimation(index, slide) {
        this.clearToolBarHiddenAnimation(index);
        const rs = this.runtimeStates[index];
        const bridge = this.bridges[index];
        const horizontal = this.getEffectiveDirection(index) === Axis.Horizontal;
        const crossSize = Math.max(1, horizontal ? rs.height : rs.width);
        const leftSide = rs.dockArea === DockArea.LEFT || rs.dockArea === DockArea.TOP_LEFT ||
            rs.dockArea === DockArea.BOTTOM_LEFT;
        const topSide = rs.dockArea === DockArea.TOP || rs.dockArea === DockArea.TOP_LEFT ||
            rs.dockArea === DockArea.TOP_RIGHT;
        const sign = leftSide ? -1 : 1;
        const midOffsetX = slide && !horizontal ? sign * HIDE_ANIM_SLIDE_RATIO * crossSize : 0;
        const midOffsetY = slide && horizontal
            ? (topSide ? HIDE_ANIM_SLIDE_RATIO : -HIDE_ANIM_SLIDE_RATIO) * crossSize : 0;
        rs.displayVisibility = Visibility.Visible;
        Context.animateTo({
            duration: HIDE_ANIM_PHASE_MS,
            tempo: this.getHiddenAnimTempo(),
            curve: this.getHiddenAnimCurve()
        }, () => {
            rs.hiddenOpacity = 1;
            rs.hiddenOffsetX = midOffsetX;
            rs.hiddenOffsetY = midOffsetY;
            if (bridge) {
                bridge.animScaleX = horizontal ? HIDE_ANIM_SCALE_X : HIDE_ANIM_SCALE_Y;
                bridge.animScaleY = horizontal ? HIDE_ANIM_SCALE_Y : HIDE_ANIM_SCALE_X;
            }
        });
        const phaseTimer = setTimeout(() => {
            Context.animateTo({
                duration: HIDE_ANIM_PHASE_MS,
                tempo: this.getHiddenAnimTempo(),
                curve: this.getHiddenAnimCurve()
            }, () => {
                rs.hiddenOpacity = 1;
                rs.hiddenOffsetX = 0;
                rs.hiddenOffsetY = 0;
                if (bridge) {
                    bridge.animScaleX = 1;
                    bridge.animScaleY = 1;
                }
            });
        }, this.getHiddenPhaseDelay(HIDE_ANIM_PHASE_MS));
        rs.hideAnimTimers.push(phaseTimer);
    }

    playToolBarHideAnimation(index, slide) {
        this.clearToolBarHiddenAnimation(index);
        const rs = this.runtimeStates[index];
        const bridge = this.bridges[index];
        const horizontal = this.getEffectiveDirection(index) === Axis.Horizontal;
        const crossSize = Math.max(1, horizontal ? rs.height : rs.width);
        const leftSide = rs.dockArea === DockArea.LEFT || rs.dockArea === DockArea.TOP_LEFT ||
            rs.dockArea === DockArea.BOTTOM_LEFT;
        const topSide = rs.dockArea === DockArea.TOP || rs.dockArea === DockArea.TOP_LEFT ||
            rs.dockArea === DockArea.TOP_RIGHT;
        const sign = leftSide ? -1 : 1;
        const midOffsetX = slide && !horizontal ? sign * HIDE_ANIM_SLIDE_RATIO * crossSize : 0;
        const midOffsetY = slide && horizontal
            ? (topSide ? HIDE_ANIM_SLIDE_RATIO : -HIDE_ANIM_SLIDE_RATIO) * crossSize : 0;
        const finalOffsetX = slide && !horizontal ? sign * -1 * crossSize : 0;
        const finalOffsetY = slide && horizontal ? (topSide ? -crossSize : crossSize) : 0;
        Context.animateTo({
            duration: HIDE_ANIM_PHASE_MS,
            tempo: this.getHiddenAnimTempo(),
            curve: this.getHiddenAnimCurve()
        }, () => {
            rs.hiddenOpacity = 1;
            rs.hiddenOffsetX = midOffsetX;
            rs.hiddenOffsetY = midOffsetY;
            if (bridge) {
                bridge.animScaleX = horizontal ? HIDE_ANIM_SCALE_X : HIDE_ANIM_SCALE_Y;
                bridge.animScaleY = horizontal ? HIDE_ANIM_SCALE_Y : HIDE_ANIM_SCALE_X;
            }
        });
        const phaseTimer = setTimeout(() => {
            Context.animateTo({
                duration: HIDE_ANIM_PHASE_MS,
                tempo: this.getHiddenAnimTempo(),
                curve: this.getHiddenAnimCurve()
            }, () => {
                rs.hiddenOpacity = 0;
                rs.hiddenOffsetX = finalOffsetX;
                rs.hiddenOffsetY = finalOffsetY;
                if (bridge) {
                    bridge.animScaleX = HIDE_ANIM_SCALE_END;
                    bridge.animScaleY = HIDE_ANIM_SCALE_END;
                }
            });
            const finishTimer = setTimeout(() => {
                if (rs.hiddenVisibility !== Visibility.Visible) {
                    rs.displayVisibility = Visibility.Hidden;
                }
            }, this.getHiddenPhaseDelay(HIDE_ANIM_FINISH_DELAY_MS));
            rs.hideAnimTimers.push(finishTimer);
        }, this.getHiddenPhaseDelay(HIDE_ANIM_PHASE_MS));
        rs.hideAnimTimers.push(phaseTimer);
    }

    setupBridgeCallbacks(index) {
        const bridge = this.bridges[index];
        if (!bridge) {
            return;
        }
        bridge.onDragStart = () => {
            const rs = this.runtimeStates[index];
            if (!this.isDraggable(index) || this.hasOtherDragging(index)) {
                return;
            }
            rs.isDragging = true;
            rs.dragStartPosX = rs.offsetX + rs.lastFingerLocalX;
            rs.dragStartPosY = rs.offsetY + rs.lastFingerLocalY;
            rs.dragOffsetX = 0;
            rs.dragOffsetY = 0;
            const buoySize = this.getBuoyIconSize(index);
            const con =
                ToolBarPositionUtils.getContainerRectWithDockOffsetApplied(this.containerWidth, this.containerHeight,
                    this.containerConfigs?.dockOffset);
            const startRect = ToolBarPositionUtils.clampToolBarRect(
                new ToolBarRect(rs.dragStartPosX - buoySize / 2, rs.dragStartPosY - buoySize / 2, buoySize, buoySize),
                con);
            rs.offsetX = startRect.x;
            rs.offsetY = startRect.y;
            this.activeToolBarIndex = index;
            Context.animateTo({
                duration: AnimateUtils.getMoveSpringDuration(),
                tempo: (this.containerConfigs?.debugAnimationMode === true ? 0.05 : 1),
                curve: this.getBuoySpringCurve()
            }, () => {
                rs.dragVisualMinimized = true;
                this.syncAllToolBarLayouts(ToolBarLayoutChangeReason.DRAG_START);
            });
            this.toolbars[index].callbacks?.onDragStart?.();
        };
        bridge.onDragUpdate = (offsetX, offsetY) => {
            const rs = this.runtimeStates[index];
            if (!rs.isDragging) {
                return;
            }
            rs.dragOffsetX = offsetX;
            rs.dragOffsetY = offsetY;
            const buoySize = this.getBuoyIconSize(index);
            const con =
                ToolBarPositionUtils.getContainerRectWithDockOffsetApplied(this.containerWidth, this.containerHeight,
                    this.containerConfigs?.dockOffset);
            const rct = ToolBarPositionUtils.clampToolBarRect(
                new ToolBarRect(rs.dragStartPosX + rs.dragOffsetX - buoySize / 2,
                    rs.dragStartPosY + rs.dragOffsetY - buoySize / 2, buoySize, buoySize), con);
            rs.offsetX = rct.x;
            rs.offsetY = rct.y;
            this.toolbars[index].callbacks?.onDrag?.(rs.offsetX, rs.offsetY);
        };
        bridge.onDragEnd = (offsetX, offsetY) => {
            const rs = this.runtimeStates[index];
            if (!rs.isDragging) {
                return;
            }
            const snapRefX = rs.dragStartPosX + offsetX;
            const snapRefY = rs.dragStartPosY + offsetY;
            this.toolbars[index].callbacks?.onDragEnd?.();
            rs.isDragging = false;
            rs.dragOffsetX = 0;
            rs.dragOffsetY = 0;
            this.snapToDropZone(index, snapRefX, snapRefY);
        };
        bridge.onDragCancel = () => {
            this.abortDragSession(index);
        };
        bridge.onBuoyTap = () => {
            if (!this.isDraggable(index)) {
                return;
            }
            this.doRestore(index, true);
        };
        bridge.updateAxisConfigChange = () => {
            this.moveLayoutOrderByState(index, false);
            this.syncAllToolBarLayouts(ToolBarLayoutChangeReason.ADV_AREA_CHANGE);
        };
        bridge.onGroupResizeEnd = () => {
            this.syncAllToolBarLayouts(ToolBarLayoutChangeReason.ADV_AREA_CHANGE);
        };
    }

    updateToolBarExpectedAxis(index) {
        const rs = this.runtimeStates[index];
        const horizontal = this.getEffectiveDirection(index) === Axis.Horizontal;
        const bridge = this.bridges[index];
        if (!bridge || !bridge.getEffectiveMainAxisVp || !bridge.getEffectiveCrossAxisVp) {
            return;
        }
        rs.expectedMain = bridge.getEffectiveMainAxisVp(horizontal ? this.containerWidth : this.containerHeight);
        rs.expectedCross = bridge.getEffectiveCrossAxisVp(horizontal ? this.containerHeight : this.containerWidth);
    }

    getBuoySpringCurve() {
        return curves.interpolatingSpring(0, 1, BUOY_ANIM_SPRING_STIFFNESS, BUOY_ANIM_SPRING_DAMPING);
    }

    getMoveSpringCurve() {
        return curves.interpolatingSpring(HANDEDNESS_SPRING_VELOCITY, HANDEDNESS_SPRING_MASS, HANDEDNESS_STIFFNESS,
            HANDEDNESS_DAMPING);
    }

    isHandednessAdaptionEnabled() {
        if (this.containerConfigs?.adaptToHandedness === undefined ||
            this.containerConfigs.adaptToHandedness === HandednessAdaptationMode.NONE) {
            return false;
        }
        if (this.getToolBarCount() !== 1) {
            return false;
        }
        if (this.containerWidth <= 600) {
            return false;
        }
        return this.containerConfigs.adaptToHandedness === HandednessAdaptationMode.DEFAULT;
    }

    applyHandednessAdjustment(index, hand) {
        const rs = this.runtimeStates[index];
        if (!rs || rs.state === ToolBarState.FIXED || rs.isDragging) {
            return;
        }
        const currentArea = rs.dockArea;
        const targetArea = this.handRecognizer.getHandednessTargetArea(currentArea, hand);
        if (targetArea === currentArea) {
            return;
        }
        const springCurve =
            curves.interpolatingSpring(HANDEDNESS_SPRING_VELOCITY, HANDEDNESS_SPRING_MASS, HANDEDNESS_STIFFNESS,
                HANDEDNESS_DAMPING);
        Context.animateTo({
            duration: HANDEDNESS_SCALE_DURATION,
            tempo: (this.containerConfigs?.debugAnimationMode === true ? 0.05 : 1),
            curve: springCurve
        }, () => {
            this.updateToolBarState(index, undefined, targetArea, undefined);
        });
        Context.animateTo({
            duration: HANDEDNESS_SCALE_DURATION,
            tempo: (this.containerConfigs?.debugAnimationMode === true ? 0.05 : 1),
            curve: springCurve
        }, () => {
            rs.handXScale = HANDEDNESS_ITEM_X_SCALE;
            rs.handYScale = HANDEDNESS_ITEM_Y_SCALE;
        });
        setTimeout(() => {
            Context.animateTo({
                duration: HANDEDNESS_SCALE_DURATION,
                tempo: (this.containerConfigs?.debugAnimationMode === true ? 0.05 : 1),
                curve: springCurve
            }, () => {
                rs.handXScale = HANDEDNESS_NORMAL_SCALE;
                rs.handYScale = HANDEDNESS_NORMAL_SCALE;
            });
        }, HANDEDNESS_SCALE_DURATION);
    }

    isFixed(index) {
        return this.runtimeStates[index].state === ToolBarState.FIXED;
    }

    isFloating(index) {
        return this.runtimeStates[index].state === ToolBarState.FLOATING;
    }

    isMinimized(index) {
        return this.runtimeStates[index].state === ToolBarState.MINIMIZED;
    }

    isDraggable(index) {
        if (this.runtimeStates[index].state === ToolBarState.FIXED) {
            return false;
        }
        if (this.getToolBarCount() > getMaxDraggableToolBars()) {
            return false;
        }
        return this.toolbars[index].floatingConfigs?.draggable ?? true;
    }

    hasOtherDragging(index) {
        const count = this.getToolBarCount();
        for (let i = 0; i < count; i++) {
            if (i !== index && this.runtimeStates[i].isDragging) {
                return true;
            }
        }
        return false;
    }

    isEdgeOccupiedByOther(index, area, dir) {
        const targetEdge = DockAreaUtils.getBelongingEdgeDockArea(area, dir);
        for (let i = 0; i < this.runtimeStates.length; i++) {
            const rs = this.runtimeStates[i];
            if (i === index || rs.state === ToolBarState.MINIMIZED && DockAreaUtils.isCorner(rs.dockArea) ||
                rs.isDragging) {
                continue;
            }
            if (DockAreaUtils.getBelongingEdgeDockArea(rs.dockArea, rs.direction) === targetEdge) {
                return true;
            }
        }
        return false;
    }

    isAreaOccupiedByOther(index, area) {
        for (let i = 0; i < this.runtimeStates.length; i++) {
            if (i === index) {
                continue;
            }
            const other = this.runtimeStates[i];
            if (!other.isDragging && other.dockArea === area) {
                return true;
            }
        }
        return false;
    }

    getDockAreas(index) {
        return this.toolbars[index].floatingConfigs?.dockAreas ?? DockAreaUtils.ALL_DOCKAREAS;
    }

    getEffectiveDirection(index) {
        return DockAreaUtils.getDirectionFromDockArea(this.runtimeStates[index].dockArea,
            this.runtimeStates[index].direction);
    }

    collectClaims(index) {
        const rs = this.runtimeStates[index];
        if (rs.state === ToolBarState.MINIMIZED) {
            const buoyRect =
                ToolBarPositionUtils.getToolBarRectForDockMinimized(this.containerWidth, this.containerHeight,
                    this.getBuoyIconSize(index), rs.dockArea, this.containerConfigs?.dockOffset);
            return [buoyRect];
        }
        const result = [];
        const areas = this.bridges[index]?.getAdvAreaRects() ?? [];
        for (let i = 0; i < areas.length; i++) {
            const r = areas[i];
            if (r.w > 0 && r.h > 0) {
                result.push(new ToolBarRect(rs.offsetX + r.x, rs.offsetY + r.y, r.w, r.h));
            }
        }
        if (result.length === 0 && rs.width > 0 && rs.height > 0) {
            result.push(new ToolBarRect(rs.offsetX, rs.offsetY, rs.width, rs.height));
        }
        return result;
    }

    getContentSpan(index, dir, baseRect) {
        const bound = this.bridges[index]?.getAdvAreaBound?.(dir) ?? [0, 0];
        let contentMin = 0;
        let contentMax = dir === Axis.Horizontal ? baseRect.w : baseRect.h;
        if (bound[1] > bound[0]) {
            contentMin = bound[0];
            contentMax = bound[1];
        }
        const boxStart = dir === Axis.Horizontal ? baseRect.x : baseRect.y;
        const boxEnd = boxStart + (dir === Axis.Horizontal ? baseRect.w : baseRect.h);
        const start = Math.max(boxStart, Math.min(boxEnd, boxStart + contentMin));
        const end = Math.max(start, Math.min(boxEnd, boxStart + contentMax));
        return [start, end];
    }

    getOccupiedPadding(index, dir) {
        const rs = this.runtimeStates[index];
        const baseRect = ToolBarPositionUtils.getToolBarRectForDockExpanded(this.containerWidth, this.containerHeight,
            rs.expectedMain, rs.expectedCross, rs.dockArea, dir, this.containerConfigs?.dockOffset);
        if (baseRect.w <= 0 || baseRect.h <= 0) {
            return new ToolBarDockOffset(0, 0, 0, 0);
        }
        const contentSpan = this.getContentSpan(index, dir, baseRect);
        const contentStart = contentSpan[0];
        const contentEnd = contentSpan[1];
        const base = ToolBarPositionUtils.getEffectiveDockOffset(this.containerWidth, this.containerHeight,
            this.containerConfigs?.dockOffset);
        const gutter = ToolBarPositionUtils.getEffectiveGutter(this.containerWidth, this.containerConfigs?.gutter);
        const band = baseRect.inflate(gutter);
        const selfPos = this.layoutOrder.indexOf(index);
        const selfEdge = DockAreaUtils.getBelongingEdgeDockArea(rs.dockArea, dir);
        let l = 0;
        let r = 0;
        let t = 0;
        let b = 0;
        for (let j = 0; j < this.runtimeStates.length; j++) {
            if (j === index) {
                continue;
            }
            const other = this.runtimeStates[j];
            if (other.isDragging) {
                continue;
            }
            if (selfPos >= 0 && this.layoutOrder.indexOf(j) > selfPos) {
                continue;
            }
            if (other.state !== ToolBarState.MINIMIZED &&
                DockAreaUtils.getBelongingEdgeDockArea(other.dockArea, this.getEffectiveDirection(j)) === selfEdge) {
                continue;
            }
            const otherClaims = this.collectClaims(j);
            for (let c = 0; c < otherClaims.length; c++) {
                const claim = otherClaims[c];
                if (!claim.intersects(band)) {
                    continue;
                }
                const claimStart = dir === Axis.Horizontal ? claim.x : claim.y;
                const claimSize = dir === Axis.Horizontal ? claim.w : claim.h;
                if (claimStart + claimSize + gutter < contentStart || claimStart - gutter > contentEnd) {
                    continue;
                }
                if (dir === Axis.Horizontal) {
                    const leftExtra = claimStart + claimSize + gutter - base.left;
                    const rightExtra = this.containerWidth - base.right - claimStart + gutter;
                    if (leftExtra <= rightExtra) {
                        l = Math.max(l, leftExtra);
                    } else {
                        r = Math.max(r, rightExtra);
                    }
                } else {
                    const topExtra = claimStart + claimSize + gutter - base.top;
                    const bottomExtra = this.containerHeight - base.bottom - claimStart + gutter;
                    if (topExtra <= bottomExtra) {
                        t = Math.max(t, topExtra);
                    } else {
                        b = Math.max(b, bottomExtra);
                    }
                }
            }
        }
        return new ToolBarDockOffset(Math.max(0, t), Math.max(0, b), Math.max(0, l), Math.max(0, r));
    }

    initLayoutOrder() {
        const priority = [
            DockArea.BOTTOM, DockArea.BOTTOM_LEFT, DockArea.BOTTOM_RIGHT,
            DockArea.LEFT, DockArea.RIGHT, DockArea.TOP_LEFT, DockArea.TOP_RIGHT, DockArea.TOP
        ];
        const indices = [];
        for (let i = 0; i < this.runtimeStates.length; i++) {
            this.runtimeStates[i].dockAreaPriority = priority.indexOf(this.runtimeStates[i].dockArea);
            indices.push(i);
        }
        indices.sort((a, b) => {
            const ma = this.runtimeStates[a].state === ToolBarState.MINIMIZED ? 0 : 1;
            const mb = this.runtimeStates[b].state === ToolBarState.MINIMIZED ? 0 : 1;
            if (ma !== mb) {
                return ma - mb;
            }
            return this.runtimeStates[a].dockAreaPriority - this.runtimeStates[b].dockAreaPriority;
        });
        this.layoutOrder = indices;
    }

    moveLayoutOrderByState(index, toFront) {
        const front = toFront ?? this.runtimeStates[index].state === ToolBarState.MINIMIZED;
        const pos = this.layoutOrder.indexOf(index);
        if (pos >= 0) {
            this.layoutOrder.splice(pos, 1);
        }
        if (front) {
            this.layoutOrder.unshift(index);
        } else {
            this.layoutOrder.push(index);
        }
    }

    syncBuoyBridgeState(index) {
        const bridge = this.bridges[index];
        if (!bridge) {
            return;
        }
        const rs = this.runtimeStates[index];
        const minimizeConfigs = this.toolbars[index].floatingConfigs?.minimizeConfigs;
        const icon = minimizeConfigs?.icon;
        bridge.buoyMinimized = rs.state === ToolBarState.MINIMIZED;
        bridge.buoyDragging = rs.dragVisualMinimized;
        bridge.buoyVisible = bridge.buoyMinimized || bridge.buoyDragging;
        bridge.buoyDraggable = this.isDraggable(index);
        bridge.buoySizeVp = this.getBuoyIconSize(index);
        bridge.buoyIconSizeVp = this.getBuoyIconContentSize(index);
        bridge.buoyIcon = icon !== undefined && !(icon instanceof SymbolGlyphModifier) ? icon : undefined;
        bridge.buoySymbolModifier = icon instanceof SymbolGlyphModifier ? icon : undefined;
        bridge.buoyIconColor = minimizeConfigs?.iconColor;
        bridge.buoyText = minimizeConfigs?.text;
        bridge.buoyTextColor = minimizeConfigs?.textColor;
        bridge.buoyHasBuilder = minimizeConfigs?.builder !== undefined;
        bridge.buoyBuilder = minimizeConfigs?.builder;
        bridge.setGroupFade?.(bridge.buoyVisible);
    }

    syncToolBarSizeForDirection(index, dir) {
        const rs = this.runtimeStates[index];
        this.updateToolBarExpectedAxis(index);
        const baseLimit =
            ToolBarPositionUtils.getContainerRectWithDockOffsetApplied(this.containerWidth, this.containerHeight,
                this.containerConfigs?.dockOffset);
        let occupy = new ToolBarDockOffset(0, 0, 0, 0);
        if (rs.state !== ToolBarState.MINIMIZED) {
            const tw = Math.min(dir === Axis.Horizontal ? rs.expectedMain : rs.expectedCross, baseLimit.w);
            const th = Math.min(dir === Axis.Horizontal ? rs.expectedCross : rs.expectedMain, baseLimit.h);
            this.bridges[index]?.setConstraintMaxSize?.(tw, th);
            this.bridges[index]?.updateComputedAdvAreaRects?.(this.containerWidth, this.containerHeight);
            occupy = this.getOccupiedPadding(index, dir);
        }
        const limit =
            ToolBarPositionUtils.getContainerRectWithDockOffsetApplied(this.containerWidth, this.containerHeight,
                this.containerConfigs?.dockOffset, dir, occupy);
        rs.width = Math.min(dir === Axis.Horizontal ? rs.expectedMain : rs.expectedCross, limit.w);
        rs.height = Math.min(dir === Axis.Horizontal ? rs.expectedCross : rs.expectedMain, limit.h);
        this.bridges[index]?.setConstraintMaxSize?.(rs.width, rs.height);
        this.bridges[index]?.updateComputedAdvAreaRects?.(this.containerWidth, this.containerHeight);
    }

    syncAllToolBarLayouts(reason = ToolBarLayoutChangeReason.COMMAD) {
        if (this.containerWidth <= 0 || this.containerHeight <= 0) {
            return;
        }
        if (reason === ToolBarLayoutChangeReason.INIT) {
            this.initLayoutOrder();
        }
        const baseLimit =
            ToolBarPositionUtils.getContainerRectWithDockOffsetApplied(this.containerWidth, this.containerHeight,
                this.containerConfigs?.dockOffset);
        const order = this.layoutOrder.slice();
        for (let k = 0; k < order.length; k++) {
            const i = order[k];
            const rs = this.runtimeStates[i];
            this.syncBuoyBridgeState(i);
            let occupy = new ToolBarDockOffset(0, 0, 0, 0);
            this.updateToolBarExpectedAxis(i);
            const dir = this.getEffectiveDirection(i);
            this.bridges[i]?.setDirection?.(dir);
            this.ensureHideControllerVisibility(i, dir);
            this.bridges[i]?.setAdvAreaAlign?.(DockAreaUtils.getDockAreaAdvAlign(rs.dockArea, dir));
            if (rs.state !== ToolBarState.MINIMIZED) {
                const tw = Math.min(dir === Axis.Horizontal ? rs.expectedMain : rs.expectedCross, baseLimit.w);
                const th = Math.min(dir === Axis.Horizontal ? rs.expectedCross : rs.expectedMain, baseLimit.h);
                this.bridges[i]?.setConstraintMaxSize?.(tw, th);
                this.bridges[i]?.updateComputedAdvAreaRects?.(this.containerWidth, this.containerHeight);
                occupy = this.getOccupiedPadding(i, dir);
            }
            const limit =
                ToolBarPositionUtils.getContainerRectWithDockOffsetApplied(this.containerWidth, this.containerHeight,
                    this.containerConfigs?.dockOffset, dir, occupy);
            rs.width = Math.min(dir === Axis.Horizontal ? rs.expectedMain : rs.expectedCross, limit.w);
            rs.height = Math.min(dir === Axis.Horizontal ? rs.expectedCross : rs.expectedMain, limit.h);
            this.bridges[i]?.setConstraintMaxSize?.(rs.width, rs.height);
            this.setToolBarPositionToDock(i, occupy);
            this.bridges[i]?.updateComputedAdvAreaRects?.(this.containerWidth, this.containerHeight);
        }
    }

    updateToolBarState(index, state, area, direction) {
        const config = this.toolbars[index];
        const rs = this.runtimeStates[index];
        const stateUpdated = state !== undefined ? state !== rs.state : false;
        const wasMinimized = rs.state === ToolBarState.MINIMIZED;
        const dockUpdated = (area !== undefined ? area !== rs.dockArea : false) ||
            (direction !== undefined ? direction !== rs.direction : false);
        rs.state = state ?? rs.state;
        rs.dockArea = area ?? rs.dockArea;
        rs.direction = direction ?? rs.direction;
        this.bridges[index].isFixedState = rs.state === ToolBarState.FIXED;
        if (dockUpdated || (stateUpdated && (wasMinimized || rs.state === ToolBarState.MINIMIZED))) {
            this.moveLayoutOrderByState(index);
        }
        this.syncAllToolBarLayouts(ToolBarLayoutChangeReason.COMMAD);
        if (stateUpdated) {
            config.callbacks?.onStateChange?.(rs.state);
        }
        if (dockUpdated) {
            config.callbacks?.onDock?.(rs.dockArea, rs.direction);
        }
    }

    setToolBarPositionToDock(index, occupy) {
        const rs = this.runtimeStates[index];
        if (rs.isDragging) {
            return;
        }
        const rct = this.getCurrentPosition(index, occupy);
        rs.offsetX = rct.x;
        rs.offsetY = rct.y;
    }

    abortDragSession(index) {
        const rs = this.runtimeStates[index];
        if (!rs.isDragging) {
            return;
        }
        rs.isDragging = false;
        rs.dragOffsetX = 0;
        rs.dragOffsetY = 0;
        rs.dragVisualMinimized = false;
        this.toolbars[index].callbacks?.onDragEnd?.();
        this.moveLayoutOrderByState(index);
        Context.animateTo({
            duration: AnimateUtils.getMoveSpringDuration(),
            tempo: (this.containerConfigs?.debugAnimationMode === true ? 0.05 : 1),
            curve: this.getBuoySpringCurve()
        }, () => {
            this.syncAllToolBarLayouts(ToolBarLayoutChangeReason.DRAG_CANCEL);
        });
    }

    getCurrentPosition(index, occupy) {
        const rs = this.runtimeStates[index];
        const cw = this.containerWidth;
        const ch = this.containerHeight;
        const buoySize = this.getBuoyIconSize(index);
        if (this.isMinimized(index)) {
            return ToolBarPositionUtils.getToolBarRectForDockMinimized(cw, ch, buoySize, rs.dockArea,
                this.containerConfigs?.dockOffset);
        } else {
            const dir = this.getEffectiveDirection(index);
            const main = dir === Axis.Horizontal ? rs.width : rs.height;
            const cross = dir === Axis.Horizontal ? rs.height : rs.width;
            return ToolBarPositionUtils.getToolBarRectForDockExpanded(cw, ch, main, cross, rs.dockArea, dir,
                this.containerConfigs?.dockOffset, occupy);
        }
    }

    transitionToState(index, newState) {
        const rs = this.runtimeStates[index];
        if (newState === rs.state) {
            return;
        }
        const needsAnimation = newState === ToolBarState.MINIMIZED || rs.state === ToolBarState.MINIMIZED;
        const applyState = () => {
            this.updateToolBarState(index, newState, undefined, undefined);
        };
        if (needsAnimation) {
            Context.animateTo({
                duration: AnimateUtils.getMoveSpringDuration(),
                tempo: (this.containerConfigs?.debugAnimationMode === true ? 0.05 : 1),
                curve: this.getBuoySpringCurve()
            }, applyState);
        } else {
            applyState();
        }
    }

    doSetDock(index, area, direction) {
        if (!DockAreaUtils.ALL_DOCKAREAS.includes(area)) {
            return;
        }
        if (direction !== undefined && direction !== Axis.Horizontal && direction !== Axis.Vertical) {
            return;
        }
        const rs = this.runtimeStates[index];
        const dir =
            DockAreaUtils.isCorner(area) ? direction ?? rs.direction : DockAreaUtils.getDirectionFromDockArea(area);
        if (rs.dockArea === area && this.getEffectiveDirection(index) === dir) {
            return;
        }
        this.abortDragSession(index);
        this.activeToolBarIndex = index;
        Context.animateTo({
            duration: AnimateUtils.getMoveSpringDuration(),
            tempo: (this.containerConfigs?.debugAnimationMode === true ? 0.05 : 1),
            curve: this.getMoveSpringCurve()
        }, () => {
            this.updateToolBarState(index, undefined, area, dir);
        });
    }

    doPin(index) {
        if (this.isFixed(index)) {
            return;
        }
        this.abortDragSession(index);
        this.activeToolBarIndex = index;
        this.transitionToState(index, ToolBarState.FIXED);
    }

    doUnpin(index) {
        if (this.isFixed(index)) {
            this.abortDragSession(index);
            this.activeToolBarIndex = index;
            this.transitionToState(index, ToolBarState.FLOATING);
        }
    }

    doMinimize(index) {
        if (this.isFloating(index)) {
            this.abortDragSession(index);
            this.activeToolBarIndex = index;
            this.transitionToState(index, ToolBarState.MINIMIZED);
        }
    }

    doRestore(index, backToPrevious) {
        const rs = this.runtimeStates[index];
        if (!this.isMinimized(index)) {
            return;
        }
        this.abortDragSession(index);
        this.activeToolBarIndex = index;
        if (backToPrevious === true && DockAreaUtils.isCorner(rs.dockArea)) {
            if (this.getToolBarCount() > getMaxDraggableToolBars()) {
                return;
            }
            const dir = this.getEffectiveDirection(index);
            const isH = dir === Axis.Horizontal;
            const edges = DockAreaUtils.getAdjacentEdgesForCorner(rs.dockArea, isH);
            let target = edges[0];
            if (this.isAreaOccupiedByOther(index, target) || this.isEdgeOccupiedByOther(index, target, dir)) {
                target = edges[1];
            }
            this.dockToArea(index, ToolBarState.FLOATING, target,
                DockAreaUtils.getDirectionFromDockArea(target, rs.direction));
            return;
        }
        this.transitionToState(index, ToolBarState.FLOATING);
    }

    doGetState(index) {
        if (!this.isIndexValid(index)) {
            return ToolBarState.FLOATING;
        }
        return this.runtimeStates[index].state;
    }

    doGetDockArea(index) {
        if (!this.isIndexValid(index)) {
            return DockArea.BOTTOM;
        }
        return this.runtimeStates[index].dockArea;
    }

    doGetDirection(index) {
        if (!this.isIndexValid(index)) {
            return Axis.Horizontal;
        }
        return this.runtimeStates[index].direction;
    }

    isDockCornerModeExpand(index) {
        return this.toolbars[index].floatingConfigs?.cornerMode === DockCornerMode.EXPAND;
    }

    snapToDropZone(index, snapRefX, snapRefY) {
        const rs = this.runtimeStates[index];
        this.moveLayoutOrderByState(index);
        const dockAres = this.getDockAreas(index);
        const area =
            DockAreaUtils.getDockAreaFromPosition(this.containerWidth, this.containerHeight, snapRefX, snapRefY,
                dockAres);
        const willMinimize = DockAreaUtils.isCorner(area) && !this.isDockCornerModeExpand(index);
        const targetDir = DockAreaUtils.getDirectionFromDockArea(area, rs.direction);
        if (!DockAreaUtils.isDockAreaEnabled(area, dockAres) || this.isAreaOccupiedByOther(index, area) ||
            !willMinimize && this.isEdgeOccupiedByOther(index, area, targetDir)) {
            Context.animateTo({
                duration: AnimateUtils.getMoveSpringDuration(),
                tempo: (this.containerConfigs?.debugAnimationMode === true ? 0.05 : 1),
                curve: this.getBuoySpringCurve()
            }, () => {
                rs.dragVisualMinimized = false;
                this.syncAllToolBarLayouts(ToolBarLayoutChangeReason.DRAG_END);
            });
            return;
        }
        if (willMinimize) {
            this.dockToArea(index, ToolBarState.MINIMIZED, area,
                DockAreaUtils.getDirectionFromDockArea(area, rs.direction));
        } else {
            this.dockToArea(index, ToolBarState.FLOATING, area,
                DockAreaUtils.getDirectionFromDockArea(area, rs.direction));
        }
    }

    dockToArea(index, state, area, direction) {
        const rs = this.runtimeStates[index];
        const fromBuoy = rs.state === ToolBarState.MINIMIZED || rs.dragVisualMinimized;
        if (fromBuoy && direction !== undefined) {
            rs.direction = direction;
            this.bridges[index]?.setDirection?.(direction);
        }
        setTimeout(() => {
            Context.animateTo({
                duration: AnimateUtils.getMoveSpringDuration(),
                tempo: (this.containerConfigs?.debugAnimationMode === true ? 0.05 : 1),
                curve: this.getBuoySpringCurve()
            }, () => {
                rs.dragVisualMinimized = false;
                this.updateToolBarState(index, state, area, direction);
            });
        }, 0);
    }

    getBuoyIconSize(index) {
        const size = this.toolbars[index].floatingConfigs?.minimizeConfigs?.buoySize;
        const crossAxis = this.bridges[index]?.getEffectiveCrossAxisVp?.() ?? DEFAULT_BUOY_SIZE;
        const fallback = crossAxis > 0 ? crossAxis : DEFAULT_BUOY_SIZE;
        const maxSize = Math.max(36, crossAxis > 0 ? crossAxis : DEFAULT_BUOY_SIZE);
        const requested = size !== undefined ? CommonUtils.lengthMetricsToVp(size) : fallback;
        const value = Number.isFinite(requested) ? requested : fallback;
        return Math.max(36, Math.min(maxSize, value));
    }

    getBuoyIconContentSize(index) {
        const size = this.toolbars[index].floatingConfigs?.minimizeConfigs?.iconSize;
        if (size !== undefined) {
            const sizeVp = CommonUtils.lengthMetricsToVp(size);
            if (Number.isFinite(sizeVp) && sizeVp > 0) {
                return sizeVp;
            }
        }
        return DEFAULT_BUOY_ICON_SIZE;
    }

    getBuoyDragScale(h) {
        if (h <= 40) {
            return 1.35;
        }
        if (h <= 72) {
            return 1.35 - (h - 40) / 32 * 0.35;
        }
        return 72 / h;
    }

    getBuoyIconDescriptor(index) {
        const customIcon = this.toolbars[index].floatingConfigs?.minimizeConfigs?.icon;
        if (customIcon !== undefined) {
            if (customIcon instanceof SymbolGlyphModifier) {
                return { kind: 'symbolModifier', modifier: customIcon };
            }
            return { kind: 'resource', resource: customIcon };
        }
        const items = this.toolbars[index].toolBarList;
        for (let i = 0; i < items.length; i++) {
            const it = items[i];
            if (it.state === ToolBarV2ItemState.ACTIVATE && it.icon) {
                const d = this.extractItemIconDescriptor(it);
                if (d) {
                    return d;
                }
            }
        }
        for (let i = 0; i < items.length; i++) {
            const it = items[i];
            if (it.icon && it.state !== ToolBarV2ItemState.DISABLE) {
                const d = this.extractItemIconDescriptor(it);
                if (d) {
                    return d;
                }
            }
        }
        return undefined;
    }

    extractItemIconDescriptor(item) {
        if (!item.icon) {
            return undefined;
        }
        if (item.icon instanceof ToolBarV2SymbolGlyph) {
            const sym = item.icon;
            const mod = (item.state === ToolBarV2ItemState.ACTIVATE && sym.activated)
                ? sym.activated : sym.normal;
            return { kind: 'symbolModifier', modifier: mod };
        }
        const img = item.icon;
        if (img.src) {
            return { kind: 'resource', resource: img.src };
        }
        return undefined;
    }

    getBuoyIcon(index) {
        const d = this.getBuoyIconDescriptor(index);
        if (d && d.kind === 'resource') {
            return d.resource;
        }
        return undefined;
    }

    getBuoySymbolModifier(index) {
        const d = this.getBuoyIconDescriptor(index);
        if (d && d.kind === 'symbolModifier') {
            return d.modifier;
        }
        return undefined;
    }

    getBuoyIconColor(index) {
        const customIcon = this.toolbars[index].floatingConfigs?.minimizeConfigs?.icon;
        if (customIcon !== undefined) {
            return {
                'id': 125830991,
                'type': 10001,
                params: ['sys.color.icon_primary'],
                'bundleName': '__harDefaultBundleName__',
                'moduleName': '__harDefaultModuleName__'
            };
        }
        const items = this.toolbars[index].toolBarList;
        for (let i = 0; i < items.length; i++) {
            const it = items[i];
            if (it.state === ToolBarV2ItemState.ACTIVATE && it.icon) {
                return this.itemIconColorForBuoy(it, true);
            }
        }
        for (let i = 0; i < items.length; i++) {
            const it = items[i];
            if (it.icon && it.state !== ToolBarV2ItemState.DISABLE) {
                return this.itemIconColorForBuoy(it, false);
            }
        }
        return {
            'id': 125830991,
            'type': 10001,
            params: ['sys.color.icon_primary'],
            'bundleName': '__harDefaultBundleName__',
            'moduleName': '__harDefaultModuleName__'
        };
    }

    itemIconColorForBuoy(item, activated) {
        const icon = item.icon;
        if (icon instanceof ToolBarV2SymbolGlyph) {
            return activated ? {
                'id': 125830995,
                'type': 10001,
                params: ['sys.color.icon_emphasize'],
                'bundleName': '__harDefaultBundleName__',
                'moduleName': '__harDefaultModuleName__'
            } : {
                'id': 125830991,
                'type': 10001,
                params: ['sys.color.icon_primary'],
                'bundleName': '__harDefaultBundleName__',
                'moduleName': '__harDefaultModuleName__'
            };
        }
        const img = icon;
        if (activated) {
            return img.activatedColor?.color ?? img.color?.color ?? {
                'id': 125830995,
                'type': 10001,
                params: ['sys.color.icon_emphasize'],
                'bundleName': '__harDefaultBundleName__',
                'moduleName': '__harDefaultModuleName__'
            };
        }
        return img.color?.color ?? {
            'id': 125830991,
            'type': 10001,
            params: ['sys.color.icon_primary'],
            'bundleName': '__harDefaultBundleName__',
            'moduleName': '__harDefaultModuleName__'
        };
    }

    isSymbolResource(resource) {
        if (!resource || typeof resource === 'string') {
            return false;
        }
        return resource.type === RESOURCE_TYPE_SYMBOL;
    }

    isBuoyVisible(index) {
        return this.isMinimized(index) || this.runtimeStates[index].dragVisualMinimized;
    }

    get draggableConfigFingerprint() {
        let fingerprint = '';
        for (let i = 0; i < this.toolbars.length; i++) {
            fingerprint += `${i}:${this.toolbars[i].floatingConfigs?.draggable ?? 'und'};`;
        }
        return fingerprint;
    }

    onDraggableConfigChange() {
        setTimeout(() => {
            const count = this.getToolBarCount();
            for (let i = 0; i < count; i++) {
                this.syncBuoyBridgeState(i);
            }
        }, 0);
    }

    get minimizeConfigFingerprint() {
        let fingerprint = '';
        for (let i = 0; i < this.toolbars.length; i++) {
            const configs = this.toolbars[i].floatingConfigs?.minimizeConfigs;
            if (configs === undefined) {
                fingerprint += `${i}:none;`;
                continue;
            }
            const icon = configs.icon;
            let iconKey = 'none';
            if (icon !== undefined) {
                if (icon instanceof SymbolGlyphModifier) {
                    iconKey = 'modifier';
                } else if (typeof icon === 'string') {
                    iconKey = `string:${icon}`;
                } else {
                    const resource = icon;
                    iconKey = `resource:${resource.id ?? ''}_${resource.type ?? ''}`;
                }
            }
            fingerprint += `${i}:${iconKey}|${configs.text ?? ''}|` +
                `${configs.textColor?.color ?? ''}|${configs.iconColor?.color ?? ''}|` +
                `${configs.iconSize?.value ?? ''}_${configs.iconSize?.unit ?? ''}|` +
                `${configs.buoySize?.value ?? ''}_${configs.buoySize?.unit ?? ''}|` +
                `${configs.builder !== undefined ? 'builder' : ''};`;
        }
        return fingerprint;
    }

    onMinimizeConfigChange() {
        setTimeout(() => {
            this.syncAllToolBarLayouts();
        }, 0);
    }

    onDockOffsetChange() {
        setTimeout(() => {
            this.syncAllToolBarLayouts(ToolBarLayoutChangeReason.DOCKOFFSET_CHANGE);
        }, 0);
    }

    onGutterChange() {
        setTimeout(() => {
            this.syncAllToolBarLayouts(ToolBarLayoutChangeReason.GUTTER_CHANGE);
        }, 0);
    }

    onSafeAreaChange() {
        setTimeout(() => {
            const target = this.containerConfigs?.safeArea;
            if (!target) {
                return;
            }
            Context.animateTo(
                { curve: curves.interpolatingSpring(0, 1, SAFE_AREA_SPRING_STIFFNESS, SAFE_AREA_SPRING_DAMPING) },
                () => {
                    this.syncMirrorSafeArea(target);
                });
        }, 0);
    }

    syncMirrorSafeArea(target) {
        this.mirrorSafeArea.top = target.top ?? ToolBarSafeAreaMode.NONE;
        this.mirrorSafeArea.right = target.right ?? ToolBarSafeAreaMode.NONE;
        this.mirrorSafeArea.bottom = target.bottom ?? ToolBarSafeAreaMode.NONE;
        this.mirrorSafeArea.left = target.left ?? ToolBarSafeAreaMode.NONE;
    }

    getEdgeSafeAreaMode(edge) {
        const sa = this.mirrorSafeArea;
        switch (edge) {
            case 'top':
                return sa.top ?? ToolBarSafeAreaMode.NONE;
            case 'bottom':
                return sa.bottom ?? ToolBarSafeAreaMode.NONE;
            case 'left':
                return sa.left ?? ToolBarSafeAreaMode.NONE;
            case 'right':
                return sa.right ?? ToolBarSafeAreaMode.NONE;
            default:
                return ToolBarSafeAreaMode.NONE;
        }
    }

    getEdgeAvoidGap(edge) {
        return this.getEdgeSafeAreaMode(edge) !== ToolBarSafeAreaMode.NONE ? SAFE_AREA_AVOID_GAP : 0;
    }

    isHorizontalEdgeAvoid(index, area) {
        if (area === DockArea.TOP || area === DockArea.BOTTOM) {
            return true;
        }
        if (DockAreaUtils.isCorner(area)) {
            return this.getEffectiveDirection(index) === Axis.Horizontal;
        }
        return false;
    }

    getToolBarPadding() {
        let top = 0;
        let bottom = 0;
        let left = 0;
        let right = 0;
        let hasAny = false;
        const offset = ToolBarPositionUtils.getEffectiveDockOffset(this.containerWidth, this.containerHeight,
            this.containerConfigs?.dockOffset);
        for (let i = 0; i < this.getToolBarCount(); i++) {
            const rs = this.runtimeStates[i];
            const isMin = this.isMinimized(i);
            const area = rs.dockArea;
            if (area === undefined) {
                continue;
            }
            if (isMin) {
                continue;
            }
            if (area === DockArea.TOP || area === DockArea.TOP_LEFT || area === DockArea.TOP_RIGHT) {
                if (this.isHorizontalEdgeAvoid(i, area)) {
                    const h = rs.height > 0 ? rs.height : 56;
                    top = Math.max(top, offset.top + h + this.getEdgeAvoidGap('top'));
                }
                hasAny = true;
            }
            if (area === DockArea.BOTTOM || area === DockArea.BOTTOM_LEFT || area === DockArea.BOTTOM_RIGHT) {
                if (this.isHorizontalEdgeAvoid(i, area)) {
                    const h = rs.height > 0 ? rs.height : 56;
                    bottom = Math.max(bottom, offset.bottom + h + this.getEdgeAvoidGap('bottom'));
                }
                hasAny = true;
            }
            if (area === DockArea.LEFT || area === DockArea.TOP_LEFT || area === DockArea.BOTTOM_LEFT) {
                if (!this.isHorizontalEdgeAvoid(i, area)) {
                    const h = rs.width > 0 ? rs.width : 56;
                    left = Math.max(left, offset.left + h + this.getEdgeAvoidGap('left'));
                }
                hasAny = true;
            }
            if (area === DockArea.RIGHT || area === DockArea.TOP_RIGHT || area === DockArea.BOTTOM_RIGHT) {
                if (!this.isHorizontalEdgeAvoid(i, area)) {
                    const h = rs.width > 0 ? rs.width : 56;
                    right = Math.max(right, offset.right + h + this.getEdgeAvoidGap('right'));
                }
                hasAny = true;
            }
        }
        if (!hasAny) {
            return undefined;
        }
        const pad = {};
        if (top > 0) {
            pad.top = top;
        }
        if (bottom > 0) {
            pad.bottom = bottom;
        }
        if (left > 0) {
            pad.left = left;
        }
        if (right > 0) {
            pad.right = right;
        }
        return pad;
    }

    getToolbarPaddingForMode(mode) {
        const full = this.getToolBarPadding();
        const fullRec = {};
        if (full) {
            const src = full;
            fullRec.top = src.top ?? 0;
            fullRec.bottom = src.bottom ?? 0;
            fullRec.left = src.left ?? 0;
            fullRec.right = src.right ?? 0;
        }
        const pad = {};
        pad.top = 0;
        pad.bottom = 0;
        pad.left = 0;
        pad.right = 0;
        if (this.getEdgeSafeAreaMode('top') === mode && fullRec.top) {
            pad.top = fullRec.top;
        }
        if (this.getEdgeSafeAreaMode('bottom') === mode && fullRec.bottom) {
            pad.bottom = fullRec.bottom;
        }
        if (this.getEdgeSafeAreaMode('left') === mode && fullRec.left) {
            pad.left = fullRec.left;
        }
        if (this.getEdgeSafeAreaMode('right') === mode && fullRec.right) {
            pad.right = fullRec.right;
        }
        return pad;
    }

    getExpandSafeAreaTypes() {
        return this.getExpandSafeAreaEdges().length > 0
            ? [SafeAreaType.SYSTEM, SafeAreaType.CUTOUT, SafeAreaType.KEYBOARD] : [];
    }

    getExpandSafeAreaEdges() {
        const edges = [];
        if (this.getEdgeSafeAreaMode('top') === ToolBarSafeAreaMode.SAFEAREA_PADDING) {
            edges.push(SafeAreaEdge.TOP);
        }
        if (this.getEdgeSafeAreaMode('bottom') === ToolBarSafeAreaMode.SAFEAREA_PADDING) {
            edges.push(SafeAreaEdge.BOTTOM);
        }
        if (this.getEdgeSafeAreaMode('left') === ToolBarSafeAreaMode.SAFEAREA_PADDING) {
            edges.push(SafeAreaEdge.START);
        }
        if (this.getEdgeSafeAreaMode('right') === ToolBarSafeAreaMode.SAFEAREA_PADDING) {
            edges.push(SafeAreaEdge.END);
        }
        return edges;
    }

    toolBarBuilder(index, parent = null) {
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            Stack.create();
            Stack.offset({
                x: this.runtimeStates[index].offsetX + this.runtimeStates[index].hiddenOffsetX,
                y: this.runtimeStates[index].offsetY + this.runtimeStates[index].hiddenOffsetY
            });
            Stack.scale({
                x: this.runtimeStates[index].handXScale,
                y: this.runtimeStates[index].handYScale
            });
            Stack.zIndex(this.getToolBarZIndex(index));
            Stack.visibility(this.runtimeStates[index].displayVisibility);
            Stack.hitTestBehavior(HitTestMode.Transparent);
            Stack.opacity((this.containerWidth > 0 && this.containerHeight > 0 ? 1 : 0) *
                this.runtimeStates[index].hiddenOpacity);
            Stack.onTouch((event) => {
                const rs = this.runtimeStates[index];
                if (this.hasOtherDragging(index)) {
                    return;
                }
                if (index !== this.activeToolBarIndex) {
                    this.activeToolBarIndex = index;
                }
                if (event.type === TouchType.Down || event.type === TouchType.Move || event.type === TouchType.Up) {
                    const finger = event.touches[0];
                    if (finger) {
                        rs.lastFingerLocalX = finger.x;
                        rs.lastFingerLocalY = finger.y;
                    }
                }
            });
        }, Stack);
        {
            this.observeComponentCreation2((elmtId, isInitialRender) => {
                if (isInitialRender) {
                    let componentCall = new ToolBarBridgeProvider(this, {
                        toolBarList: this.toolbars[index].toolBarList,
                        advancedToolBarModifier: this.toolbars[index].advancedToolBarModifier,
                        bridge: this.bridges[index],
                    }, undefined, elmtId, () => {
                    }, { page: 'library/src/main/ets/components/ToolBarContainer.ets', line: 3045, col: 7 });
                    ViewV2.create(componentCall);
                    let paramsLambda = () => {
                        return {
                            toolBarList: this.toolbars[index].toolBarList,
                            advancedToolBarModifier: this.toolbars[index].advancedToolBarModifier,
                            bridge: this.bridges[index]
                        };
                    };
                    componentCall.paramsGenerator_ = paramsLambda;
                } else {
                    this.updateStateVarsOfChildByElmtId(elmtId, {
                        toolBarList: this.toolbars[index].toolBarList,
                        advancedToolBarModifier: this.toolbars[index].advancedToolBarModifier,
                        bridge: this.bridges[index]
                    });
                }
            }, { name: 'ToolBarBridgeProvider' });
        }
        Stack.pop();
    }

    initialRender() {
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            Stack.create();
            Stack.width('100%');
            Stack.height('100%');
            Stack.alignContent(Alignment.TopStart);
            Stack.hitTestBehavior(HitTestMode.Transparent);
            Stack.onTouch((event) => {
                if (!this.isHandednessAdaptionEnabled()) {
                    return;
                }
                this.handRecognizer.updateFromTouch(event.touches);
            });
            Stack.onAreaChange((_oldValue, newValue) => {
                const newW = Number(newValue.width) || 0;
                const newH = Number(newValue.height) || 0;
                const sizeChanged = newW !== this.containerWidth || newH !== this.containerHeight;
                this.containerWidth = newW;
                this.containerHeight = newH;
                if (sizeChanged && newW > 0 && newH > 0) {
                    for (let i = 0; i < this.getToolBarCount(); i++) {
                        this.updateToolBarExpectedAxis(i);
                    }
                    this.syncAllToolBarLayouts(ToolBarLayoutChangeReason.CONTAINER_AREA_CHANGE);
                }
            });
        }, Stack);
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            Stack.create();
            Stack.width('100%');
            Stack.height('100%');
            Stack.padding(this.getToolbarPaddingForMode(ToolBarSafeAreaMode.PADDING));
            Stack.safeAreaPadding(this.getToolbarPaddingForMode(ToolBarSafeAreaMode.SAFEAREA_PADDING));
            Stack.expandSafeArea(this.getExpandSafeAreaTypes(), this.getExpandSafeAreaEdges());
        }, Stack);
        this.content.bind(this)();
        Stack.pop();
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            ForEach.create();
            const forEachItemGenFunction = (_item, index) => {
                const config = _item;
                this.toolBarBuilder.bind(this)(index);
            };
            this.forEachUpdateFunction(elmtId, this.toolbars.slice(0, this.getToolBarCount()), forEachItemGenFunction,
                (config, index) => `${index}_${this.getToolBarConfigKey(config)}`, true, true);
        }, ForEach);
        ForEach.pop();
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            If.create();
            if (this.containerConfigs?.debugMode) {
                this.ifElseBranchUpdateFunction(0, () => {
                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                        __Common__.create();
                        __Common__.width('100%');
                        __Common__.height('100%');
                        __Common__.zIndex(3);
                        __Common__.hitTestBehavior(HitTestMode.Transparent);
                    }, __Common__);
                    {
                        this.observeComponentCreation2((elmtId, isInitialRender) => {
                            if (isInitialRender) {
                                let componentCall = new ToolBarContainerDebugOverlay(this, {
                                    containerWidth: this.containerWidth,
                                    containerHeight: this.containerHeight,
                                    containerConfigs: this.containerConfigs,
                                    toolbars: this.toolbars.slice(0, this.getToolBarCount()),
                                    runtimeStates: this.runtimeStates.slice(0, this.getToolBarCount()),
                                    bridges: this.bridges.slice(0, this.getToolBarCount())
                                }, undefined, elmtId, () => {
                                }, {
                                    page: 'library/src/main/ets/components/ToolBarContainer.ets',
                                    line: 3097,
                                    col: 9
                                });
                                ViewV2.create(componentCall);
                                let paramsLambda = () => {
                                    return {
                                        containerWidth: this.containerWidth,
                                        containerHeight: this.containerHeight,
                                        containerConfigs: this.containerConfigs,
                                        toolbars: this.toolbars.slice(0, this.getToolBarCount()),
                                        runtimeStates: this.runtimeStates.slice(0, this.getToolBarCount()),
                                        bridges: this.bridges.slice(0, this.getToolBarCount())
                                    };
                                };
                                componentCall.paramsGenerator_ = paramsLambda;
                            } else {
                                this.updateStateVarsOfChildByElmtId(elmtId, {
                                    containerWidth: this.containerWidth,
                                    containerHeight: this.containerHeight,
                                    containerConfigs: this.containerConfigs,
                                    toolbars: this.toolbars.slice(0, this.getToolBarCount()),
                                    runtimeStates: this.runtimeStates.slice(0, this.getToolBarCount()),
                                    bridges: this.bridges.slice(0, this.getToolBarCount())
                                });
                            }
                        }, { name: 'ToolBarContainerDebugOverlay' });
                    }
                    __Common__.pop();
                });
            } else {
                this.ifElseBranchUpdateFunction(1, () => {
                });
            }
        }, If);
        If.pop();
        Stack.pop();
    }

    updateStateVars(params) {
        if (params === undefined) {
            return;
        }
        if ('toolbars' in params) {
            this.updateParam('toolbars', params.toolbars);
        }
        if ('containerConfigs' in params) {
            this.updateParam('containerConfigs', params.containerConfigs);
        }
    }

    rerender() {
        this.updateDirtyElements();
    }
}
__decorate([
    Param
], ToolBarContainer.prototype, 'toolbars', void 0);
__decorate([
    Param
], ToolBarContainer.prototype, 'containerConfigs', void 0);
__decorate([
    Local
], ToolBarContainer.prototype, 'containerWidth', void 0);
__decorate([
    Local
], ToolBarContainer.prototype, 'containerHeight', void 0);
__decorate([
    Local
], ToolBarContainer.prototype, 'runtimeStates', void 0);
__decorate([
    Local
], ToolBarContainer.prototype, 'activeToolBarIndex', void 0);
__decorate([
    Local
], ToolBarContainer.prototype, 'mirrorSafeArea', void 0);
__decorate([
    Monitor('containerConfigs.adaptToHandedness')
], ToolBarContainer.prototype, 'onAdaptToHandednessChange', null);
__decorate([
    Computed
], ToolBarContainer.prototype, 'toolBarConfigFingerprint', null);
__decorate([
    Monitor('toolBarConfigFingerprint')
], ToolBarContainer.prototype, 'onToolBarConfigFingerprintChange', null);
__decorate([
    Monitor('toolbars')
], ToolBarContainer.prototype, 'onToolbarsChange', null);
__decorate([
    Monitor('toolbars.length')
], ToolBarContainer.prototype, 'onToolbarsLengthChange', null);
__decorate([
    Computed
], ToolBarContainer.prototype, 'draggableConfigFingerprint', null);
__decorate([
    Monitor('draggableConfigFingerprint')
], ToolBarContainer.prototype, 'onDraggableConfigChange', null);
__decorate([
    Computed
], ToolBarContainer.prototype, 'minimizeConfigFingerprint', null);
__decorate([
    Monitor('minimizeConfigFingerprint')
], ToolBarContainer.prototype, 'onMinimizeConfigChange', null);
__decorate([
    Monitor('containerConfigs.dockOffset')
], ToolBarContainer.prototype, 'onDockOffsetChange', null);
__decorate([
    Monitor('containerConfigs.gutter')
], ToolBarContainer.prototype, 'onGutterChange', null);
__decorate([
    Monitor('containerConfigs.safeArea')
], ToolBarContainer.prototype, 'onSafeAreaChange', null);

export default {
    ToolBarState,
    DockArea,
    DockCornerMode,
    ToolBarHideMode,
    ToolBarSafeAreaMode,
    HandednessAdaptationMode,
    ToolBarFloatingConfigs,
    ToolBarMinimizeConfigs,
    ToolBarController,
    ToolBarHideController,
    ToolBarScrollController,
    ToolBarConfigs,
    ToolBarCallbacks,
    ToolBarContainerConfigs,
    ToolBarContainer,
}