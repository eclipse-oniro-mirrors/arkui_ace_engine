/*
 * Copyright (c) 2024-2026 Huawei Device Co., Ltd.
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
var AdvancedToolBarV2Modifier_1;
if (!('finalizeConstruction' in ViewPU.prototype)) {
    Reflect.set(ViewPU.prototype, 'finalizeConstruction', () => {
    });
}
const LengthMetrics = requireNapi('arkui.node').LengthMetrics;
const LengthUnit = requireNapi('arkui.node').LengthUnit;
const ColorMetrics = requireNapi('arkui.node').ColorMetrics;
const DividerModifier = requireNapi('arkui.modifier').DividerModifier;
const hilog = requireNapi('hilog');
const promptAction = requireNapi('promptAction');
const uiMaterial = requireNapi('arkui.uiMaterial');
const ColumnLayoutAlgorithm = requireNapi('arkui.layoutAlgorithm').ColumnLayoutAlgorithm;
const DynamicLayout = requireNapi('arkui.components.ArkDynamicLayout').DynamicLayout;
const RowLayoutAlgorithm = requireNapi('arkui.layoutAlgorithm').RowLayoutAlgorithm;
const curves = requireNativeModule('ohos.curves');
const i18n = requireNapi('i18n');
const FrameCallback = requireNapi('arkui.UIContext').FrameCallback;

export var ToolBarV2ItemState;
(function (ToolBarV2ItemState) {
    ToolBarV2ItemState[ToolBarV2ItemState['ENABLE'] = 1] = 'ENABLE';
    ToolBarV2ItemState[ToolBarV2ItemState['DISABLE'] = 2] = 'DISABLE';
    ToolBarV2ItemState[ToolBarV2ItemState['ACTIVATE'] = 3] = 'ACTIVATE';
})(ToolBarV2ItemState || (ToolBarV2ItemState = {}));

export var ToolBarV2ItemPlacement;
(function (ToolBarV2ItemPlacement) {
    ToolBarV2ItemPlacement[ToolBarV2ItemPlacement['MAIN'] = 0] = 'MAIN';
    ToolBarV2ItemPlacement[ToolBarV2ItemPlacement['LEADING'] = 1] = 'LEADING';
    ToolBarV2ItemPlacement[ToolBarV2ItemPlacement['TRAILING'] = 2] = 'TRAILING';
})(ToolBarV2ItemPlacement || (ToolBarV2ItemPlacement = {}));

export var ToolBarV2MaterialStyle;
(function (ToolBarV2MaterialStyle) {
    ToolBarV2MaterialStyle[ToolBarV2MaterialStyle['NONE'] = 0] = 'NONE';
    ToolBarV2MaterialStyle[ToolBarV2MaterialStyle['DEFAULT'] = 1] = 'DEFAULT';
})(ToolBarV2MaterialStyle || (ToolBarV2MaterialStyle = {}));
const PUBLIC_MORE = {
    'id': 125831714,
    'type': 40000,
    params: ['sys.symbol.dot_grid_2x2'],
    'bundleName': '__harDefaultBundleName__',
    'moduleName': '__harDefaultModuleName__'
};
const IMAGE_SIZE = '24vp';
const DEFAULT_TOOLBAR_HEIGHT = 56;
const TOOLBAR_MAX_LENGTH = 5;
const MAX_FONT_SIZE = 3.2;
const DIALOG_IMAGE_SIZE = '64vp';
const MAX_DIALOG = '256vp';
const MIN_DIALOG = '216vp';
const TEXT_TOOLBAR_DIALOG = '18.3fp';
const SCREEN_WIDTH_BREAK_POINT = 640;
const VERTICAL_SCREEN_TEXT_MAX_LINES = 6;
const HORIZONTAL_SCREEN_TEXT_MAX_LINES = 1;
const FOCUS_BOX_MARGIN = -2;
const FOCUS_BOX_BORDER_WIDTH = 2;
const RESOURCE_TYPE_SYMBOL = 40000;
const DEFAULT_ITEM_MAIN_AXIS = 56;
const MAX_ITEM_MAIN_AXIS = 76;
const ITEM_PADDING = 4;
const ICON_TEXT_MARGIN = 2;
const DEFAULT_TITLE_FONT_SIZE = 20;
const DEFAULT_TITLE_MIN_LENGTH = 48;
const DEFAULT_TITLE_FONT_WEIGHT = FontWeight.Bold;
const DEFAULT_SUBTITLE_FONT_SIZE = 14;
const DEFAULT_SUBTITLE_FONT_WEIGHT = FontWeight.Regular;
const ADV_TITLE_HIDE_DURATION = 300;
const ADV_TITLE_SHOW_DURATION = 500;
const ADV_TITLE_BLUR_RADIUS = 12;
const advVisibilityCache = new Map();
const ADV_ITEM_SPRING_STIFFNESS = 224;
const ADV_ITEM_OPACITY_SPRING_STIFFNESS = 324;
const ADV_ITEM_SPRING_DAMPING = 22;
const ADV_ITEM_OPACITY_SPRING_DAMPING = 36;
const ADV_ITEM_SPRING_DURATION = 500;
const ADV_ITEM_SCALE_MIN = 0.4;
const ADV_LAYOUT_SPRING_STIFFNESS = 228;
const ADV_LAYOUT_SPRING_DAMPING = 22;
const ADV_LAYOUT_SPRING_DURATION = 400;
const ADV_EXIT_FADE_DURATION = 300;
const TRAIL_OPTIMIZATION = {
    progressThreshold: 0.95,
    responseDecayFactor: 0.85
};
const DEFAULT_ITEM_SPACE = 0;
const GROUP_SPACE_MIN = 8;
const GROUP_SPACE_MAX = 20;
const DEFAULT_GROUP_SPACE = 12;
const DEFAULT_ZONE_GAP = 24;
const DISPLAY_PRIORITY_MIN = 0;
const DEFAULT_ITEM_CROSS_AXIS = 48;
const DEFAULT_MAIN_AXIS_PADDING = 4;
const GROUP_MAIN_AXIS_PADDING = 12;
const DEFAULT_STYLE_STATE_EFFECT = true;
const GROUP_DIVIDER_LENGTH = 18;
const GROUP_DIVIDER_THICKNESS = 1;
const GROUP_RESIZE_HANDLE_SIZE = 24;
const ADV_AREA_RESIZE_HANDLE_GAP = 4;
const ADV_AREA_RESIZE_HANDLE_STROKE = 4;
const ADV_AREA_RESIZE_HANDLE_BAR_LENGTH = 24;
const ADV_AREA_RESIZE_HANDLE_ARC_HEIGHT_RATIO = 1 / 3;
const DISPLAY_PRIORITY_DEFAULT = 1;
const ADV_FIT_EPSILON = 0.5;
const OVERFLOW_MENU_ITEM_HEIGHT = 48;
const OVERFLOW_MENU_PADDING_HORIZONTAL = 4;
const OVERFLOW_MENU_PADDING_VERTICAL = 4;
const DEFAULT_OVERFLOW_MENU_RADIUS = 16;
const DEFAULT_BUOY_SIZE = 48;
const BUOY_ICON_SIZE = 24;
const BUOY_TEXT_SIZE = 10;
const BUOY_TEXT_SPACE = 2;

class Util {
    static isSymbolResource(resourceStr) {
        if (!Util.isResourceType(resourceStr)) {
            return false;
        }
        let resource = resourceStr;
        return resource.type === RESOURCE_TYPE_SYMBOL;
    }

    static isResourceType(resource) {
        if (!resource) {
            return false;
        }
        if (typeof resource === 'string' || typeof resource === 'undefined') {
            return false;
        }
        return true;
    }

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

function enableEffectComponent(material) {
    if (material) {
        return material instanceof uiMaterial.ImmersiveMaterial;
    }
    return false;
}

function createECMaterial(material) {
    if (!material) {
        return undefined;
    }
    if (material instanceof uiMaterial.ImmersiveMaterial) {
        return uiMaterial.convertToECMaterial(material);
    }
    return material;
}

function createSubECMaterial(material) {
    if (!material) {
        return undefined;
    }
    if (material instanceof uiMaterial.ImmersiveMaterial) {
        return uiMaterial.convertToECSubMaterial(material);
    }
    return material;
}

let ToolBarV2SymbolGlyph = class ToolBarV2SymbolGlyph {
    constructor(options) {
        this.normal = options.normal;
        this.activated = options.activated;
    }
};
__decorate([
    Trace
], ToolBarV2SymbolGlyph.prototype, 'normal', void 0);
__decorate([
    Trace
], ToolBarV2SymbolGlyph.prototype, 'activated', void 0);
ToolBarV2SymbolGlyph = __decorate([
    ObservedV2
], ToolBarV2SymbolGlyph);

export { ToolBarV2SymbolGlyph };

class ButtonGestureModifier {
    constructor() {
        this.gestureCallBack = undefined;
    }

    applyGesture(event) {
        this.gestureCallBack?.(event);
    }
}

ButtonGestureModifier.longPressTime = 500;
ButtonGestureModifier.minFontSize = 1.75;
let ToolBarV2ItemText = class ToolBarV2ItemText {
    constructor(options) {
        this.color = ColorMetrics.resourceColor({
            'id': 125830982,
            'type': 10001,
            params: ['sys.color.font_primary'],
            'bundleName': '__harDefaultBundleName__',
            'moduleName': '__harDefaultModuleName__'
        });
        this.activatedColor = ColorMetrics.resourceColor({
            'id': 125830986,
            'type': 10001,
            params: ['sys.color.font_emphasize'],
            'bundleName': '__harDefaultBundleName__',
            'moduleName': '__harDefaultModuleName__'
        });
        this.text = options.text;
        this.color = options.color;
        this.activatedColor = options.activatedColor;
    }
};
__decorate([
    Trace
], ToolBarV2ItemText.prototype, 'text', void 0);
__decorate([
    Trace
], ToolBarV2ItemText.prototype, 'color', void 0);
__decorate([
    Trace
], ToolBarV2ItemText.prototype, 'activatedColor', void 0);
ToolBarV2ItemText = __decorate([
    ObservedV2
], ToolBarV2ItemText);

export { ToolBarV2ItemText };
let ToolBarV2ItemImage = class ToolBarV2ItemImage {
    constructor(options) {
        this.color = undefined;
        this.activatedColor = undefined;
        this.src = options.src;
        this.color = options.color;
        this.activatedColor = options.activatedColor;
    }
};
__decorate([
    Trace
], ToolBarV2ItemImage.prototype, 'src', void 0);
__decorate([
    Trace
], ToolBarV2ItemImage.prototype, 'color', void 0);
__decorate([
    Trace
], ToolBarV2ItemImage.prototype, 'activatedColor', void 0);
ToolBarV2ItemImage = __decorate([
    ObservedV2
], ToolBarV2ItemImage);

export { ToolBarV2ItemImage };
let ToolBarV2Item = class ToolBarV2Item {
    constructor(options) {
        this.content = new ToolBarV2ItemText({ text: '' });
        this.action = undefined;
        this.icon = undefined;
        this.state = 1;
        this.accessibilityText = '';
        this.accessibilityDescription = '';
        this.accessibilityLevel = 'auto';
        this.backgroundColor = Color.Transparent;
        this.content = options.content;
        this.action = options.action;
        this.icon = options.icon;
        this.state = options.state;
        this.accessibilityText = options.accessibilityText;
        this.accessibilityDescription = options.accessibilityDescription;
        this.accessibilityLevel = options.accessibilityLevel;
    }

    get symbol() {
        if (this.icon instanceof ToolBarV2SymbolGlyph) {
            return this.icon;
        }
        return undefined;
    }

    get image() {
        if (!(this.icon instanceof ToolBarV2SymbolGlyph)) {
            return this.icon;
        }
        return undefined;
    }
};
__decorate([
    Trace
], ToolBarV2Item.prototype, 'content', void 0);
__decorate([
    Trace
], ToolBarV2Item.prototype, 'action', void 0);
__decorate([
    Trace
], ToolBarV2Item.prototype, 'icon', void 0);
__decorate([
    Trace
], ToolBarV2Item.prototype, 'state', void 0);
__decorate([
    Trace
], ToolBarV2Item.prototype, 'accessibilityText', void 0);
__decorate([
    Trace
], ToolBarV2Item.prototype, 'accessibilityDescription', void 0);
__decorate([
    Trace
], ToolBarV2Item.prototype, 'accessibilityLevel', void 0);
__decorate([
    Trace
], ToolBarV2Item.prototype, 'backgroundColor', void 0);
__decorate([
    Computed
], ToolBarV2Item.prototype, 'symbol', null);
__decorate([
    Computed
], ToolBarV2Item.prototype, 'image', null);
ToolBarV2Item = __decorate([
    ObservedV2
], ToolBarV2Item);

export { ToolBarV2Item };
let ToolBarV2ItemGroupStyle = class ToolBarV2ItemGroupStyle {
    constructor(init) {
        this.placement = init?.placement;
        this.space = init?.space;
        this.backgroundColor = init?.backgroundColor;
        this.padding = init?.padding;
        this.borderRadius = init?.borderRadius;
        this.borderWidth = init?.borderWidth;
        this.borderColor = init?.borderColor;
        this.stateEffect = init?.stateEffect;
    }
};
__decorate([
    Trace
], ToolBarV2ItemGroupStyle.prototype, 'placement', void 0);
__decorate([
    Trace
], ToolBarV2ItemGroupStyle.prototype, 'space', void 0);
__decorate([
    Trace
], ToolBarV2ItemGroupStyle.prototype, 'backgroundColor', void 0);
__decorate([
    Trace
], ToolBarV2ItemGroupStyle.prototype, 'padding', void 0);
__decorate([
    Trace
], ToolBarV2ItemGroupStyle.prototype, 'borderRadius', void 0);
__decorate([
    Trace
], ToolBarV2ItemGroupStyle.prototype, 'borderWidth', void 0);
__decorate([
    Trace
], ToolBarV2ItemGroupStyle.prototype, 'borderColor', void 0);
__decorate([
    Trace
], ToolBarV2ItemGroupStyle.prototype, 'stateEffect', void 0);
ToolBarV2ItemGroupStyle = __decorate([
    ObservedV2
], ToolBarV2ItemGroupStyle);

export { ToolBarV2ItemGroupStyle };
let ToolBarV2ItemGroup = class ToolBarV2ItemGroup {
    constructor(options) {
        this.placement = options?.placement;
        this.items = options?.items ?? [];
        this.space = options?.space;
        this.style = options?.style;
    }
};
__decorate([
    Trace
], ToolBarV2ItemGroup.prototype, 'placement', void 0);
__decorate([
    Trace
], ToolBarV2ItemGroup.prototype, 'items', void 0);
__decorate([
    Trace
], ToolBarV2ItemGroup.prototype, 'space', void 0);
__decorate([
    Trace
], ToolBarV2ItemGroup.prototype, 'style', void 0);
ToolBarV2ItemGroup = __decorate([
    ObservedV2
], ToolBarV2ItemGroup);
let AdvancedToolBarV2Item = class AdvancedToolBarV2Item extends ToolBarV2Item {
    constructor(options) {
        super({
            content: options.content,
            action: options.action,
            icon: options.icon,
            state: options.state,
            accessibilityText: options.accessibilityText,
            accessibilityDescription: options.accessibilityDescription,
            accessibilityLevel: options.accessibilityLevel,
        });
        this.onStructureChange = undefined;
        this.builder = options.builder;
        this.titleConfigs = options.titleConfigs;
        this.placement = options.placement;
        this.displayPriority = options.displayPriority;
        this.activatedBackgroundColor = options.activatedBackgroundColor;
        this.id = options.id;
        this.itemSize = options.itemSize;
        this.isShowSeparator = options.isShowSeparator;
        this.isShowText = options.isShowText;
        this.isShowOverflowMenu = options.isShowOverflowMenu;
        this.groupID = options.groupID;
        this.groupStyle = options.groupStyle;
    }

    onGroupIDChange(monitor) {
        this.onStructureChange?.();
    }

    onGroupStyleChange(monitor) {
        this.onStructureChange?.();
    }

    onTitleConfigsChange(monitor) {
        this.onStructureChange?.();
    }

    onDisplayPriorityChange(monitor) {
        this.onStructureChange?.();
    }

    onShowTextChange(monitor) {
        this.onStructureChange?.();
    }

    onShowSeparatorChange(monitor) {
        this.onStructureChange?.();
    }

    onItemSizeChange(monitor) {
        this.onStructureChange?.();
    }

    onPlacementChange(monitor) {
        this.onStructureChange?.();
    }

    onShowOverflowMenuChange(monitor) {
        this.onStructureChange?.();
    }

    isActivated() {
        return this.state === ToolBarV2ItemState.ACTIVATE;
    }

    isAdvOverflowTrigger() {
        return this.isShowOverflowMenu === true;
    }
};
__decorate([
    Trace
], AdvancedToolBarV2Item.prototype, 'builder', void 0);
__decorate([
    Trace
], AdvancedToolBarV2Item.prototype, 'titleConfigs', void 0);
__decorate([
    Trace
], AdvancedToolBarV2Item.prototype, 'placement', void 0);
__decorate([
    Trace
], AdvancedToolBarV2Item.prototype, 'displayPriority', void 0);
__decorate([
    Trace
], AdvancedToolBarV2Item.prototype, 'activatedBackgroundColor', void 0);
__decorate([
    Trace
], AdvancedToolBarV2Item.prototype, 'id', void 0);
__decorate([
    Trace
], AdvancedToolBarV2Item.prototype, 'itemSize', void 0);
__decorate([
    Trace
], AdvancedToolBarV2Item.prototype, 'isShowSeparator', void 0);
__decorate([
    Trace
], AdvancedToolBarV2Item.prototype, 'isShowText', void 0);
__decorate([
    Trace
], AdvancedToolBarV2Item.prototype, 'isShowOverflowMenu', void 0);
__decorate([
    Trace
], AdvancedToolBarV2Item.prototype, 'groupID', void 0);
__decorate([
    Trace
], AdvancedToolBarV2Item.prototype, 'groupStyle', void 0);
__decorate([
    Monitor('groupID')
], AdvancedToolBarV2Item.prototype, 'onGroupIDChange', null);
__decorate([
    Monitor('groupStyle')
], AdvancedToolBarV2Item.prototype, 'onGroupStyleChange', null);
__decorate([
    Monitor('titleConfigs')
], AdvancedToolBarV2Item.prototype, 'onTitleConfigsChange', null);
__decorate([
    Monitor('displayPriority')
], AdvancedToolBarV2Item.prototype, 'onDisplayPriorityChange', null);
__decorate([
    Monitor('isShowText')
], AdvancedToolBarV2Item.prototype, 'onShowTextChange', null);
__decorate([
    Monitor('isShowSeparator')
], AdvancedToolBarV2Item.prototype, 'onShowSeparatorChange', null);
__decorate([
    Monitor('itemSize')
], AdvancedToolBarV2Item.prototype, 'onItemSizeChange', null);
__decorate([
    Monitor('placement')
], AdvancedToolBarV2Item.prototype, 'onPlacementChange', null);
__decorate([
    Monitor('isShowOverflowMenu')
], AdvancedToolBarV2Item.prototype, 'onShowOverflowMenuChange', null);
AdvancedToolBarV2Item = __decorate([
    ObservedV2
], AdvancedToolBarV2Item);

export { AdvancedToolBarV2Item };
let ToolBarV2TitleStyle = class ToolBarV2TitleStyle {
    constructor(init) {
        this.fontSize = init?.fontSize;
        this.fontColor = init?.fontColor;
        this.fontWeight = init?.fontWeight;
        this.minLength = init?.minLength;
    }
};
__decorate([
    Trace
], ToolBarV2TitleStyle.prototype, 'fontSize', void 0);
__decorate([
    Trace
], ToolBarV2TitleStyle.prototype, 'fontColor', void 0);
__decorate([
    Trace
], ToolBarV2TitleStyle.prototype, 'fontWeight', void 0);
__decorate([
    Trace
], ToolBarV2TitleStyle.prototype, 'minLength', void 0);
ToolBarV2TitleStyle = __decorate([
    ObservedV2
], ToolBarV2TitleStyle);

export { ToolBarV2TitleStyle };
let ToolBarV2TitleConfigs = class ToolBarV2TitleConfigs {
    onTitleConfigFieldChange(monitor) {
        this.onChange?.();
    }

    constructor(init) {
        this.content = init?.content ?? '';
        this.subTitleContent = init?.subTitleContent;
        this.placement = init?.placement;
        this.visible = init?.visible;
        this.style = init?.style;
        this.subTitleStyle = init?.subTitleStyle;
    }
};
__decorate([
    Trace
], ToolBarV2TitleConfigs.prototype, 'content', void 0);
__decorate([
    Trace
], ToolBarV2TitleConfigs.prototype, 'subTitleContent', void 0);
__decorate([
    Trace
], ToolBarV2TitleConfigs.prototype, 'placement', void 0);
__decorate([
    Trace
], ToolBarV2TitleConfigs.prototype, 'visible', void 0);
__decorate([
    Trace
], ToolBarV2TitleConfigs.prototype, 'style', void 0);
__decorate([
    Trace
], ToolBarV2TitleConfigs.prototype, 'subTitleStyle', void 0);
__decorate([
    Monitor('content', 'subTitleContent', 'style', 'placement', 'visible', 'subTitleStyle')
], ToolBarV2TitleConfigs.prototype, 'onTitleConfigFieldChange', null);
ToolBarV2TitleConfigs = __decorate([
    ObservedV2
], ToolBarV2TitleConfigs);

export { ToolBarV2TitleConfigs };
let ToolBarV2StyleConfigs = class ToolBarV2StyleConfigs {
    constructor(init) {
        this.systemMaterialStyle = ToolBarV2MaterialStyle.NONE;
        this.padding = init?.padding;
        this.backgroundColor = init?.backgroundColor;
        this.backgroundBlurStyle = init?.backgroundBlurStyle;
        this.systemBackgroundMaterial = init?.systemBackgroundMaterial;
        this.systemMaterialStyle = init?.systemMaterialStyle ?? ToolBarV2MaterialStyle.NONE;
        this.groupSpace = init?.groupSpace;
        this.itemSize = init?.itemSize;
        this.fontSize = init?.fontSize;
        this.borderWidth = init?.borderWidth;
        this.borderColor = init?.borderColor;
        this.borderRadius = init?.borderRadius;
        this.stateEffect = init?.stateEffect;
    }
};
__decorate([
    Trace
], ToolBarV2StyleConfigs.prototype, 'padding', void 0);
__decorate([
    Trace
], ToolBarV2StyleConfigs.prototype, 'backgroundColor', void 0);
__decorate([
    Trace
], ToolBarV2StyleConfigs.prototype, 'backgroundBlurStyle', void 0);
__decorate([
    Trace
], ToolBarV2StyleConfigs.prototype, 'systemBackgroundMaterial', void 0);
__decorate([
    Trace
], ToolBarV2StyleConfigs.prototype, 'systemMaterialStyle', void 0);
__decorate([
    Trace
], ToolBarV2StyleConfigs.prototype, 'groupSpace', void 0);
__decorate([
    Trace
], ToolBarV2StyleConfigs.prototype, 'itemSize', void 0);
__decorate([
    Trace
], ToolBarV2StyleConfigs.prototype, 'fontSize', void 0);
__decorate([
    Trace
], ToolBarV2StyleConfigs.prototype, 'borderWidth', void 0);
__decorate([
    Trace
], ToolBarV2StyleConfigs.prototype, 'borderColor', void 0);
__decorate([
    Trace
], ToolBarV2StyleConfigs.prototype, 'borderRadius', void 0);
__decorate([
    Trace
], ToolBarV2StyleConfigs.prototype, 'stateEffect', void 0);
ToolBarV2StyleConfigs = __decorate([
    ObservedV2
], ToolBarV2StyleConfigs);

export { ToolBarV2StyleConfigs };

export var ToolBarV2ResizeMode;
(function (ToolBarV2ResizeMode) {
    ToolBarV2ResizeMode[ToolBarV2ResizeMode['NONE'] = 0] = 'NONE';
    ToolBarV2ResizeMode[ToolBarV2ResizeMode['ENABLED'] = 1] = 'ENABLED';
    ToolBarV2ResizeMode[ToolBarV2ResizeMode['START_PREFERRED'] = 2] = 'START_PREFERRED';
    ToolBarV2ResizeMode[ToolBarV2ResizeMode['END_PREFERRED'] = 3] = 'END_PREFERRED';
})(ToolBarV2ResizeMode || (ToolBarV2ResizeMode = {}));
let ToolBarV2ResizeConfigs = class ToolBarV2ResizeConfigs {
    constructor(init) {
        this.leading = init?.leading;
        this.main = init?.main;
        this.trailing = init?.trailing;
    }
};
__decorate([
    Trace
], ToolBarV2ResizeConfigs.prototype, 'leading', void 0);
__decorate([
    Trace
], ToolBarV2ResizeConfigs.prototype, 'main', void 0);
__decorate([
    Trace
], ToolBarV2ResizeConfigs.prototype, 'trailing', void 0);
ToolBarV2ResizeConfigs = __decorate([
    ObservedV2
], ToolBarV2ResizeConfigs);

export { ToolBarV2ResizeConfigs };

class AdvMarginFrameCallback extends FrameCallback {
    constructor(onFrameAction) {
        super();
        this.onFrameAction = onFrameAction;
    }

    onFrame(_frameTimeInNano) {
        this.onFrameAction();
    }
}

let AdvancedToolBarV2Modifier = AdvancedToolBarV2Modifier_1 = class AdvancedToolBarV2Modifier {
    constructor() {
        this.mainAxisLengthValue = LengthMetrics.percent(1);
        this.directionValue = Axis.Horizontal;
        this.axisLengthListeners = [];
    }

    addAxisLengthListener(listener) {
        if (!this.axisLengthListeners.includes(listener)) {
            this.axisLengthListeners.push(listener);
        }
    }

    removeAxisLengthListener(listener) {
        const index = this.axisLengthListeners.indexOf(listener);
        if (index >= 0) {
            this.axisLengthListeners.splice(index, 1);
        }
    }

    notifyAxisLengthChange(apply) {
        if (this.axisLengthListeners.length === 0) {
            apply();
            return;
        }
        const listeners = this.axisLengthListeners.slice();
        let hadOverflowMenu = false;
        for (let i = 0; i < listeners.length; i++) {
            if (listeners[i].prepare()) {
                hadOverflowMenu = true;
            }
        }
        const run = () => {
            apply();
            for (let i = 0; i < listeners.length; i++) {
                listeners[i].sync(this);
            }
        };
        if (!hadOverflowMenu) {
            for (let i = 0; i < listeners.length; i++) {
                if (listeners[i].runAnimated(run)) {
                    return;
                }
            }
        }
        run();
    }

    static isSameLengthMetrics(a, b) {
        if (a === b) {
            return true;
        }
        if (a === undefined || b === undefined) {
            return false;
        }
        return a.unit === b.unit && a.value === b.value;
    }

    mainAxisLength(value) {
        if (AdvancedToolBarV2Modifier_1.isSameLengthMetrics(this.mainAxisLengthValue, value)) {
            return this;
        }
        this.notifyAxisLengthChange(() => {
            this.mainAxisLengthValue = value;
        });
        return this;
    }

    crossAxisLength(value) {
        if (AdvancedToolBarV2Modifier_1.isSameLengthMetrics(this.crossAxisLengthValue, value)) {
            return this;
        }
        this.notifyAxisLengthChange(() => {
            this.crossAxisLengthValue = value;
        });
        return this;
    }

    direction(value) {
        this.directionValue = value;
        return this;
    }

    style(styleConfigs) {
        this.styleConfigsValue = styleConfigs;
        return this;
    }

    overflowMenuStyle(menuStyle) {
        this.overflowMenuStyleValue = menuStyle;
        return this;
    }

    resizeConfigs(configs) {
        this.resizeConfigsValue = configs;
        return this;
    }
};
__decorate([
    Trace
], AdvancedToolBarV2Modifier.prototype, 'mainAxisLengthValue', void 0);
__decorate([
    Trace
], AdvancedToolBarV2Modifier.prototype, 'crossAxisLengthValue', void 0);
__decorate([
    Trace
], AdvancedToolBarV2Modifier.prototype, 'directionValue', void 0);
__decorate([
    Trace
], AdvancedToolBarV2Modifier.prototype, 'styleConfigsValue', void 0);
__decorate([
    Trace
], AdvancedToolBarV2Modifier.prototype, 'overflowMenuStyleValue', void 0);
__decorate([
    Trace
], AdvancedToolBarV2Modifier.prototype, 'resizeConfigsValue', void 0);
AdvancedToolBarV2Modifier = AdvancedToolBarV2Modifier_1 = __decorate([
    ObservedV2
], AdvancedToolBarV2Modifier);

export { AdvancedToolBarV2Modifier };
let ToolBarV2Modifier = class ToolBarV2Modifier {
    constructor() {
        this.backgroundColorValue = {
            'id': 125829483,
            'type': 10001,
            params: ['sys.color.ohos_id_color_toolbar_bg'],
            'bundleName': '__harDefaultBundleName__',
            'moduleName': '__harDefaultModuleName__'
        };
        this.heightValue = LengthMetrics.vp(DEFAULT_TOOLBAR_HEIGHT);
        this.stateEffectValue = true;
        this.paddingValue = LengthMetrics.resource({
            'id': 125830931,
            'type': 10002,
            params: ['sys.float.padding_level12'],
            'bundleName': '__harDefaultBundleName__',
            'moduleName': '__harDefaultModuleName__'
        });
    }

    applyNormalAttribute(instance) {
        instance.backgroundColor(this.backgroundColorValue ?? {
            'id': 125829483,
            'type': 10001,
            params: ['sys.color.ohos_id_color_toolbar_bg'],
            'bundleName': '__harDefaultBundleName__',
            'moduleName': '__harDefaultModuleName__'
        });
    }

    backgroundColor(backgroundColor) {
        this.backgroundColorValue = backgroundColor.color;
        return this;
    }

    height(height) {
        this.heightValue = height;
        return this;
    }

    stateEffect(stateEffect) {
        this.stateEffectValue = stateEffect;
        return this;
    }

    padding(padding) {
        this.paddingValue = padding;
        return this;
    }
};
__decorate([
    Trace
], ToolBarV2Modifier.prototype, 'backgroundColorValue', void 0);
__decorate([
    Trace
], ToolBarV2Modifier.prototype, 'heightValue', void 0);
__decorate([
    Trace
], ToolBarV2Modifier.prototype, 'stateEffectValue', void 0);
__decorate([
    Trace
], ToolBarV2Modifier.prototype, 'paddingValue', void 0);
ToolBarV2Modifier = __decorate([
    ObservedV2
], ToolBarV2Modifier);

export { ToolBarV2Modifier };
let ToolBarV2Theme = class ToolBarV2Theme {
    constructor() {
        this.iconPrimaryColor = {
            'id': 125830991,
            'type': 10001,
            params: ['sys.color.icon_primary'],
            'bundleName': '__harDefaultBundleName__',
            'moduleName': '__harDefaultModuleName__'
        };
        this.iconActivePrimaryColor = {
            'id': 125830995,
            'type': 10001,
            params: ['sys.color.icon_emphasize'],
            'bundleName': '__harDefaultBundleName__',
            'moduleName': '__harDefaultModuleName__'
        };
        this.iconOnPrimaryColor = {
            'id': 125831057,
            'type': 10001,
            params: ['sys.color.icon_on_primary'],
            'bundleName': '__harDefaultBundleName__',
            'moduleName': '__harDefaultModuleName__'
        };
        this.fontPrimaryColor = {
            'id': 125830982,
            'type': 10001,
            params: ['sys.color.font_primary'],
            'bundleName': '__harDefaultBundleName__',
            'moduleName': '__harDefaultModuleName__'
        };
        this.fontActivatedPrimaryColor = {
            'id': 125830986,
            'type': 10001,
            params: ['sys.color.font_emphasize'],
            'bundleName': '__harDefaultBundleName__',
            'moduleName': '__harDefaultModuleName__'
        };
        this.fontSecondaryColor = {
            'id': 125830983,
            'type': 10001,
            params: ['sys.color.font_secondary'],
            'bundleName': '__harDefaultBundleName__',
            'moduleName': '__harDefaultModuleName__'
        };
    }
};
__decorate([
    Trace
], ToolBarV2Theme.prototype, 'iconPrimaryColor', void 0);
__decorate([
    Trace
], ToolBarV2Theme.prototype, 'iconActivePrimaryColor', void 0);
__decorate([
    Trace
], ToolBarV2Theme.prototype, 'iconOnPrimaryColor', void 0);
__decorate([
    Trace
], ToolBarV2Theme.prototype, 'fontPrimaryColor', void 0);
__decorate([
    Trace
], ToolBarV2Theme.prototype, 'fontActivatedPrimaryColor', void 0);
__decorate([
    Trace
], ToolBarV2Theme.prototype, 'fontSecondaryColor', void 0);
ToolBarV2Theme = __decorate([
    ObservedV2
], ToolBarV2Theme);

function advLayoutCurve() {
    return curves.interpolatingSpring(0, 1, ADV_LAYOUT_SPRING_STIFFNESS, ADV_LAYOUT_SPRING_DAMPING);
}

function advItemTransition() {
    const effect = TransitionEffect.scale({ x: ADV_ITEM_SCALE_MIN, y: ADV_ITEM_SCALE_MIN })
        .animation({
            curve: curves.trailOptimizedInterpolatingSpring(0, 1, ADV_ITEM_SPRING_STIFFNESS, ADV_ITEM_SPRING_DAMPING,
                TRAIL_OPTIMIZATION),
            duration: ADV_ITEM_SPRING_DURATION,
        })
        .combine(TransitionEffect.OPACITY.animation({
            curve: curves.trailOptimizedInterpolatingSpring(0, 1, ADV_ITEM_OPACITY_SPRING_STIFFNESS,
                ADV_ITEM_OPACITY_SPRING_DAMPING, TRAIL_OPTIMIZATION),
            duration: ADV_ITEM_SPRING_DURATION,
        }));
    return TransitionEffect.asymmetric(effect, effect);
}

class ToolBarParamUtils {
    static getEffectivePlacement(placement, defaultPlacement = ToolBarV2ItemPlacement.MAIN) {
        if (placement === ToolBarV2ItemPlacement.MAIN || placement === ToolBarV2ItemPlacement.LEADING ||
            placement === ToolBarV2ItemPlacement.TRAILING) {
            return placement;
        }
        return defaultPlacement;
    }

    static normalizeAdvAreaResizeMode(mode, defaultMode = ToolBarV2ResizeMode.NONE) {
        if (mode === ToolBarV2ResizeMode.ENABLED ||
            mode === ToolBarV2ResizeMode.START_PREFERRED ||
            mode === ToolBarV2ResizeMode.END_PREFERRED) {
            return mode;
        }
        return defaultMode;
    }
}

class ToolBarBuoyUtils {
    static getBuoyDragScale(h) {
        if (h <= 40) {
            return 1.35;
        }
        if (h <= 72) {
            return 1.35 - (h - 40) / 32 * 0.35;
        }
        return 72 / h;
    }
}

let ToolBarBuoyContext = class ToolBarBuoyContext {
    constructor(isItemHidden, bridge) {
        this.advEntries = [];
        this.advBuoyEntry = undefined;
        this.bridge = bridge;
        this.isItemHidden = isItemHidden;
    }

    updateOnTouchEntry(entry) {
        this.advBuoyEntry = entry;
    }

    hasCustomBuoyContent() {
        return this.bridge?.buoyIcon !== undefined ||
            this.bridge?.buoySymbolModifier !== undefined ||
            this.bridge?.buoyHasBuilder === true;
    }

    checkBuoyEntryValid() {
        for (let i = 0; i < this.advEntries.length; i++) {
            if (this.advEntries[i] === this.advBuoyEntry) {
                return;
            }
        }
        this.advBuoyEntry = undefined;
    }

    isGroupHidden(group) {
        for (let i = 0; i < group.items.length; i++) {
            if (!this.isItemHidden(group.items[i])) {
                return false;
            }
        }
        return true;
    }

    isEntryHidden(entry) {
        if (entry instanceof ToolBarV2ItemGroup) {
            return this.isGroupHidden(entry);
        } else {
            return this.isItemHidden(entry);
        }
    }

    isEntryActivated(entry) {
        if (entry instanceof AdvancedToolBarV2Item) {
            return entry.isActivated();
        }
        for (let i = 0; i < entry.items.length; i++) {
            const item = entry.items[i];
            if (item.isActivated()) {
                return true;
            }
        }
        return false;
    }

    getBuoyRepresentativeEntry() {
        this.checkBuoyEntryValid();
        if (this.advBuoyEntry !== undefined) {
            if (!this.isEntryHidden(this.advBuoyEntry)) {
                return this.advBuoyEntry;
            }
        }
        let firstEntry = undefined;
        for (let i = 0; i < this.advEntries.length; i++) {
            const entry = this.advEntries[i];
            if (this.isEntryHidden(entry)) {
                continue;
            }
            if (this.isEntryActivated(entry)) {
                return entry;
            }
            if (firstEntry === undefined) {
                firstEntry = entry;
            }
        }
        return firstEntry;
    }

    getBuoyGroupRepresentativeItem(group) {
        if (this.hasCustomBuoyContent()) {
            return undefined;
        }
        let firstItem = undefined;
        for (let i = 0; i < group.items.length; i++) {
            const item = group.items[i];
            if (this.isItemHidden(item) || item.icon === undefined) {
                continue;
            }
            if (item.state === ToolBarV2ItemState.ACTIVATE) {
                return item;
            }
            if (firstItem === undefined) {
                firstItem = item;
            }
        }
        return firstItem;
    }

    getBuoyRepresentativeItem() {
        const entry = this.getBuoyRepresentativeEntry();
        if (!(entry instanceof ToolBarV2ItemGroup)) {
            return entry;
        }
        return this.getBuoyGroupRepresentativeItem(entry);
    }

    isBuoyEntry(entry) {
        return this.getBuoyRepresentativeEntry() === entry;
    }
};
__decorate([
    Trace
], ToolBarBuoyContext.prototype, 'advEntries', void 0);
ToolBarBuoyContext = __decorate([
    ObservedV2
], ToolBarBuoyContext);

class BuoyCustomBuilderHost extends ViewV2 {
    constructor(parent, params, __localStorage, elmtId = -1, paramsLambda, extraInfo) {
        super(parent, elmtId, extraInfo);
        this.content = 'content' in params ? params.content : undefined;
        this.finalizeConstruction();
    }

    resetStateVarsOnReuse(params) {
        this.content = 'content' in params ? params.content : undefined;
    }

    initialRender() {
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            Stack.create();
            Stack.width('100%');
            Stack.height('100%');
            Stack.alignContent(Alignment.Center);
        }, Stack);
        this.content.bind(this)();
        Stack.pop();
    }

    rerender() {
        this.updateDirtyElements();
    }
}

let ToolBarAnimationContext = class ToolBarAnimationContext {
};
ToolBarAnimationContext = __decorate([
    ObservedV2
], ToolBarAnimationContext);

export class ToolBarV2 extends ViewV2 {
    constructor(parent, params, __localStorage, elmtId = -1, paramsLambda, extraInfo) {
        super(parent, elmtId, extraInfo);
        this.initParam('toolBarList', (params && 'toolBarList' in params) ? params.toolBarList : undefined);
        this.initParam('activatedIndex', (params && 'activatedIndex' in params) ? params.activatedIndex : -1);
        this.initParam('dividerModifier',
            (params && 'dividerModifier' in params) ? params.dividerModifier : new DividerModifier());
        this.initParam('toolBarModifier',
            (params && 'toolBarModifier' in params) ? params.toolBarModifier : new ToolBarV2Modifier()
                .padding(LengthMetrics.resource({
                    'id': 125830931,
                    'type': 10002,
                    params: ['sys.float.padding_level12'],
                    'bundleName': '__harDefaultBundleName__',
                    'moduleName': '__harDefaultModuleName__'
                }))
                .stateEffect(true)
                .height(LengthMetrics.vp(DEFAULT_TOOLBAR_HEIGHT)));
        this.initParam('advancedToolBarModifier',
            (params && 'advancedToolBarModifier' in params) ? params.advancedToolBarModifier : undefined);
        this.bridge = undefined;
        this.advAreaOverallAlign = ToolBarV2ItemPlacement.MAIN;
        this.localActivatedIndex = -1;
        this.menuContent = [];
        this.fontSize = 1;
        this.theme = new ToolBarV2Theme();
        this.isAdvancedMode = false;
        this.advMainAxisSize = 0;
        this.advHoveredItems = new Set();
        this.advEnteringMarginItems = new Set();
        this.advEnteringMarginEntries = new Set();
        this.advExitingItems = new Set();
        this.advExitingEntries = new Set();
        this.advExitingFadedItems = new Set();
        this.advExitingFadedEntries = new Set();
        this.advTitleConfigs = undefined;
        this.itemContentBuilder = 'itemContentBuilder' in params ? params.itemContentBuilder : undefined;
        this.advEntries = [];
        this.advEntriesRevision = 0;
        this.advWrappedItems = new Map();
        this.advHiddenItems = [];
        this.advVisibilityRevision = 0;
        this.advTitleRenderWidth = 0;
        this.advMainFlowOffset = 0;
        this.advMainClamped = false;
        this.advRenderMetricsCache = undefined;
        this.advRenderMetricsKey = '';
        this.constraintMaxWidth = undefined;
        this.constraintMaxHeight = undefined;
        this.advAreaManualMainSizes = new Map();
        this.advAreaResizePlacement = undefined;
        this.advAreaResizeIsStart = false;
        this.advAreaResizeStartSize = 0;
        this.advAreaResizeLimitedByToolbar = false;
        this.advAreaResizeBoundsCache = new Map();
        this.advAreaResizeBoundsKey = '';
        this.advTitleGone = false;
        this.advTitleBlur = 0;
        this.advTitleOpacity = 1;
        this.advTitleVisibleApplied = false;
        this.advTitleVisibleValue = true;
        this.advEffectComponentEnabled = false;
        this.advEffectComponentDecided = false;
        this.advOverflowMenuShowItem = undefined;
        this.advOverflowMenuOpen = false;
        this.layoutDirectionRtl = false;
        this.sysConfigUpdatedCallback = {
            onLanguageUpdated: (language) => {
                this.layoutDirectionRtl = i18n.isRTL(language);
            }
        };
        this.buoyContext = new ToolBarBuoyContext((item) => {
            if (item.isAdvOverflowTrigger() && this.advHiddenItems.length === 0) {
                return true;
            }
            return this.isAdvItemHidden(item);
        }, this.bridge);
        this.advGroupFadeProgress = 1;
        this.advGroupFadeTarget = false;
        this.advGroupFadeInitialized = false;
        this.advBuoyItemFadeProgress = 1;
        this.advTitleShowTimer = -1;
        this.advTitleHideTimer = -1;
        this.advTitleTransitionVersion = 0;
        this.attachedAdvModifier = undefined;
        this.lastSyncedMainAxis = undefined;
        this.lastSyncedCrossAxis = undefined;
        this.advAxisConfigAnimating = false;
        this.advAxisConfigAddedExiting = false;
        this.advInitialSettled = false;
        this.advEnteringMarginToken = 0;
        this.advExitingToken = 0;
        this.advPrevOverflowVisible = new Set();
        this.axisLengthListener = {
            prepare: () => this.prepareAxisConfigChange(),
            sync: (source) => {
                this.syncAxisConfigChange(source);
            },
            runAnimated: (action) => this.runAxisConfigAnimated(action),
        };
        this.advTitleDeclIndex = -1;
        this.advTitleDeclItem = undefined;
        this.advTitleNaturalWidth = 0;
        this.advIsComputingVisibility = false;
        this.advTitleSignature = '';
        this.advItemOriginalIndex = new Map();
        this.itemCardTextMaxLine = 1;
        this.itemDialogId = undefined;
        this.isFollowSystem = false;
        this.maxFontSizeScale = 3.2;
        this.moreItem = new ToolBarV2Item({
            content: new ToolBarV2ItemText({
                text: {
                    'id': 125833704,
                    'type': 10003,
                    params: ['sys.string.ohos_toolbar_more'],
                    'bundleName': '__harDefaultBundleName__',
                    'moduleName': '__harDefaultModuleName__'
                },
            }),
            icon: new ToolBarV2ItemImage({
                src: PUBLIC_MORE
            })
        });
        this.moreText = {
            'id': 125833704,
            'type': 10003,
            params: ['sys.string.ohos_toolbar_more'],
            'bundleName': '__harDefaultBundleName__',
            'moduleName': '__harDefaultModuleName__'
        };
        this.advSeedApplied = false;
        this.advRecomputeScheduled = false;
        this.advRecomputeRetry = 0;
        this.advStableBudget = -1;
        this.advBudgetSeeded = false;
        this.finalizeConstruction();
    }

    resetStateVarsOnReuse(params) {
        this.resetParam('toolBarList', (params && 'toolBarList' in params) ? params.toolBarList : undefined);
        this.resetParam('activatedIndex', (params && 'activatedIndex' in params) ? params.activatedIndex : -1);
        this.resetParam('dividerModifier',
            (params && 'dividerModifier' in params) ? params.dividerModifier : new DividerModifier());
        this.resetParam('toolBarModifier',
            (params && 'toolBarModifier' in params) ? params.toolBarModifier : new ToolBarV2Modifier()
                .padding(LengthMetrics.resource({
                    'id': 125830931,
                    'type': 10002,
                    params: ['sys.float.padding_level12'],
                    'bundleName': '__harDefaultBundleName__',
                    'moduleName': '__harDefaultModuleName__'
                }))
                .stateEffect(true)
                .height(LengthMetrics.vp(DEFAULT_TOOLBAR_HEIGHT)));
        this.resetParam('advancedToolBarModifier',
            (params && 'advancedToolBarModifier' in params) ? params.advancedToolBarModifier : undefined);
        this.resetConsumer('bridge', undefined);
        this.advAreaOverallAlign = ToolBarV2ItemPlacement.MAIN;
        this.localActivatedIndex = -1;
        this.menuContent = [];
        this.fontSize = 1;
        this.theme = new ToolBarV2Theme();
        this.isAdvancedMode = false;
        this.advMainAxisSize = 0;
        this.advHoveredItems = new Set();
        this.advEnteringMarginItems = new Set();
        this.advEnteringMarginEntries = new Set();
        this.advExitingItems = new Set();
        this.advExitingEntries = new Set();
        this.advExitingFadedItems = new Set();
        this.advExitingFadedEntries = new Set();
        this.advTitleConfigs = undefined;
        this.itemContentBuilder = 'itemContentBuilder' in params ? params.itemContentBuilder : undefined;
        this.advEntries = [];
        this.advEntriesRevision = 0;
        this.advHiddenItems = [];
        this.advVisibilityRevision = 0;
        this.advTitleRenderWidth = 0;
        this.advMainFlowOffset = 0;
        this.advMainClamped = false;
        this.constraintMaxWidth = undefined;
        this.constraintMaxHeight = undefined;
        this.advAreaManualMainSizes = new Map();
        this.advAreaResizePlacement = undefined;
        this.advAreaResizeIsStart = false;
        this.advTitleGone = false;
        this.advTitleBlur = 0;
        this.advTitleOpacity = 1;
        this.advOverflowMenuShowItem = undefined;
        this.advOverflowMenuOpen = false;
        this.layoutDirectionRtl = false;
        this.resetComputed('advPlainItemsSyncKey');
        this.resetComputed('advTitleVisible');
        this.advGroupFadeProgress = 1;
        this.advBuoyItemFadeProgress = 1;
        this.resetComputed('menus');
        this.resetComputed('mainAxisConfig');
        this.resetComputed('crossAxisConfig');
        this.resetComputed('leadingResizeMode');
        this.resetComputed('mainResizeMode');
        this.resetComputed('trailingResizeMode');
        this.resetMonitorsOnReuse();
    }

    closeAdvOverflowMenu() {
        this.advOverflowMenuOpen = false;
        if (this.advOverflowMenuShowItem !== undefined) {
            this.advOverflowMenuShowItem = undefined;
        }
    }

    get advPlainItemsSyncKey() {
        let key = '';
        for (let i = 0; i < this.toolBarList.length; i++) {
            const raw = this.toolBarList[i];
            if (raw instanceof AdvancedToolBarV2Item) {
                continue;
            }
            const icon = raw.icon;
            let iconKey = 'none';
            if (icon !== undefined) {
                if (icon instanceof ToolBarV2SymbolGlyph) {
                    iconKey = 'symbol';
                } else {
                    const src = icon.src;
                    iconKey = typeof src === 'string' ? `image:${src}` : `res:${src.id ?? ''}`;
                }
            }
            key += `${i}|${raw.state}|${raw.action !== undefined}|${raw.accessibilityText ?? ''}|` +
                `${raw.accessibilityDescription ?? ''}|${raw.accessibilityLevel ?? ''}|` +
                `${raw.content?.text ?? ''}|${iconKey};`;
        }
        return key;
    }

    updateFromToolBarV2Item(wrapped, raw) {
        if (wrapped.content !== raw.content) {
            wrapped.content = raw.content;
        }
        if (wrapped.icon !== raw.icon) {
            wrapped.icon = raw.icon;
        }
        if (wrapped.state !== raw.state) {
            wrapped.state = raw.state;
        }
        if (wrapped.action !== raw.action) {
            wrapped.action = raw.action;
        }
        if (wrapped.accessibilityText !== raw.accessibilityText) {
            wrapped.accessibilityText = raw.accessibilityText;
        }
        if (wrapped.accessibilityDescription !== raw.accessibilityDescription) {
            wrapped.accessibilityDescription = raw.accessibilityDescription;
        }
        if (wrapped.accessibilityLevel !== raw.accessibilityLevel) {
            wrapped.accessibilityLevel = raw.accessibilityLevel;
        }
    }

    onAdvPlainItemsSync() {
        for (let i = 0; i < this.toolBarList.length; i++) {
            const raw = this.toolBarList[i];
            if (raw instanceof AdvancedToolBarV2Item) {
                continue;
            }
            const wrapped = this.advWrappedItems.get(raw);
            if (wrapped === undefined) {
                continue;
            }
            this.updateFromToolBarV2Item(wrapped, raw);
        }
    }

    get advTitleVisible() {
        return this.advTitleConfigs?.visible ?? true;
    }

    onAdvTitleVisibleComputedChange() {
        this.onAdvTitleVisibleChange();
    }

    get menus() {
        this.menuContent = [];
        this.toolBarList.forEach((value, index) => {
            if (index >= TOOLBAR_MAX_LENGTH - 1) {
                this.menuContent.push({
                    value: this.toolBarList[index].content.text,
                    action: () => {
                        let callback = this.toolBarList[index].action;
                        if (callback) {
                            callback(index);
                        }
                    },
                    enabled: this.toolBarList[index].state !== ToolBarV2ItemState.DISABLE,
                });
            }
        });
        return this.menuContent;
    }

    onActivateIndexChange(monitor) {
        this.localActivatedIndex = monitor.value('activatedIndex')?.now ?? -1;
    }

    onToolBarListChange(monitor) {
        if (this.isAdvancedMode) {
            this.rebuildAdvState();
        }
    }

    get mainAxisConfig() {
        return this.advancedToolBarModifier?.mainAxisLengthValue;
    }

    get crossAxisConfig() {
        return this.advancedToolBarModifier?.crossAxisLengthValue;
    }

    attachAdvModifier(modifier) {
        if (this.attachedAdvModifier === modifier) {
            return;
        }
        if (this.attachedAdvModifier) {
            this.attachedAdvModifier.removeAxisLengthListener(this.axisLengthListener);
        }
        this.attachedAdvModifier = modifier;
        if (modifier) {
            modifier.addAxisLengthListener(this.axisLengthListener);
        }
    }

    prepareAxisConfigChange() {
        const hadOverflowMenu = this.advOverflowMenuShowItem !== undefined;
        if (hadOverflowMenu) {
            this.advOverflowMenuShowItem = undefined;
        }
        return hadOverflowMenu;
    }

    syncAxisConfigChange(source) {
        if (this.attachedAdvModifier !== source) {
            return;
        }
        this.lastSyncedMainAxis = this.advancedToolBarModifier?.mainAxisLengthValue;
        this.lastSyncedCrossAxis = this.advancedToolBarModifier?.crossAxisLengthValue;
        if (this.bridge?.onAxisConfigChange) {
            this.bridge.onAxisConfigChange();
        } else if (this.isAdvancedMode && !this.isBuoyMode()) {
            const main = this.getEffectiveMainAxisLength();
            if (main.unit !== LengthUnit.PERCENT) {
                this.advBudgetSeeded = false;
                this.computeAdvVisibility(undefined, false, true);
            }
        }
    }

    runAxisConfigAnimated(action) {
        const uiContext = this.getUIContext();
        if (uiContext && !this.isBuoyMode()) {
            this.advAxisConfigAnimating = true;
            this.advAxisConfigAddedExiting = false;
            try {
                uiContext.animateTo({
                    curve: advLayoutCurve(),
                    duration: ADV_LAYOUT_SPRING_DURATION,
                }, () => {
                    action();
                });
                if (this.advAxisConfigAddedExiting) {
                    this.startAdvExitingFade(uiContext);
                }
            } finally {
                this.advAxisConfigAnimating = false;
                this.advAxisConfigAddedExiting = false;
            }
            return true;
        }
        return false;
    }

    onAdvancedToolBarModifierChange() {
        this.attachAdvModifier(this.advancedToolBarModifier);
    }

    onMainAxisConfigChange() {
        const current = this.advancedToolBarModifier?.mainAxisLengthValue;
        if (current === this.lastSyncedMainAxis) {
            return;
        }
        this.lastSyncedMainAxis = current;
        this.bridge?.onAxisConfigChange?.();
    }

    onCrossAxisConfigChange() {
        const current = this.advancedToolBarModifier?.crossAxisLengthValue;
        if (current === this.lastSyncedCrossAxis) {
            return;
        }
        this.lastSyncedCrossAxis = current;
        this.bridge?.onAxisConfigChange?.();
    }

    get leadingResizeMode() {
        return ToolBarParamUtils.normalizeAdvAreaResizeMode(this.advancedToolBarModifier?.resizeConfigsValue?.leading);
    }

    get mainResizeMode() {
        return ToolBarParamUtils.normalizeAdvAreaResizeMode(this.advancedToolBarModifier?.resizeConfigsValue?.main);
    }

    get trailingResizeMode() {
        return ToolBarParamUtils.normalizeAdvAreaResizeMode(this.advancedToolBarModifier?.resizeConfigsValue?.trailing);
    }

    onLeadingResizeModeChange(monitor) {
        this.onAdvAreaResizeModeChange(ToolBarV2ItemPlacement.LEADING,
            monitor.value()?.now ?? ToolBarV2ResizeMode.NONE);
    }

    onMainResizeModeChange(monitor) {
        this.onAdvAreaResizeModeChange(ToolBarV2ItemPlacement.MAIN, monitor.value()?.now ?? ToolBarV2ResizeMode.NONE);
    }

    onTrailingResizeModeChange(monitor) {
        this.onAdvAreaResizeModeChange(ToolBarV2ItemPlacement.TRAILING,
            monitor.value()?.now ?? ToolBarV2ResizeMode.NONE);
    }

    aboutToAppear() {
        this.layoutDirectionRtl = i18n.isRTL(i18n.System.getSystemLocale());
        this.getUIContext()
            .getHostContext()?.getApplicationContext()?.onSystemConfigurationUpdated(this.sysConfigUpdatedCallback);
        this.localActivatedIndex = this.activatedIndex ?? -1;
        this.isAdvancedMode = this.advancedToolBarModifier !== undefined;
        this.lastSyncedMainAxis = this.advancedToolBarModifier?.mainAxisLengthValue;
        this.lastSyncedCrossAxis = this.advancedToolBarModifier?.crossAxisLengthValue;
        this.attachAdvModifier(this.advancedToolBarModifier);
        this.seedAdvVisibilityFromCache();
        if (this.bridge && this.advancedToolBarModifier) {
            this.bridge.setDirection = (dir) => {
                if (this.bridge?.directionValue !== dir) {
                    if (this.bridge) {
                        this.bridge.directionValue = dir;
                    }
                    this.advAreaResizePlacement = undefined;
                    this.advAreaResizeLimitedByToolbar = false;
                }
            };
            this.bridge.getEffectiveMainAxisVp = (percentRef) => {
                return this.getAdvMainAxisBudget(percentRef);
            };
            this.bridge.getEffectiveCrossAxisVp = (percentRef) => {
                return this.getEffectiveToolBarCross(percentRef);
            };
            this.bridge.setConstraintMaxSize = (maxWidth, maxHeight) => {
                const widthLimit = maxWidth !== undefined && maxWidth >= 0 ? maxWidth : undefined;
                const heightLimit = maxHeight !== undefined && maxHeight >= 0 ? maxHeight : undefined;
                if (this.constraintMaxWidth !== widthLimit) {
                    this.constraintMaxWidth = widthLimit;
                }
                if (this.constraintMaxHeight !== heightLimit) {
                    this.constraintMaxHeight = heightLimit;
                }
            };
            this.bridge.setAdvAreaAlign = (placement) => {
                if (this.advAreaOverallAlign !== placement) {
                    this.advAreaOverallAlign = placement;
                }
            };
            this.bridge.updateComputedAdvAreaRects = (mainRef, crossRef) => {
                this.updateComputedAdvAreaRects(mainRef, crossRef);
            };
            this.bridge.setGroupFade = (active) => {
                this.setAdvGroupFade(active);
            };
            this.bridge.isResizing = () => {
                return this.advAreaResizePlacement !== undefined;
            };
            this.bridge.stopResize = () => {
                this.abortResizeSession();
            };
            this.bridge.closeOverflowMenu = () => {
                this.closeAdvOverflowMenu();
            };
            this.bridge.onAccessorReady?.();
        }
        try {
            this.isFollowSystem = this.getUIContext()?.isFollowingSystemFontScale();
            this.maxFontSizeScale = this.getUIContext()?.getMaxFontScale();
        } catch (err) {
            let code = err?.code;
            let message = err?.message;
            hilog.error(0x3900, 'Ace', `Faild to toolBarV2 getMaxFontScale, code: ${code}, message: ${message}`);
        }
        if (this.isAdvancedMode) {
            this.rebuildAdvState(false);
            this.decideAdvEffectComponent();
        }
    }

    onWillApplyTheme(theme) {
        this.theme.iconPrimaryColor = theme.colors.iconPrimary;
        this.theme.iconActivePrimaryColor = theme.colors.iconEmphasize;
        this.theme.iconOnPrimaryColor = theme.colors.iconOnPrimary;
        this.theme.fontPrimaryColor = theme.colors.fontPrimary;
        this.theme.fontActivatedPrimaryColor = theme.colors.fontEmphasize;
        this.theme.fontSecondaryColor = theme.colors.fontSecondary;
    }

    MoreTabBuilder(index, parent = null) {
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            Button.createWithChild({ type: ButtonType.Normal, stateEffect: false });
            Button.accessibilityGroup(true);
            Button.focusable(true);
            Button.focusOnTouch(true);
            Button.focusBox({
                margin: LengthMetrics.vp(FOCUS_BOX_MARGIN),
                strokeWidth: LengthMetrics.vp(FOCUS_BOX_BORDER_WIDTH),
                strokeColor: ColorMetrics.resourceColor({
                    'id': 125829180,
                    'type': 10001,
                    params: ['sys.color.ohos_id_color_focused_outline'],
                    'bundleName': '__harDefaultBundleName__',
                    'moduleName': '__harDefaultModuleName__'
                })
            });
            Button.width('100%');
            Button.height('100%');
            Button.bindMenu(this.menuContent, { placement: Placement.TopRight, offset: { x: -12, y: -10 } });
            Button.borderRadius({
                'id': 125829706,
                'type': 10002,
                params: ['sys.float.ohos_id_corner_radius_clicked'],
                'bundleName': '__harDefaultBundleName__',
                'moduleName': '__harDefaultModuleName__'
            });
            Button.backgroundColor(this.toolBarList[index].backgroundColor);
            Button.onHover((isHover) => {
                if (isHover) {
                    this.toolBarList[index].backgroundColor = {
                        'id': 125829168,
                        'type': 10001,
                        params: ['sys.color.ohos_id_color_hover'],
                        'bundleName': '__harDefaultBundleName__',
                        'moduleName': '__harDefaultModuleName__'
                    };
                } else {
                    this.toolBarList[index].backgroundColor = Color.Transparent;
                }
            });
            ViewStackProcessor.visualState('pressed');
            Button.backgroundColor((!this.toolBarModifier?.stateEffectValue) ?
                this.toolBarList[index].backgroundColor : {
                    'id': 125829165,
                    'type': 10001,
                    params: ['sys.color.ohos_id_color_click_effect'],
                    'bundleName': '__harDefaultBundleName__',
                    'moduleName': '__harDefaultModuleName__'
                });
            ViewStackProcessor.visualState();
            Button.gestureModifier(this.getItemGestureModifier(this.moreItem, index));
        }, Button);
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            Column.create();
            Column.width('100%');
            Column.height('100%');
            Column.justifyContent(FlexAlign.Center);
            Column.padding({
                start: LengthMetrics.resource({
                    'id': 125830921,
                    'type': 10002,
                    params: ['sys.float.padding_level2'],
                    'bundleName': '__harDefaultBundleName__',
                    'moduleName': '__harDefaultModuleName__'
                }),
                end: LengthMetrics.resource({
                    'id': 125830921,
                    'type': 10002,
                    params: ['sys.float.padding_level2'],
                    'bundleName': '__harDefaultBundleName__',
                    'moduleName': '__harDefaultModuleName__'
                }),
            });
            Column.borderRadius({
                'id': 125829706,
                'type': 10002,
                params: ['sys.float.ohos_id_corner_radius_clicked'],
                'bundleName': '__harDefaultBundleName__',
                'moduleName': '__harDefaultModuleName__'
            });
        }, Column);
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            SymbolGlyph.create(PUBLIC_MORE);
            SymbolGlyph.fontSize(IMAGE_SIZE);
            SymbolGlyph.fontColor([this.theme.iconPrimaryColor]);
            SymbolGlyph.draggable(false);
            SymbolGlyph.margin({
                bottom: {
                    'id': 125830920,
                    'type': 10002,
                    params: ['sys.float.padding_level1'],
                    'bundleName': '__harDefaultBundleName__',
                    'moduleName': '__harDefaultModuleName__'
                }
            });
        }, SymbolGlyph);
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            Text.create(this.moreText);
            Text.fontColor(this.theme.fontPrimaryColor);
            Text.fontSize({
                'id': 125829687,
                'type': 10002,
                params: ['sys.float.ohos_id_text_size_caption'],
                'bundleName': '__harDefaultBundleName__',
                'moduleName': '__harDefaultModuleName__'
            });
            Text.fontWeight(FontWeight.Medium);
            Text.maxLines(1);
            Text.textOverflow({ overflow: TextOverflow.Ellipsis });
            Text.textAlign(TextAlign.Center);
            Text.focusable(true);
            Text.focusOnTouch(true);
        }, Text);
        Text.pop();
        Column.pop();
        Button.pop();
    }

    TabBuilder(index, parent = null) {
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            Button.createWithChild({ type: ButtonType.Normal, stateEffect: false });
            Button.accessibilityGroup(true);
            Button.accessibilityText(this.toolBarList[index]?.accessibilityText ??
                this.toolBarList[index]?.content?.text);
            Button.accessibilityDescription(this.toolBarList[index]?.accessibilityDescription ?? '');
            Button.accessibilityLevel(this.toolBarList[index]?.accessibilityLevel ?? 'auto');
            Button.enabled(this.toolBarList[index]?.state !== ToolBarV2ItemState.DISABLE);
            Button.width('100%');
            Button.height('100%');
            Button.borderRadius({
                'id': 125829706,
                'type': 10002,
                params: ['sys.float.ohos_id_corner_radius_clicked'],
                'bundleName': '__harDefaultBundleName__',
                'moduleName': '__harDefaultModuleName__'
            });
            Button.focusable(!(this.toolBarList[index]?.state === ToolBarV2ItemState.DISABLE));
            Button.focusOnTouch(!(this.toolBarList[index]?.state === ToolBarV2ItemState.DISABLE));
            Button.focusBox({
                margin: LengthMetrics.vp(FOCUS_BOX_MARGIN),
                strokeWidth: LengthMetrics.vp(FOCUS_BOX_BORDER_WIDTH),
                strokeColor: ColorMetrics.resourceColor({
                    'id': 125829180,
                    'type': 10001,
                    params: ['sys.color.ohos_id_color_focused_outline'],
                    'bundleName': '__harDefaultBundleName__',
                    'moduleName': '__harDefaultModuleName__'
                })
            });
            Button.backgroundColor(this.toolBarList[index].backgroundColor);
            Button.onHover((isHover) => {
                if (isHover && this.toolBarList[index]?.state !== ToolBarV2ItemState.DISABLE) {
                    this.toolBarList[index].backgroundColor = {
                        'id': 125829168,
                        'type': 10001,
                        params: ['sys.color.ohos_id_color_hover'],
                        'bundleName': '__harDefaultBundleName__',
                        'moduleName': '__harDefaultModuleName__'
                    };
                } else {
                    this.toolBarList[index].backgroundColor = Color.Transparent;
                }
            });
            ViewStackProcessor.visualState('pressed');
            Button.backgroundColor((this.toolBarList[index]?.state === ToolBarV2ItemState.DISABLE) ||
                (!this.toolBarModifier?.stateEffectValue) ?
                this.toolBarList[index].backgroundColor : {
                    'id': 125829165,
                    'type': 10001,
                    params: ['sys.color.ohos_id_color_click_effect'],
                    'bundleName': '__harDefaultBundleName__',
                    'moduleName': '__harDefaultModuleName__'
                });
            ViewStackProcessor.visualState();
            Button.onClick(() => {
                this.clickEventAction(index);
            });
            Button.gestureModifier(this.getItemGestureModifier(this.toolBarList[index], index));
        }, Button);
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            Column.create();
            Column.justifyContent(FlexAlign.Center);
            Column.width('100%');
            Column.height('100%');
            Column.borderRadius({
                'id': 125829706,
                'type': 10002,
                params: ['sys.float.ohos_id_corner_radius_clicked'],
                'bundleName': '__harDefaultBundleName__',
                'moduleName': '__harDefaultModuleName__'
            });
            Column.padding({
                start: LengthMetrics.resource({
                    'id': 125830921,
                    'type': 10002,
                    params: ['sys.float.padding_level2'],
                    'bundleName': '__harDefaultBundleName__',
                    'moduleName': '__harDefaultModuleName__'
                }),
                end: LengthMetrics.resource({
                    'id': 125830921,
                    'type': 10002,
                    params: ['sys.float.padding_level2'],
                    'bundleName': '__harDefaultBundleName__',
                    'moduleName': '__harDefaultModuleName__'
                }),
            });
        }, Column);
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            If.create();
            if (this.toolBarList[index]?.symbol) {
                this.ifElseBranchUpdateFunction(0, () => {
                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                        SymbolGlyph.create();
                        SymbolGlyph.fontSize(IMAGE_SIZE);
                        SymbolGlyph.symbolEffect(new SymbolEffect(), false);
                        SymbolGlyph.attributeModifier.bind(this)(this.getToolBarSymbolModifier(index));
                        SymbolGlyph.margin({
                            bottom: {
                                'id': 125830920,
                                'type': 10002,
                                params: ['sys.float.padding_level1'],
                                'bundleName': '__harDefaultBundleName__',
                                'moduleName': '__harDefaultModuleName__'
                            }
                        });
                    }, SymbolGlyph);
                });
            } else if (Util.isSymbolResource(this.toolBarList[index]?.image?.src)) {
                this.ifElseBranchUpdateFunction(1, () => {
                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                        SymbolGlyph.create(this.toolBarList[index]?.image?.src);
                        SymbolGlyph.fontSize(IMAGE_SIZE);
                        SymbolGlyph.fontColor([this.getIconColor(index)]);
                        SymbolGlyph.margin({
                            bottom: {
                                'id': 125830920,
                                'type': 10002,
                                params: ['sys.float.padding_level1'],
                                'bundleName': '__harDefaultBundleName__',
                                'moduleName': '__harDefaultModuleName__'
                            }
                        });
                    }, SymbolGlyph);
                });
            } else {
                this.ifElseBranchUpdateFunction(2, () => {
                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                        Image.create(this.toolBarList[index]?.image?.src);
                        Image.width(IMAGE_SIZE);
                        Image.height(IMAGE_SIZE);
                        Image.fillColor(this.getIconColor(index));
                        Image.margin({
                            bottom: {
                                'id': 125830920,
                                'type': 10002,
                                params: ['sys.float.padding_level1'],
                                'bundleName': '__harDefaultBundleName__',
                                'moduleName': '__harDefaultModuleName__'
                            }
                        });
                        Image.objectFit(ImageFit.Contain);
                        Image.draggable(false);
                    }, Image);
                });
            }
        }, If);
        If.pop();
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            Text.create(this.toolBarList[index]?.content.text);
            Text.fontColor(this.getTextColor(index));
            Text.fontSize({
                'id': 125829687,
                'type': 10002,
                params: ['sys.float.ohos_id_text_size_caption'],
                'bundleName': '__harDefaultBundleName__',
                'moduleName': '__harDefaultModuleName__'
            });
            Text.maxFontSize({
                'id': 125829687,
                'type': 10002,
                params: ['sys.float.ohos_id_text_size_caption'],
                'bundleName': '__harDefaultBundleName__',
                'moduleName': '__harDefaultModuleName__'
            });
            Text.minFontSize(9);
            Text.fontWeight(FontWeight.Medium);
            Text.maxLines(1);
            Text.textOverflow({ overflow: TextOverflow.Ellipsis });
            Text.textAlign(TextAlign.Center);
            Text.focusable(!(this.toolBarList[index]?.state === ToolBarV2ItemState.DISABLE));
            Text.focusOnTouch(!(this.toolBarList[index]?.state === ToolBarV2ItemState.DISABLE));
        }, Text);
        Text.pop();
        Column.pop();
        Button.pop();
    }

    itemCardDialogBuilder(item, index, parent = null) {
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            If.create();
            if (item.content && item.content.text) {
                this.ifElseBranchUpdateFunction(0, () => {
                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                        Column.create();
                        Column.constraintSize({ minHeight: this.fontSize === MAX_FONT_SIZE ? MAX_DIALOG : MIN_DIALOG });
                    }, Column);
                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                        If.create();
                        if (item.symbol) {
                            this.ifElseBranchUpdateFunction(0, () => {
                                this.observeComponentCreation2((elmtId, isInitialRender) => {
                                    SymbolGlyph.create();
                                    SymbolGlyph.attributeModifier.bind(this)(this.getToolBarSymbolModifier(index));
                                    SymbolGlyph.symbolEffect(new SymbolEffect(), false);
                                    SymbolGlyph.fontColor([{
                                        'id': 125830991,
                                        'type': 10001,
                                        params: ['sys.color.icon_primary'],
                                        'bundleName': '__harDefaultBundleName__',
                                        'moduleName': '__harDefaultModuleName__'
                                    }]);
                                    SymbolGlyph.fontSize(DIALOG_IMAGE_SIZE);
                                    SymbolGlyph.margin({
                                        top: {
                                            'id': 125830933,
                                            'type': 10002,
                                            params: ['sys.float.padding_level24'],
                                            'bundleName': '__harDefaultBundleName__',
                                            'moduleName': '__harDefaultModuleName__'
                                        },
                                        bottom: {
                                            'id': 125830927,
                                            'type': 10002,
                                            params: ['sys.float.padding_level8'],
                                            'bundleName': '__harDefaultBundleName__',
                                            'moduleName': '__harDefaultModuleName__'
                                        },
                                    });
                                }, SymbolGlyph);
                            });
                        } else if (Util.isSymbolResource(item.image?.src)) {
                            this.ifElseBranchUpdateFunction(1, () => {
                                this.observeComponentCreation2((elmtId, isInitialRender) => {
                                    SymbolGlyph.create(item.image?.src);
                                    SymbolGlyph.fontColor([{
                                        'id': 125830991,
                                        'type': 10001,
                                        params: ['sys.color.icon_primary'],
                                        'bundleName': '__harDefaultBundleName__',
                                        'moduleName': '__harDefaultModuleName__'
                                    }]);
                                    SymbolGlyph.fontSize(DIALOG_IMAGE_SIZE);
                                    SymbolGlyph.margin({
                                        top: {
                                            'id': 125830933,
                                            'type': 10002,
                                            params: ['sys.float.padding_level24'],
                                            'bundleName': '__harDefaultBundleName__',
                                            'moduleName': '__harDefaultModuleName__'
                                        },
                                        bottom: {
                                            'id': 125830927,
                                            'type': 10002,
                                            params: ['sys.float.padding_level8'],
                                            'bundleName': '__harDefaultBundleName__',
                                            'moduleName': '__harDefaultModuleName__'
                                        },
                                    });
                                }, SymbolGlyph);
                            });
                        } else {
                            this.ifElseBranchUpdateFunction(2, () => {
                                this.observeComponentCreation2((elmtId, isInitialRender) => {
                                    Image.create(item.image?.src);
                                    Image.width(DIALOG_IMAGE_SIZE);
                                    Image.height(DIALOG_IMAGE_SIZE);
                                    Image.margin({
                                        top: {
                                            'id': 125830933,
                                            'type': 10002,
                                            params: ['sys.float.padding_level24'],
                                            'bundleName': '__harDefaultBundleName__',
                                            'moduleName': '__harDefaultModuleName__'
                                        },
                                        bottom: {
                                            'id': 125830927,
                                            'type': 10002,
                                            params: ['sys.float.padding_level8'],
                                            'bundleName': '__harDefaultBundleName__',
                                            'moduleName': '__harDefaultModuleName__'
                                        },
                                    });
                                    Image.fillColor({
                                        'id': 125830991,
                                        'type': 10001,
                                        params: ['sys.color.icon_primary'],
                                        'bundleName': '__harDefaultBundleName__',
                                        'moduleName': '__harDefaultModuleName__'
                                    });
                                }, Image);
                            });
                        }
                    }, If);
                    If.pop();
                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                        Column.create();
                        Column.width('100%');
                        Column.padding({
                            left: {
                                'id': 125830923,
                                'type': 10002,
                                params: ['sys.float.padding_level4'],
                                'bundleName': '__harDefaultBundleName__',
                                'moduleName': '__harDefaultModuleName__'
                            },
                            right: {
                                'id': 125830923,
                                'type': 10002,
                                params: ['sys.float.padding_level4'],
                                'bundleName': '__harDefaultBundleName__',
                                'moduleName': '__harDefaultModuleName__'
                            },
                            bottom: {
                                'id': 125830931,
                                'type': 10002,
                                params: ['sys.float.padding_level12'],
                                'bundleName': '__harDefaultBundleName__',
                                'moduleName': '__harDefaultModuleName__'
                            },
                        });
                    }, Column);
                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                        Text.create(item.content.text);
                        Text.fontSize(TEXT_TOOLBAR_DIALOG);
                        Text.textOverflow({ overflow: TextOverflow.Ellipsis });
                        Text.maxLines(this.itemCardTextMaxLine);
                        Text.width('100%');
                        Text.textAlign(TextAlign.Center);
                        Text.fontColor({
                            'id': 125830982,
                            'type': 10001,
                            params: ['sys.color.font_primary'],
                            'bundleName': '__harDefaultBundleName__',
                            'moduleName': '__harDefaultModuleName__'
                        });
                    }, Text);
                    Text.pop();
                    Column.pop();
                    Column.pop();
                });
            } else {
                this.ifElseBranchUpdateFunction(1, () => {
                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                        Column.create();
                        Column.constraintSize({ minHeight: this.fontSize === MAX_FONT_SIZE ? MAX_DIALOG : MIN_DIALOG });
                        Column.justifyContent(FlexAlign.Center);
                    }, Column);
                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                        If.create();
                        if (item.symbol) {
                            this.ifElseBranchUpdateFunction(0, () => {
                                this.observeComponentCreation2((elmtId, isInitialRender) => {
                                    SymbolGlyph.create();
                                    SymbolGlyph.attributeModifier.bind(this)(this.getToolBarSymbolModifier(index));
                                    SymbolGlyph.symbolEffect(new SymbolEffect(), false);
                                    SymbolGlyph.fontColor([{
                                        'id': 125830991,
                                        'type': 10001,
                                        params: ['sys.color.icon_primary'],
                                        'bundleName': '__harDefaultBundleName__',
                                        'moduleName': '__harDefaultModuleName__'
                                    }]);
                                    SymbolGlyph.fontSize(DIALOG_IMAGE_SIZE);
                                }, SymbolGlyph);
                            });
                        } else if (Util.isSymbolResource(item.image?.src)) {
                            this.ifElseBranchUpdateFunction(1, () => {
                                this.observeComponentCreation2((elmtId, isInitialRender) => {
                                    SymbolGlyph.create(item.image?.src);
                                    SymbolGlyph.fontColor([{
                                        'id': 125830991,
                                        'type': 10001,
                                        params: ['sys.color.icon_primary'],
                                        'bundleName': '__harDefaultBundleName__',
                                        'moduleName': '__harDefaultModuleName__'
                                    }]);
                                    SymbolGlyph.fontSize(DIALOG_IMAGE_SIZE);
                                }, SymbolGlyph);
                            });
                        } else {
                            this.ifElseBranchUpdateFunction(2, () => {
                                this.observeComponentCreation2((elmtId, isInitialRender) => {
                                    Image.create(item.image?.src);
                                    Image.width(DIALOG_IMAGE_SIZE);
                                    Image.height(DIALOG_IMAGE_SIZE);
                                    Image.fillColor({
                                        'id': 125830991,
                                        'type': 10001,
                                        params: ['sys.color.icon_primary'],
                                        'bundleName': '__harDefaultBundleName__',
                                        'moduleName': '__harDefaultModuleName__'
                                    });
                                }, Image);
                            });
                        }
                    }, If);
                    If.pop();
                    Column.pop();
                });
            }
        }, If);
        If.pop();
    }

    onMeasureSize(selfLayoutInfo, children, constraint) {
        this.fontSize = this.getFontSizeScale();
        let sizeResult = { height: 0, width: 0 };
        children.forEach((child) => {
            let childMeasureResult = child.measure(constraint);
            sizeResult.width = childMeasureResult.width;
            sizeResult.height = childMeasureResult.height;
        });
        return sizeResult;
    }

    isVertical() {
        return this.getEffectiveDirection() === Axis.Vertical;
    }

    getMainAnimScaleX() {
        return this.isVertical() ? 1 : (this.bridge?.animScaleX ?? 1);
    }

    getMainAnimScaleY() {
        return this.isVertical() ? (this.bridge?.animScaleY ?? 1) : 1;
    }

    getRootAnimScaleX() {
        return this.isVertical() ? (this.bridge?.animScaleX ?? 1) : 1;
    }

    getRootAnimScaleY() {
        return this.isVertical() ? 1 : (this.bridge?.animScaleY ?? 1);
    }

    setAdvGroupFade(active) {
        if (!this.advGroupFadeInitialized) {
            this.advGroupFadeInitialized = true;
            this.advGroupFadeTarget = active;
            this.advGroupFadeProgress = active ? 0 : 1;
            this.advBuoyItemFadeProgress = active ? 0 : 1;
            return;
        }
        if (this.advGroupFadeTarget === active) {
            return;
        }
        this.advGroupFadeTarget = active;
        Context.animateTo({
            duration: 300,
            curve: curves.trailOptimizedInterpolatingSpring(0, 1, 128, 18, TRAIL_OPTIMIZATION)
        }, () => {
            this.advGroupFadeProgress = active ? 0 : 1;
        });
        Context.animateTo({ curve: curves.trailOptimizedInterpolatingSpring(0, 1, 224, 22, TRAIL_OPTIMIZATION) },
            () => {
                this.advBuoyItemFadeProgress = active ? 0 : 1;
            });
    }

    isAdvItemCollapsed(item) {
        if (this.isBuoyMode()) {
            return false;
        }
        return this.advEnteringMarginItems.has(item) || this.advExitingItems.has(item);
    }

    isAdvEntryCollapsed(entry) {
        if (this.isBuoyMode()) {
            return false;
        }
        return this.advEnteringMarginEntries.has(entry) || this.advExitingEntries.has(entry);
    }

    isAdvItemOpacityCollapsed(item) {
        if (this.isBuoyMode()) {
            return false;
        }
        return this.advEnteringMarginItems.has(item) || this.advExitingFadedItems.has(item);
    }

    isAdvEntryOpacityCollapsed(entry) {
        if (this.isBuoyMode()) {
            return false;
        }
        return this.advEnteringMarginEntries.has(entry) || this.advExitingFadedEntries.has(entry);
    }

    getAdvItemOpacity(item) {
        if (this.isAdvItemOpacityCollapsed(item)) {
            return 0;
        }
        if (this.isBuoyFadingItem(item)) {
            return this.advBuoyItemFadeProgress;
        }
        return this.getEffectiveItemState(item) === ToolBarV2ItemState.DISABLE ? 0.4 : 1;
    }

    getAdvItemScale(item) {
        if (this.isAdvItemCollapsed(item)) {
            return { x: 0, y: 0 };
        }
        return {
            x: this.isBuoyFadingItem(item) ? 0.8 + 0.2 * this.advBuoyItemFadeProgress : 1,
            y: this.isBuoyFadingItem(item) ? 0.8 + 0.2 * this.advBuoyItemFadeProgress : 1
        };
    }

    getAdvGroupOpacity(group) {
        if (this.isAdvEntryOpacityCollapsed(group)) {
            return 0;
        }
        return this.isBuoyMode() && !this.isBuoyGroup(group) ? this.advGroupFadeProgress : 1;
    }

    getAdvSingleOpacity(item) {
        if (this.isAdvEntryOpacityCollapsed(item)) {
            return 0;
        }
        return this.isBuoyMode() ? (this.isBuoySingleItem(item) ? 1 : this.advGroupFadeProgress) : 1;
    }

    renderAdvItemContent(item, parent = null) {
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            Column.create();
            Column.justifyContent(FlexAlign.Center);
            Column.alignItems(HorizontalAlign.Center);
        }, Column);
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            If.create();
            if (item.icon) {
                this.ifElseBranchUpdateFunction(0, () => {
                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                        If.create();
                        if (item.icon instanceof ToolBarV2SymbolGlyph) {
                            this.ifElseBranchUpdateFunction(0, () => {
                                this.observeComponentCreation2((elmtId, isInitialRender) => {
                                    SymbolGlyph.create();
                                    SymbolGlyph.fontSize(IMAGE_SIZE);
                                    SymbolGlyph.symbolEffect(new SymbolEffect(), false);
                                    SymbolGlyph.attributeModifier.bind(this)(
                                        item.isActivated() ? item.icon.activated ?? item.icon.normal :
                                            item.icon.normal);
                                    SymbolGlyph.fontColor([this.getEffectiveItemIconColor(item)]);
                                    SymbolGlyph.margin({
                                        bottom: (item.content && item.isShowText !== false) ?
                                            LengthMetrics.vp(ICON_TEXT_MARGIN) :
                                            LengthMetrics.vp(0)
                                    });
                                }, SymbolGlyph);
                            });
                        } else if (Util.isSymbolResource(item.icon.src)) {
                            this.ifElseBranchUpdateFunction(1, () => {
                                this.observeComponentCreation2((elmtId, isInitialRender) => {
                                    SymbolGlyph.create(item.icon.src);
                                    SymbolGlyph.fontSize(IMAGE_SIZE);
                                    SymbolGlyph.fontColor([this.getEffectiveItemIconColor(item)]);
                                    SymbolGlyph.margin({
                                        bottom: (item.content && item.isShowText !== false) ?
                                            LengthMetrics.vp(ICON_TEXT_MARGIN) :
                                            LengthMetrics.vp(0)
                                    });
                                }, SymbolGlyph);
                            });
                        } else {
                            this.ifElseBranchUpdateFunction(2, () => {
                                this.observeComponentCreation2((elmtId, isInitialRender) => {
                                    Image.create(item.icon.src);
                                    Image.width(IMAGE_SIZE);
                                    Image.height(IMAGE_SIZE);
                                    Image.fillColor(this.getEffectiveItemIconColor(item));
                                    Image.objectFit(ImageFit.Contain);
                                    Image.draggable(false);
                                    Image.margin({
                                        bottom: (item.content && item.isShowText !== false) ?
                                            LengthMetrics.vp(ICON_TEXT_MARGIN) :
                                            LengthMetrics.vp(0)
                                    });
                                }, Image);
                            });
                        }
                    }, If);
                    If.pop();
                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                        If.create();
                        if (item.content && item.isShowText !== false) {
                            this.ifElseBranchUpdateFunction(0, () => {
                                this.observeComponentCreation2((elmtId, isInitialRender) => {
                                    Text.create(item.content.text);
                                    Text.fontColor(this.getEffectiveItemTextColor(item));
                                    Text.fontSize(this.getEffectiveItemFontSize());
                                    Text.fontWeight(FontWeight.Regular);
                                    Text.maxLines(1);
                                    Text.textOverflow({ overflow: TextOverflow.Ellipsis });
                                    Text.textAlign(TextAlign.Center);
                                }, Text);
                                Text.pop();
                            });
                        } else {
                            this.ifElseBranchUpdateFunction(1, () => {
                            });
                        }
                    }, If);
                    If.pop();
                });
            } else if (item.content) {
                this.ifElseBranchUpdateFunction(1, () => {
                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                        Text.create(item.content.text);
                        Text.fontColor(this.getEffectiveItemTextColor(item));
                        Text.fontSize(this.getEffectiveItemFontSize());
                        Text.fontWeight(FontWeight.Regular);
                        Text.maxLines(1);
                        Text.textOverflow({ overflow: TextOverflow.Ellipsis });
                        Text.textAlign(TextAlign.Center);
                    }, Text);
                    Text.pop();
                });
            } else {
                this.ifElseBranchUpdateFunction(2, () => {
                });
            }
        }, If);
        If.pop();
        Column.pop();
    }

    renderAdvItem(item, group, parent = null) {
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            If.create();
            if (this.setItemContentBuilder(item) && this.itemContentBuilder) {
                this.ifElseBranchUpdateFunction(0, () => {
                    if (!If.canRetake(item.id)) {
                        this.observeComponentCreation2((elmtId, isInitialRender) => {
                            Stack.create();
                            Stack.width(this.getEffectiveItemWidth(item).value);
                            Stack.height(this.getEffectiveItemHeight(item).value);
                            Stack.borderRadius(this.getEffectiveItemBorderRadius(true));
                            Stack.backgroundColor(this.getEffectiveItemDisplayBg(item));
                            Stack.onHover((isHover) => {
                                if (this.isBuoyMode() && isHover) {
                                    return;
                                }
                                this.setItemHovered(item, isHover);
                            });
                            Stack.onClick(() => {
                                if (this.isBuoyRepresentativeItem(item)) {
                                    this.bridge?.onBuoyTap?.();
                                    return;
                                }
                                if (this.getEffectiveItemState(item) === ToolBarV2ItemState.DISABLE) {
                                    return;
                                }
                                this.advClickEventAction(item);
                            });
                            Stack.accessibilityGroup(true);
                            Stack.accessibilityText(this.getAdvAccessibilityText(item));
                            Stack.accessibilityDescription(this.getAdvAccessibilityDescription(item));
                            Stack.accessibilityLevel(this.getAdvAccessibilityLevel(item));
                            Stack.enabled(!this.isAdvItemCollapsed(item) &&
                                (this.isBuoyMode() || this.getEffectiveItemState(item) !== ToolBarV2ItemState.DISABLE));
                            Stack.hitTestBehavior(
                                this.isAdvItemCollapsed(item) ? HitTestMode.None : HitTestMode.Default);
                            Stack.opacity(this.getAdvItemOpacity(item));
                            Stack.scale(this.getAdvItemScale(item));
                            Stack.margin(this.getAdvChildSpaceMargin(item, group));
                            Stack.id(item.id);
                        }, Stack);
                        this.itemContentBuilder.bind(this)();
                        Stack.pop();
                    }
                });
            } else {
                this.ifElseBranchUpdateFunction(1, () => {
                    if (!If.canRetake(item.id)) {
                        this.observeComponentCreation2((elmtId, isInitialRender) => {
                            Button.createWithChild({ type: ButtonType.Normal, stateEffect: false });
                            Button.width(this.getEffectiveItemWidth(item).value);
                            Button.height(this.getEffectiveItemHeight(item).value);
                            Button.hoverEffect(HoverEffect.None);
                            Button.borderRadius(this.getEffectiveItemBorderRadius(false, item));
                            Button.backgroundColor(this.getEffectiveItemDisplayBg(item));
                            Button.onHover((isHover) => {
                                if (this.isBuoyMode() && isHover) {
                                    return;
                                }
                                this.setItemHovered(item, isHover);
                            });
                            ViewStackProcessor.visualState('pressed');
                            Button.backgroundColor(this.getEffectiveItemPressedBg(item));
                            ViewStackProcessor.visualState();
                            Button.onClick(() => {
                                if (this.isBuoyRepresentativeItem(item)) {
                                    this.bridge?.onBuoyTap?.();
                                    return;
                                }
                                if (this.getEffectiveItemState(item) === ToolBarV2ItemState.DISABLE) {
                                    return;
                                }
                                this.advClickEventAction(item);
                            });
                            Button.accessibilityGroup(true);
                            Button.accessibilityText(this.getAdvAccessibilityText(item));
                            Button.accessibilityDescription(this.getAdvAccessibilityDescription(item));
                            Button.accessibilityLevel(this.getAdvAccessibilityLevel(item));
                            Button.enabled(!this.isAdvItemCollapsed(item) &&
                                (this.isBuoyMode() || this.getEffectiveItemState(item) !== ToolBarV2ItemState.DISABLE));
                            Button.hitTestBehavior(
                                this.isAdvItemCollapsed(item) ? HitTestMode.None : HitTestMode.Default);
                            Button.opacity(this.getAdvItemOpacity(item));
                            Button.scale(this.getAdvItemScale(item));
                            Button.padding(0);
                            Button.margin(this.getAdvChildSpaceMargin(item, group));
                            Button.id(item.id);
                        }, Button);
                        this.observeComponentCreation2((elmtId, isInitialRender) => {
                            Stack.create();
                            Stack.width(this.getEffectiveItemWidth(item).value);
                            Stack.height(this.getEffectiveItemHeight(item).value);
                            Stack.padding({
                                start: LengthMetrics.vp(ITEM_PADDING),
                                end: LengthMetrics.vp(ITEM_PADDING),
                            });
                            Stack.borderRadius(this.getEffectiveItemBorderRadius(true, item));
                            Stack.backgroundColor(this.getEffectiveItemInnerDisplayBg(item));
                        }, Stack);
                        this.renderAdvItemContent.bind(this)(item);
                        Stack.pop();
                        Button.pop();
                    }
                });
            }
        }, If);
        If.pop();
    }

    getAdvEntryWidthHeight(entry, isW) {
        if (this.isBuoyMode()) {
            return this.getBuoySizeVp();
        }
        if (this.isVertical() === isW) {
            return this.toLengthString(this.getEffectiveCrossAxisLength());
        } else {
            return this.getAdvAreaResizeEntryMainLength(entry) ?? 'auto';
        }
    }

    renderAdvItemGroup(group, parent = null) {
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            DynamicLayout.create(this.isVertical() ?
                new ColumnLayoutAlgorithm({
                    justifyContent: this.isBuoyGroup(group) ? FlexAlign.Center : FlexAlign.Start,
                    alignItems: HorizontalAlign.Center
                }) :
                new RowLayoutAlgorithm({
                    justifyContent: this.isBuoyGroup(group) ? FlexAlign.Center : FlexAlign.Start,
                    alignItems: VerticalAlign.Center
                }));
            DynamicLayout.id(`adv_group_bg`);
            DynamicLayout.width(this.getAdvEntryWidthHeight(group, true));
            DynamicLayout.height(this.getAdvEntryWidthHeight(group, false));
            DynamicLayout.backgroundColor(this.getEffectiveGroupBg(group));
            DynamicLayout.backgroundBlurStyle(this.getEffectiveBackgroundBlurStyle());
            DynamicLayout.borderRadius(
                this.isBuoyMode() ? this.getBuoySizeVp() / 2 : this.getEffectiveGroupBorderRadius(group));
            DynamicLayout.borderWidth(this.getAdvAreaResizeEntryBorderWidth(group));
            DynamicLayout.borderColor(this.getEffectiveGroupBorderColor(group));
            DynamicLayout.systemMaterial(this.resolveGroupMaterial());
            DynamicLayout.padding(this.isBuoyMode() ? 0 : this.getAdvAreaResizeEntryPadding(group));
            DynamicLayout.margin(this.getAdvEntryMargin(group));
            DynamicLayout.opacity(this.getAdvGroupOpacity(group));
            DynamicLayout.hitTestBehavior(
                this.isAdvEntryCollapsed(group) || (this.isBuoyMode() && !this.isBuoyGroup(group)) ? HitTestMode.None :
                    HitTestMode.Default);
            DynamicLayout.enabled(!this.isAdvEntryCollapsed(group) && !(this.isBuoyMode() && !this.isBuoyGroup(group)));
            DynamicLayout.visibility(
                this.isBuoyMode() && !this.isBuoyGroup(group) && this.advGroupFadeProgress <= 0.01 ? Visibility.Hidden :
                    Visibility.Visible);
            DynamicLayout.zIndex(this.isBuoyGroup(group) ? 2 : 0);
            DynamicLayout.clip(true);
            DynamicLayout.offset({
                x: this.isVertical() ? 0 : this.getBuoyEntryOffset(group, group.placement),
                y: this.isVertical() ? this.getBuoyEntryOffset(group, group.placement) : 0
            });
            DynamicLayout.scale({
                x: this.isAdvEntryCollapsed(group) ? 0 :
                    (this.isBuoyGroup(group) && this.bridge?.buoyDragging === true ?
                        ToolBarBuoyUtils.getBuoyDragScale(this.getBuoySizeVp()) : this.getMainAnimScaleX()),
                y: this.isAdvEntryCollapsed(group) ? 0 :
                    (this.isBuoyGroup(group) && this.bridge?.buoyDragging === true ?
                        ToolBarBuoyUtils.getBuoyDragScale(this.getBuoySizeVp()) : this.getMainAnimScaleY())
            });
            DynamicLayout.onTouch((event) => {
                if (event.type === TouchType.Down) {
                    this.buoyContext.updateOnTouchEntry(group);
                }
            });
        }, DynamicLayout);
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            DynamicLayout.create(this.isVertical() ?
                new ColumnLayoutAlgorithm({
                    alignItems: HorizontalAlign.Center
                }) :
                new RowLayoutAlgorithm({
                    alignItems: VerticalAlign.Center
                }));
            DynamicLayout.id(`adv_group_content`);
            DynamicLayout.offset({
                x: this.isVertical() ? 0 : this.getBuoyGroupContentOffset(group),
                y: this.isVertical() ? this.getBuoyGroupContentOffset(group) : 0
            });
            DynamicLayout.width(this.getAdvEntryWidthHeight(group, true));
            DynamicLayout.height(this.getAdvEntryWidthHeight(group, false));
        }, DynamicLayout);
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            ForEach.create();
            const forEachItemGenFunction = (_item, index) => {
                const item = _item;
                this.observeComponentCreation2((elmtId, isInitialRender) => {
                    If.create();
                    if (this.shouldMountAdvItem(item)) {
                        this.ifElseBranchUpdateFunction(0, () => {
                            this.observeComponentCreation2((elmtId, isInitialRender) => {
                                If.create();
                                if (this.isAdvOverflowTriggerActive(item)) {
                                    this.ifElseBranchUpdateFunction(0, () => {
                                        this.renderOverflowButtonItem.bind(this)(item, group);
                                    });
                                } else {
                                    this.ifElseBranchUpdateFunction(1, () => {
                                        this.renderAdvItem.bind(this)(item, group);
                                    });
                                }
                            }, If);
                            If.pop();
                            this.observeComponentCreation2((elmtId, isInitialRender) => {
                                If.create();
                                if (this.shouldRenderAdvSeparator(group, index)) {
                                    this.ifElseBranchUpdateFunction(0, () => {
                                        this.observeComponentCreation2((elmtId, isInitialRender) => {
                                            Divider.create();
                                            Divider.width(this.isVertical() ? GROUP_DIVIDER_LENGTH : undefined);
                                            Divider.height(this.isVertical() ? undefined : GROUP_DIVIDER_LENGTH);
                                            Divider.vertical(!this.isVertical());
                                            Divider.color({
                                                'id': 125831013,
                                                'type': 10001,
                                                params: ['sys.color.comp_divider'],
                                                'bundleName': '__harDefaultBundleName__',
                                                'moduleName': '__harDefaultModuleName__'
                                            });
                                            Divider.margin(this.getAdvGroupSeparatorMargin(group, index));
                                            Divider.transition(advItemTransition());
                                        }, Divider);
                                    });
                                } else {
                                    this.ifElseBranchUpdateFunction(1, () => {
                                    });
                                }
                            }, If);
                            If.pop();
                        });
                    } else {
                        this.ifElseBranchUpdateFunction(1, () => {
                        });
                    }
                }, If);
                If.pop();
            };
            this.forEachUpdateFunction(elmtId, group.items, forEachItemGenFunction,
                (item, index) => this.getGroupItemKey(item, index), true, true);
        }, ForEach);
        ForEach.pop();
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            If.create();
            if (this.isBuoyGroup(group) && this.buoyContext.hasCustomBuoyContent()) {
                this.ifElseBranchUpdateFunction(0, () => {
                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                        Stack.create();
                        Stack.width(this.getBuoySizeVp());
                        Stack.height(this.getBuoySizeVp());
                    }, Stack);
                    this.buoyIconContent.bind(this)();
                    Stack.pop();
                });
            } else {
                this.ifElseBranchUpdateFunction(1, () => {
                });
            }
        }, If);
        If.pop();
        DynamicLayout.pop();
        DynamicLayout.pop();
    }

    renderAdvSingleItem(item, parent = null) {
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            DynamicLayout.create(this.isVertical() ?
                new ColumnLayoutAlgorithm({ alignItems: HorizontalAlign.Center }) :
                new RowLayoutAlgorithm({ alignItems: VerticalAlign.Center }));
            DynamicLayout.id(`adv_single`);
            DynamicLayout.width(this.getAdvEntryWidthHeight(item, true));
            DynamicLayout.height(this.getAdvEntryWidthHeight(item, false));
            DynamicLayout.backgroundColor(this.getDefaultItemBg());
            DynamicLayout.backgroundBlurStyle(this.getEffectiveBackgroundBlurStyle());
            DynamicLayout.borderRadius(this.isBuoyMode() ? this.getBuoySizeVp() / 2 : this.getEffectiveBorderRadius());
            DynamicLayout.borderWidth(this.getAdvAreaResizeEntryBorderWidth(item));
            DynamicLayout.borderColor(this.getEffectiveBorderColor());
            DynamicLayout.systemMaterial(this.resolveItemMaterial());
            DynamicLayout.padding(this.isBuoyMode() ? 0 : this.getAdvAreaResizeEntryPadding(item));
            DynamicLayout.margin(this.getAdvEntryMargin(item));
            DynamicLayout.opacity(this.getAdvSingleOpacity(item));
            DynamicLayout.hitTestBehavior(
                this.isAdvEntryCollapsed(item) || (this.isBuoyMode() && !this.isBuoySingleItem(item)) ?
                    HitTestMode.None :
                    HitTestMode.Default);
            DynamicLayout.enabled(
                !this.isAdvEntryCollapsed(item) && !(this.isBuoyMode() && !this.isBuoySingleItem(item)));
            DynamicLayout.visibility(
                this.isBuoyMode() && !this.isBuoySingleItem(item) && this.advGroupFadeProgress <= 0.01 ?
                    Visibility.Hidden : Visibility.Visible);
            DynamicLayout.zIndex(this.isBuoySingleItem(item) ? 2 : 0);
            DynamicLayout.clip(true);
            DynamicLayout.offset({
                x: this.isVertical() ? 0 : this.getBuoyEntryOffset(item, item.placement),
                y: this.isVertical() ? this.getBuoyEntryOffset(item, item.placement) : 0
            });
            DynamicLayout.scale({
                x: this.isAdvEntryCollapsed(item) ? 0 :
                    (this.isBuoySingleItem(item) && this.bridge?.buoyDragging === true ?
                        ToolBarBuoyUtils.getBuoyDragScale(this.getBuoySizeVp()) : this.getMainAnimScaleX()),
                y: this.isAdvEntryCollapsed(item) ? 0 :
                    (this.isBuoySingleItem(item) && this.bridge?.buoyDragging === true ?
                        ToolBarBuoyUtils.getBuoyDragScale(this.getBuoySizeVp()) : this.getMainAnimScaleY())
            });
            DynamicLayout.onTouch((event) => {
                if (event.type === TouchType.Down && !this.isBuoyMode()) {
                    this.buoyContext.updateOnTouchEntry(item);
                }
            });
        }, DynamicLayout);
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            DynamicLayout.create(this.isVertical() ?
                new ColumnLayoutAlgorithm({ alignItems: HorizontalAlign.Center }) :
                new RowLayoutAlgorithm({ alignItems: VerticalAlign.Center }));
            DynamicLayout.offset({
                x: this.isVertical() ? 0 : this.getBuoySingleItemContentOffset(item),
                y: this.isVertical() ? this.getBuoySingleItemContentOffset(item) : 0
            });
            DynamicLayout.width(this.getAdvEntryWidthHeight(item, true));
            DynamicLayout.height(this.getAdvEntryWidthHeight(item, false));
        }, DynamicLayout);
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            If.create();
            if (this.isAdvOverflowTriggerActive(item)) {
                this.ifElseBranchUpdateFunction(0, () => {
                    this.renderOverflowButtonItem.bind(this)(item);
                });
            } else if (this.shouldRenderAdvItem(item) || this.advExitingEntries.has(item)) {
                this.ifElseBranchUpdateFunction(1, () => {
                    this.renderAdvItem.bind(this)(item);
                });
            } else {
                this.ifElseBranchUpdateFunction(2, () => {
                });
            }
        }, If);
        If.pop();
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            If.create();
            if (this.isBuoySingleItem(item) && this.buoyContext.hasCustomBuoyContent()) {
                this.ifElseBranchUpdateFunction(0, () => {
                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                        Stack.create();
                        Stack.width(this.getBuoySizeVp());
                        Stack.height(this.getBuoySizeVp());
                    }, Stack);
                    this.buoyIconContent.bind(this)();
                    Stack.pop();
                });
            } else {
                this.ifElseBranchUpdateFunction(1, () => {
                });
            }
        }, If);
        If.pop();
        DynamicLayout.pop();
        DynamicLayout.pop();
    }

    renderOverflowButtonItem(item, group, parent = null) {
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            Button.createWithChild({ type: ButtonType.Normal, stateEffect: false });
            Button.width(this.getEffectiveItemWidth(item).value);
            Button.height(this.getEffectiveItemHeight(item).value);
            Button.hoverEffect(HoverEffect.None);
            Button.borderRadius(this.getEffectiveItemBorderRadius(false, item));
            Button.backgroundColor(this.getEffectiveItemDisplayBg(item));
            Button.onHover((isHover) => {
                if (this.isBuoyMode() && isHover) {
                    return;
                }
                this.setItemHovered(item, isHover);
            });
            ViewStackProcessor.visualState('pressed');
            Button.backgroundColor(this.getEffectiveItemPressedBg(item));
            ViewStackProcessor.visualState();
            Button.bindMenu(this.advOverflowMenuShowItem === item, { builder: this.overflowMenuBuilder.bind(this) }, {
                placement: this.isVertical() ? Placement.Right : Placement.Bottom,
                scrollBar: BarState.Off,
                onWillDisappear: () => {
                    this.closeAdvOverflowMenu();
                }
            });
            Button.onClick(() => {
                if (this.isBuoyRepresentativeItem(item)) {
                    this.bridge?.onBuoyTap?.();
                    return;
                }
                this.advOverflowMenuOpen = true;
                this.advOverflowMenuShowItem = item;
            });
            Button.accessibilityGroup(true);
            Button.accessibilityText(this.getAdvAccessibilityText(item));
            Button.accessibilityDescription(this.getAdvAccessibilityDescription(item));
            Button.accessibilityLevel(this.getAdvAccessibilityLevel(item));
            Button.enabled(!this.isAdvItemCollapsed(item) &&
                (this.isBuoyMode() || this.getEffectiveItemState(item) !== ToolBarV2ItemState.DISABLE));
            Button.hitTestBehavior(this.isAdvItemCollapsed(item) ? HitTestMode.None : HitTestMode.Default);
            Button.opacity(this.getAdvItemOpacity(item));
            Button.scale(this.getAdvItemScale(item));
            Button.padding(0);
            Button.margin(this.getAdvChildSpaceMargin(item, group));
            Button.onDisAppear(() => {
                if (this.advOverflowMenuShowItem === undefined) {
                    this.advOverflowMenuOpen = false;
                }
            });
            Button.id(item.id);
        }, Button);
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            Column.create();
            Column.justifyContent(FlexAlign.Center);
            Column.alignItems(HorizontalAlign.Center);
            Column.width(this.getEffectiveItemWidth(item).value);
            Column.height(this.getEffectiveItemHeight(item).value);
            Column.padding({
                start: LengthMetrics.vp(ITEM_PADDING),
                end: LengthMetrics.vp(ITEM_PADDING),
            });
            Column.borderRadius(this.getEffectiveItemBorderRadius(true, item));
            Column.backgroundColor(this.getEffectiveItemInnerDisplayBg(item));
        }, Column);
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            If.create();
            if (item.icon instanceof ToolBarV2SymbolGlyph) {
                this.ifElseBranchUpdateFunction(0, () => {
                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                        SymbolGlyph.create();
                        SymbolGlyph.fontSize(IMAGE_SIZE);
                        SymbolGlyph.symbolEffect(new SymbolEffect(), false);
                        SymbolGlyph.attributeModifier.bind(this)(
                            item.isActivated() ? item.icon.activated ?? item.icon.normal : item.icon.normal);
                        SymbolGlyph.fontColor([this.getEffectiveItemIconColor(item)]);
                    }, SymbolGlyph);
                });
            } else if (item.icon !== undefined && Util.isSymbolResource(item.icon.src)) {
                this.ifElseBranchUpdateFunction(1, () => {
                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                        SymbolGlyph.create(item.icon.src);
                        SymbolGlyph.fontSize(IMAGE_SIZE);
                        SymbolGlyph.fontColor([this.getEffectiveItemIconColor(item)]);
                    }, SymbolGlyph);
                });
            } else if (item.icon !== undefined) {
                this.ifElseBranchUpdateFunction(2, () => {
                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                        Image.create(item.icon.src);
                        Image.width(IMAGE_SIZE);
                        Image.height(IMAGE_SIZE);
                        Image.fillColor(this.getEffectiveItemIconColor(item));
                        Image.objectFit(ImageFit.Contain);
                        Image.draggable(false);
                    }, Image);
                });
            } else {
                this.ifElseBranchUpdateFunction(3, () => {
                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                        SymbolGlyph.create({
                            'id': 125831714,
                            'type': 40000,
                            params: ['sys.symbol.dot_grid_2x2'],
                            'bundleName': '__harDefaultBundleName__',
                            'moduleName': '__harDefaultModuleName__'
                        });
                        SymbolGlyph.fontSize(IMAGE_SIZE);
                        SymbolGlyph.fontColor([this.getEffectiveItemIconColor(item)]);
                    }, SymbolGlyph);
                });
            }
        }, If);
        If.pop();
        Column.pop();
        Button.pop();
    }

    renderAdvEntry(item, parent = null) {
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            If.create();
            if (this.isToolBarItemGroup(item)) {
                this.ifElseBranchUpdateFunction(0, () => {
                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                        If.create();
                        if (this.isBuoyGroup(item) ||
                            this.hasVisibleGroupChild(item) ||
                            this.hasExitingGroupChild(item) ||
                            this.advExitingEntries.has(item) ||
                            this.shouldRenderAdvAreaResizeEntry(item)) {
                            this.ifElseBranchUpdateFunction(0, () => {
                                this.renderAdvItemGroup.bind(this)(item);
                            });
                        } else {
                            this.ifElseBranchUpdateFunction(1, () => {
                            });
                        }
                    }, If);
                    If.pop();
                });
            } else if (this.isAdvOverflowTriggerActive(item)) {
                this.ifElseBranchUpdateFunction(1, () => {
                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                        If.create();
                        if (this.shouldRenderAdvItem(item) || this.advExitingEntries.has(item)) {
                            this.ifElseBranchUpdateFunction(0, () => {
                                this.renderAdvSingleItem.bind(this)(item);
                            });
                        } else {
                            this.ifElseBranchUpdateFunction(1, () => {
                            });
                        }
                    }, If);
                    If.pop();
                });
            } else if (this.shouldRenderAdvItem(item) ||
                this.advExitingEntries.has(item) ||
                this.shouldRenderAdvAreaResizeEntry(item)) {
                this.ifElseBranchUpdateFunction(2, () => {
                    this.renderAdvSingleItem.bind(this)(item);
                });
            } else {
                this.ifElseBranchUpdateFunction(3, () => {
                });
            }
        }, If);
        If.pop();
    }

    overflowMenuBuilder(parent = null) {
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            Menu.create();
            Menu.font(this.getOverflowMenuFont());
            Menu.fontColor(this.getOverflowMenuFontColor());
            Menu.radius(this.getOverflowMenuRadius());
            Menu.padding({
                start: LengthMetrics.vp(OVERFLOW_MENU_PADDING_HORIZONTAL),
                end: LengthMetrics.vp(OVERFLOW_MENU_PADDING_HORIZONTAL),
                top: LengthMetrics.vp(OVERFLOW_MENU_PADDING_VERTICAL),
                bottom: LengthMetrics.vp(OVERFLOW_MENU_PADDING_VERTICAL),
            });
            Menu.menuItemDivider(this.getOverflowMenuItemDivider());
            Menu.menuItemGroupDivider(this.getOverflowMenuGroupDivider());
        }, Menu);
        this.renderAdvOverflowMenuItems.bind(this)();
        Menu.pop();
    }

    renderAdvOverflowMenuItem(item, parent = null) {
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            MenuItem.create({
                content: this.getOverflowMenuItemLabel(item),
                startIcon: this.getOverflowMenuItemIcon(item)
            });
            MenuItem.height(OVERFLOW_MENU_ITEM_HEIGHT);
            MenuItem.enabled(this.isBuoyMode() || this.getEffectiveItemState(item) !== ToolBarV2ItemState.DISABLE);
            MenuItem.onClick(() => {
                if (this.isBuoyRepresentativeItem(item)) {
                    this.bridge?.onBuoyTap?.();
                    return;
                }
                if (this.getEffectiveItemState(item) === ToolBarV2ItemState.DISABLE) {
                    return;
                }
                item.action && item.action(this.computeFlatIndex(item));
            });
        }, MenuItem);
        MenuItem.pop();
    }

    renderAdvOverflowMenuItems(parent = null) {
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            If.create();
            if (this.hasAdvOverflowGroups()) {
                this.ifElseBranchUpdateFunction(0, () => {
                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                        ForEach.create();
                        const forEachItemGenFunction = _item => {
                            const group = _item;
                            this.observeComponentCreation2((elmtId, isInitialRender) => {
                                MenuItemGroup.create();
                            }, MenuItemGroup);
                            this.observeComponentCreation2((elmtId, isInitialRender) => {
                                ForEach.create();
                                const forEachItemGenFunction = _item => {
                                    const item = _item;
                                    this.renderAdvOverflowMenuItem.bind(this)(item);
                                };
                                this.forEachUpdateFunction(elmtId, group.items, forEachItemGenFunction,
                                    (item) => this.getOverflowMenuItemKey(item), false, false);
                            }, ForEach);
                            ForEach.pop();
                            MenuItemGroup.pop();
                        };
                        this.forEachUpdateFunction(elmtId, this.getAdvOverflowMenuGroups(), forEachItemGenFunction,
                            (group) => `toolbar_menu_group_${group.key}_${this.advVisibilityRevision}`, false, false);
                    }, ForEach);
                    ForEach.pop();
                });
            } else {
                this.ifElseBranchUpdateFunction(1, () => {
                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                        ForEach.create();
                        const forEachItemGenFunction = _item => {
                            const item = _item;
                            this.renderAdvOverflowMenuItem.bind(this)(item);
                        };
                        this.forEachUpdateFunction(elmtId, this.getAdvOverflowMenuFlatItems(), forEachItemGenFunction,
                            (item) => this.getOverflowMenuItemKey(item), false, false);
                    }, ForEach);
                    ForEach.pop();
                });
            }
        }, If);
        If.pop();
    }

    renderAdvTitle(parent = null) {
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            If.create();
            if (this.hasAdvTitle()) {
                this.ifElseBranchUpdateFunction(0, () => {
                    if (!If.canRetake(`adv_title`)) {
                        this.observeComponentCreation2((elmtId, isInitialRender) => {
                            Column.create();
                            Column.id(`adv_title`);
                            Column.justifyContent(FlexAlign.Center);
                            Column.alignItems(HorizontalAlign.Center);
                            Column.width(this.isBuoyMode() ? 0 : undefined);
                            Column.height(this.isBuoyMode() ? 0 : undefined);
                            Column.blur(this.advTitleBlur);
                            Column.opacity(this.isBuoyMode() ? 0 : this.advTitleOpacity);
                            Column.padding({
                                start: LengthMetrics.vp(ITEM_PADDING),
                                end: LengthMetrics.vp(ITEM_PADDING),
                                top: LengthMetrics.vp(ITEM_PADDING),
                                bottom: LengthMetrics.vp(ITEM_PADDING),
                            });
                            Column.flexShrink(0);
                            Column.margin(this.getAdvTitleSpaceMargin());
                            Column.scale({ x: this.getMainAnimScaleX(), y: this.getMainAnimScaleY() });
                        }, Column);
                        this.observeComponentCreation2((elmtId, isInitialRender) => {
                            If.create();
                            if (this.hasAdvSubtitle()) {
                                this.ifElseBranchUpdateFunction(0, () => {
                                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                                        Column.create();
                                        Column.alignItems(HorizontalAlign.Start);
                                    }, Column);
                                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                                        Text.create(this.advTitleConfigs?.content);
                                        Text.fontSize(this.getEffectiveTitleFontSize());
                                        Text.fontColor(this.getAdvTitleFontColor());
                                        Text.fontWeight(this.getEffectiveTitleFontWeight());
                                        Text.maxLines(1);
                                        Text.textOverflow({ overflow: TextOverflow.Ellipsis });
                                        Text.wordBreak(WordBreak.BREAK_ALL);
                                        Text.constraintSize(this.getAdvTitleConstraintSize());
                                    }, Text);
                                    Text.pop();
                                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                                        Text.create(this.advTitleConfigs?.subTitleContent);
                                        Text.fontSize(this.getEffectiveSubtitleFontSize());
                                        Text.fontColor(this.getAdvSubtitleFontColor());
                                        Text.fontWeight(this.getEffectiveSubtitleFontWeight());
                                        Text.maxLines(1);
                                        Text.textOverflow({ overflow: TextOverflow.Ellipsis });
                                        Text.wordBreak(WordBreak.BREAK_ALL);
                                        Text.constraintSize(this.getAdvSubtitleConstraintSize());
                                        Text.margin({
                                            top: {
                                                'id': 125830920,
                                                'type': 10002,
                                                params: ['sys.float.padding_level1'],
                                                'bundleName': '__harDefaultBundleName__',
                                                'moduleName': '__harDefaultModuleName__'
                                            }
                                        });
                                    }, Text);
                                    Text.pop();
                                    Column.pop();
                                });
                            } else {
                                this.ifElseBranchUpdateFunction(1, () => {
                                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                                        Text.create(this.advTitleConfigs?.content);
                                        Text.fontSize(this.getEffectiveTitleFontSize());
                                        Text.fontColor(this.getAdvTitleFontColor());
                                        Text.fontWeight(this.getEffectiveTitleFontWeight());
                                        Text.maxLines(1);
                                        Text.textOverflow({ overflow: TextOverflow.Ellipsis });
                                        Text.wordBreak(WordBreak.BREAK_ALL);
                                        Text.constraintSize(this.getAdvTitleConstraintSize());
                                    }, Text);
                                    Text.pop();
                                });
                            }
                        }, If);
                        If.pop();
                        Column.pop();
                    }
                });
            } else {
                this.ifElseBranchUpdateFunction(1, () => {
                });
            }
        }, If);
        If.pop();
    }

    getAdvAreaWidthHeight(placement, isW) {
        if (this.isBuoyMode()) {
            return this.getBuoySizeVp();
        }
        if (this.isVertical() === isW) {
            return this.toLengthString(this.getEffectiveCrossAxisLength());
        } else {
            return this.getAdvAreaContentLength(placement);
        }
    }

    renderAdvAreaContent(placement, parent = null) {
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            DynamicLayout.create(this.isVertical() ?
                new ColumnLayoutAlgorithm({
                    justifyContent: this.isBuoyMode() ? FlexAlign.Center :
                        this.getAdvAreaInnerJustifyContent(placement),
                    alignItems: HorizontalAlign.Center
                }) :
                new RowLayoutAlgorithm({
                    justifyContent: this.isBuoyMode() ? FlexAlign.Center :
                        this.getAdvAreaInnerJustifyContent(placement),
                    alignItems: VerticalAlign.Center
                }));
            DynamicLayout.width(this.getAdvAreaWidthHeight(placement, true));
            DynamicLayout.height(this.getAdvAreaWidthHeight(placement, false));
        }, DynamicLayout);
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            If.create();
            if (this.getAdvTitleInsertIndex(placement) === 0) {
                this.ifElseBranchUpdateFunction(0, () => {
                    this.renderAdvTitle.bind(this)();
                });
            } else {
                this.ifElseBranchUpdateFunction(1, () => {
                });
            }
        }, If);
        If.pop();
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            ForEach.create();
            const forEachItemGenFunction = (_item, index) => {
                const entry = _item;
                this.observeComponentCreation2((elmtId, isInitialRender) => {
                    If.create();
                    if (this.getAdvTitleInsertIndex(placement) > 0 &&
                        this.getAdvTitleInsertIndex(placement) === index) {
                        this.ifElseBranchUpdateFunction(0, () => {
                            this.renderAdvTitle.bind(this)();
                        });
                    } else {
                        this.ifElseBranchUpdateFunction(1, () => {
                        });
                    }
                }, If);
                If.pop();
                this.renderAdvEntry.bind(this)(entry);
            };
            this.forEachUpdateFunction(elmtId, this.getItemsByPlacement(placement), forEachItemGenFunction,
                (entry, index) => `toolbar_${placement}_${this.getEntryKey(entry, index)}_` +
                    `${this.getAdvItemVisibleKey(entry)}_${this.getAdvTitleInsertIndex(placement)}_` +
                    `${this.advEntriesRevision}`, true, true);
        }, ForEach);
        ForEach.pop();
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            If.create();
            if (this.getItemsByPlacement(placement).length > 0 &&
                this.getAdvTitleInsertIndex(placement) >= this.getItemsByPlacement(placement).length) {
                this.ifElseBranchUpdateFunction(0, () => {
                    this.renderAdvTitle.bind(this)();
                });
            } else {
                this.ifElseBranchUpdateFunction(1, () => {
                });
            }
        }, If);
        If.pop();
        DynamicLayout.pop();
    }

    renderAdvArea(placement, parent = null) {
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            DynamicLayout.create(this.isVertical() ?
                new ColumnLayoutAlgorithm({
                    justifyContent: this.isBuoyMode() ? FlexAlign.Center : this.getAdvZoneJustifyContent(placement),
                    alignItems: HorizontalAlign.Center
                }) :
                new RowLayoutAlgorithm({
                    justifyContent: this.isBuoyMode() ? FlexAlign.Center : this.getAdvZoneJustifyContent(placement),
                    alignItems: VerticalAlign.Center
                }));
            DynamicLayout.width('100%');
            DynamicLayout.height('100%');
            DynamicLayout.hitTestBehavior(HitTestMode.Transparent);
            DynamicLayout.zIndex(this.isBuoyZone(placement) ? 2 : 0);
        }, DynamicLayout);
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            Stack.create();
            Stack.id(`adv_area_${placement}`);
            Stack.width(this.getAdvAreaWidthHeight(placement, true));
            Stack.height(this.getAdvAreaWidthHeight(placement, false));
            Stack.margin(this.isBuoyMode() ? 0 : this.getAdvZoneMargin(placement));
            Stack.hitTestBehavior(HitTestMode.Default);
            Stack.onAreaChange((_oldValue, newValue) => {
                if (this.bridge) {
                    let rx = Number(newValue.position.x) || 0;
                    let ry = Number(newValue.position.y) || 0;
                    let rw = Number(newValue.width) || 0;
                    let rh = Number(newValue.height) || 0;
                    this.bridge.setAreaRect(placement, rx, ry, rw, rh);
                    this.syncResizeHandleRectsForAdvArea(placement, rx, ry, rw, rh);
                }
            });
            globalThis.Gesture.create(GesturePriority.Low);
            GestureGroup.create(GestureMode.Exclusive);
            PanGesture.create({ fingers: 1, distance: 5 });
            PanGesture.onActionStart(() => {
                this.bridge?.onDragStart?.();
            });
            PanGesture.onActionUpdate((event) => {
                this.bridge?.onDragUpdate?.(event.offsetX, event.offsetY);
            });
            PanGesture.onActionEnd((event) => {
                this.bridge?.onDragEnd?.(event.offsetX, event.offsetY);
            });
            PanGesture.onActionCancel(() => {
                this.bridge?.onDragCancel?.();
            });
            PanGesture.pop();
            GestureGroup.pop();
            globalThis.Gesture.pop();
        }, Stack);
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            If.create();
            if (this.shouldUseEffectComponent()) {
                this.ifElseBranchUpdateFunction(0, () => {
                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                        EffectComponent.create();
                        EffectComponent.systemMaterial(this.getECMaterial());
                    }, EffectComponent);
                    this.renderAdvAreaContent.bind(this)(placement);
                    EffectComponent.pop();
                });
            } else {
                this.ifElseBranchUpdateFunction(1, () => {
                    this.renderAdvAreaContent.bind(this)(placement);
                });
            }
        }, If);
        If.pop();
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            If.create();
            if (this.shouldRenderAdvAreaResizeHandle(placement)) {
                this.ifElseBranchUpdateFunction(0, () => {
                    this.renderAdvAreaResizeHandle.bind(this)(placement, true);
                });
            } else {
                this.ifElseBranchUpdateFunction(1, () => {
                });
            }
        }, If);
        If.pop();
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            If.create();
            if (this.shouldRenderAdvAreaResizeHandle(placement)) {
                this.ifElseBranchUpdateFunction(0, () => {
                    this.renderAdvAreaResizeHandle.bind(this)(placement, false);
                });
            } else {
                this.ifElseBranchUpdateFunction(1, () => {
                });
            }
        }, If);
        If.pop();
        Stack.pop();
        DynamicLayout.pop();
    }

    getAdvAreaResizeHandleOffset(placement, isStart) {
        const hidden = new Set(this.advHiddenItems);
        const areaWidth = this.isBuoyMode() ? this.getBuoySizeVp() :
            this.getAdvAreaEffectiveMainSize(placement, hidden, this.advTitleRenderWidth);
        const offset = isStart ? -areaWidth / 2 : areaWidth / 2;
        return {
            x: this.isVertical() ? 0 : offset,
            y: this.isVertical() ? offset : 0
        };
    }

    renderAdvAreaResizeHandle(placement, isStart, parent = null) {
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            Stack.create();
            Stack.id(`adv_resizeHandle_${placement}_${isStart ? 0 : 1}`);
            Stack.offset(this.getAdvAreaResizeHandleOffset(placement, isStart));
            Stack.width(this.isVertical() ? '100%' : GROUP_RESIZE_HANDLE_SIZE);
            Stack.height(this.isVertical() ? GROUP_RESIZE_HANDLE_SIZE : '100%');
            Stack.backgroundColor(Color.Transparent);
            Stack.opacity(this.isBuoyMode() ? this.advGroupFadeProgress :
                (this.isAdvAreaResizeHandleVisible(placement, isStart) ? 1 : 0));
            Stack.enabled(!this.isBuoyMode() && this.isAdvAreaResizeHandleVisible(placement, isStart));
            Stack.visibility(this.isBuoyMode() && this.advGroupFadeProgress <= 0.01 ||
                !this.isAdvAreaResizeHandleVisible(placement, isStart) ?
                Visibility.Hidden : Visibility.Visible);
            globalThis.Gesture.create(GesturePriority.Low);
            PanGesture.create({ fingers: 1, distance: 1 });
            PanGesture.onActionStart(() => {
                this.startAdvAreaResize(placement, isStart);
            });
            PanGesture.onActionUpdate((event) => {
                this.updateAdvAreaResize(placement, isStart, event.offsetX, event.offsetY);
            });
            PanGesture.onActionEnd(() => {
                this.endAdvAreaResize();
            });
            PanGesture.onActionCancel(() => {
                this.endAdvAreaResize();
            });
            PanGesture.pop();
            globalThis.Gesture.pop();
        }, Stack);
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            If.create();
            if (this.isBorderRadiusHalfCrossAxis(placement, isStart)) {
                this.ifElseBranchUpdateFunction(0, () => {
                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                        Path.create();
                        Path.width(this.isVertical() ? this.getEffectiveToolBarCross() : GROUP_RESIZE_HANDLE_SIZE);
                        Path.height(this.isVertical() ? GROUP_RESIZE_HANDLE_SIZE : this.getEffectiveToolBarCross());
                        Path.commands(this.getAdvAreaResizeHandleArcCommands(placement, isStart));
                        Path.stroke(this.getAdvAreaResizeHandleColor(placement, isStart));
                        Path.strokeWidth(ADV_AREA_RESIZE_HANDLE_STROKE);
                        Path.strokeLineCap(LineCapStyle.Round);
                        Path.fill(Color.Transparent);
                    }, Path);
                });
            } else {
                this.ifElseBranchUpdateFunction(1, () => {
                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                        Column.create();
                        Column.width(
                            this.isVertical() ? ADV_AREA_RESIZE_HANDLE_BAR_LENGTH : ADV_AREA_RESIZE_HANDLE_STROKE);
                        Column.height(
                            this.isVertical() ? ADV_AREA_RESIZE_HANDLE_STROKE : ADV_AREA_RESIZE_HANDLE_BAR_LENGTH);
                        Column.backgroundColor(this.getAdvAreaResizeHandleColor(placement, isStart));
                        Column.borderRadius(ADV_AREA_RESIZE_HANDLE_STROKE / 2);
                        Column.offset({
                            x: this.isVertical() ? 0 :
                                (isStart ? -1 : 1) * (ADV_AREA_RESIZE_HANDLE_GAP + ADV_AREA_RESIZE_HANDLE_STROKE / 2),
                            y: this.isVertical() ?
                                (isStart ? -1 : 1) * (ADV_AREA_RESIZE_HANDLE_GAP + ADV_AREA_RESIZE_HANDLE_STROKE / 2) :
                                0
                        });
                    }, Column);
                    Column.pop();
                });
            }
        }, If);
        If.pop();
        Stack.pop();
    }

    getAdvAreaResizeHandleColor(placement, isStart) {
        return this.advAreaResizePlacement === placement && this.advAreaResizeIsStart === isStart ? {
            'id': 125831020,
            'type': 10001,
            params: ['sys.color.interactive_pressed'],
            'bundleName': '__harDefaultBundleName__',
            'moduleName': '__harDefaultModuleName__'
        } : {
            'id': 125831007,
            'type': 10001,
            params: ['sys.color.comp_background_secondary'],
            'bundleName': '__harDefaultBundleName__',
            'moduleName': '__harDefaultModuleName__'
        };
    }

    getAdvGroupForItem(placement, item) {
        const entries = this.getItemsByPlacement(placement);
        for (let i = 0; i < entries.length; i++) {
            if (this.isToolBarItemGroup(entries[i])) {
                const group = entries[i];
                if (group.items.includes(item)) {
                    return group;
                }
            }
        }
        return undefined;
    }

    abortResizeSession() {
        this.endAdvAreaResize();
    }

    getAdvAreaResizeTargetEntry(placement) {
        if (this.advAreaResizePlacement !== placement || !this.hasAdvAreaResizeManualSize(placement)) {
            return undefined;
        }
        const hidden = new Set(this.advHiddenItems);
        const foldables = this.getAdvAreaFoldableEntries(placement);
        for (let i = foldables.length - 1; i >= 0; i--) {
            if (hidden.has(foldables[i].item)) {
                const group = this.getAdvGroupForItem(placement, foldables[i].item);
                return group ?? foldables[i].item;
            }
        }
        return undefined;
    }

    getAdvAreaResizeEntryRawWidth(entry) {
        if (this.advAreaResizePlacement === undefined) {
            return undefined;
        }
        const placement = ToolBarParamUtils.getEffectivePlacement(entry.placement);
        if (this.getAdvAreaResizeTargetEntry(placement) !== entry) {
            return undefined;
        }
        const manual = this.advAreaManualMainSizes.get(placement);
        if (manual === undefined) {
            return undefined;
        }
        const hidden = new Set(this.advHiddenItems);
        const natural = this.computeAdvAreaNaturalWidth(placement, hidden, this.advTitleRenderWidth);
        const entryNatural = this.computeAdvEntryUnitWidth(entry, hidden);
        const emptyGap = entryNatural <= ADV_FIT_EPSILON ?
            Util.lengthMetricsToVp(this.getEffectiveSpacing()) : 0;
        return entryNatural + manual - natural - emptyGap;
    }

    getAdvAreaResizeEntryMainSize(entry) {
        const raw = this.getAdvAreaResizeEntryRawWidth(entry);
        if (raw === undefined) {
            return undefined;
        }
        const hidden = new Set(this.advHiddenItems);
        const isEmpty = this.computeAdvEntryUnitWidth(entry, hidden) <= ADV_FIT_EPSILON;
        if (isEmpty) {
            if (raw <= -Util.lengthMetricsToVp(this.getEffectiveSpacing()) + ADV_FIT_EPSILON) {
                return undefined;
            }
            return Math.max(0, raw);
        }
        const clamped = Math.max(0, raw);
        return clamped > ADV_FIT_EPSILON ? clamped : undefined;
    }

    getAdvAreaResizeEntryMainLength(entry) {
        const target = this.getAdvAreaResizeEntryMainSize(entry);
        return target === undefined ? undefined : `${target}vp`;
    }

    computeAdvEntryUnitWidth(entry, hidden) {
        if (this.isToolBarItemGroup(entry)) {
            return this.computeAdvGroupUnitWidth(entry, hidden);
        }
        return hidden.has(entry) ? 0 :
            this.computeAdvSingleUnitWidth(entry);
    }

    getAdvAreaResizeEntryPadding(entry) {
        const padding = this.isToolBarItemGroup(entry) ?
            this.getEffectiveGroupPadding(entry) : this.getEffectivePadding();
        const target = this.getAdvAreaResizeEntryMainSize(entry);
        if (target === undefined) {
            return padding;
        }
        const configured = this.isVertical() ?
            (Number(padding.top) || 0) + (Number(padding.bottom) || 0) :
            (Number(padding.left) || 0) + (Number(padding.right) || 0);
        if (configured <= 0) {
            return padding;
        }
        const hidden = new Set(this.advHiddenItems);
        const entryNatural = this.computeAdvEntryUnitWidth(entry, hidden);
        const content = Math.max(0, entryNatural - configured);
        const available = Math.max(0, target - content);
        const scale = Math.min(1, available / configured);
        const result = {};
        if (this.isVertical()) {
            result.top = (Number(padding.top) || 0) * scale;
            result.bottom = (Number(padding.bottom) || 0) * scale;
            result.left = padding.left;
            result.right = padding.right;
        } else {
            result.left = (Number(padding.left) || 0) * scale;
            result.right = (Number(padding.right) || 0) * scale;
            result.top = padding.top;
            result.bottom = padding.bottom;
        }
        return result;
    }

    getAdvAreaResizeEntryBorderWidth(entry) {
        const raw = this.isToolBarItemGroup(entry) ?
            entry.style?.borderWidth :
            this.advancedToolBarModifier?.styleConfigsValue?.borderWidth;
        const base = this.isToolBarItemGroup(entry) ?
            this.getEffectiveGroupBorderWidth(entry) : this.getEffectiveBorderWidth();
        const target = this.getAdvAreaResizeEntryMainSize(entry);
        if (raw === undefined || target === undefined) {
            return base;
        }
        const baseVp = Util.lengthMetricsToVp(raw);
        if (!Number.isFinite(baseVp) || baseVp <= 0) {
            return base;
        }
        const scaled = Math.min(baseVp, target / 2);
        return scaled > ADV_FIT_EPSILON ? `${scaled}vp` : 0;
    }

    makeMainAxisSpaceMargin(mainAxisEndVp) {
        return {
            start: LengthMetrics.vp(0),
            end: this.isVertical() ? LengthMetrics.vp(0) : LengthMetrics.vp(mainAxisEndVp),
            top: LengthMetrics.vp(0),
            bottom: this.isVertical() ? LengthMetrics.vp(mainAxisEndVp) : LengthMetrics.vp(0),
        };
    }

    makeCollapsedMainAxisMargin(mainSizeVp) {
        const half = -Math.max(0, mainSizeVp) / 2;
        return {
            start: this.isVertical() ? LengthMetrics.vp(0) : LengthMetrics.vp(half),
            end: this.isVertical() ? LengthMetrics.vp(0) : LengthMetrics.vp(half),
            top: this.isVertical() ? LengthMetrics.vp(half) : LengthMetrics.vp(0),
            bottom: this.isVertical() ? LengthMetrics.vp(half) : LengthMetrics.vp(0),
        };
    }

    shouldMountAdvItem(item) {
        return this.shouldRenderAdvItem(item) || this.advExitingItems.has(item);
    }

    hasExitingGroupChild(group) {
        if (this.advExitingItems.size === 0) {
            return false;
        }
        for (let i = 0; i < group.items.length; i++) {
            if (this.advExitingItems.has(group.items[i])) {
                return true;
            }
        }
        return false;
    }

    hasNextAdvGroupChildAt(group, index) {
        if (index < 0 || index >= group.items.length) {
            return false;
        }
        if (this.isBuoyGroup(group) && this.buoyContext.hasCustomBuoyContent()) {
            return true;
        }
        for (let i = index + 1; i < group.items.length; i++) {
            const child = group.items[i];
            if (this.shouldRenderAdvItem(child) && !this.advEnteringMarginItems.has(child)) {
                return true;
            }
        }
        return false;
    }

    getAdvChildSpaceMargin(item, group) {
        if (group !== undefined) {
            if (this.isAdvItemCollapsed(item)) {
                return this.makeCollapsedMainAxisMargin(this.getAdvItemMainSize(item));
            }
            const index = group.items.indexOf(item);
            return this.makeMainAxisSpaceMargin(
                this.hasNextAdvGroupChildAt(group, index) ? this.getEffectiveGroupSpace(group) : 0);
        }
        const hasBuoyTrailing = this.isBuoySingleItem(item) && this.buoyContext.hasCustomBuoyContent();
        return this.makeMainAxisSpaceMargin(hasBuoyTrailing ? Util.lengthMetricsToVp(this.getEffectiveSpacing()) : 0);
    }

    getAdvGroupSeparatorMargin(group, index) {
        if (index >= 0 && index < group.items.length && this.isAdvItemCollapsed(group.items[index])) {
            return this.makeMainAxisSpaceMargin(0);
        }
        return this.makeMainAxisSpaceMargin(
            this.hasNextAdvGroupChildAt(group, index) ? this.getEffectiveGroupSpace(group) : 0);
    }

    isAdvEntryRendered(entry) {
        if (this.isToolBarItemGroup(entry)) {
            const group = entry;
            return this.isBuoyGroup(group) ||
                this.hasVisibleGroupChild(group) ||
                this.shouldRenderAdvAreaResizeEntry(group);
        }
        const item = entry;
        if (this.isAdvOverflowTriggerActive(item)) {
            return this.shouldRenderAdvItem(item);
        }
        return this.shouldRenderAdvItem(item) || this.shouldRenderAdvAreaResizeEntry(item);
    }

    hasNextAdvAreaChild(entry) {
        const placement = ToolBarParamUtils.getEffectivePlacement(entry.placement);
        const entries = this.getItemsByPlacement(placement);
        const entryIndex = entries.indexOf(entry);
        if (entryIndex < 0) {
            return false;
        }
        const titleInsertIndex = this.getAdvTitleInsertIndex(placement);
        if (this.hasAdvTitle() && titleInsertIndex > entryIndex) {
            return true;
        }
        for (let i = entryIndex + 1; i < entries.length; i++) {
            const candidate = entries[i];
            if (this.isAdvEntryRendered(candidate) && !this.advEnteringMarginEntries.has(candidate)) {
                return true;
            }
        }
        return false;
    }

    getAdvTitleSpaceMargin() {
        if (this.isBuoyMode() || !this.hasAdvTitle()) {
            return this.makeMainAxisSpaceMargin(0);
        }
        const placement = this.getEffectiveTitlePlacement();
        const insertIndex = this.getAdvTitleInsertIndex(placement);
        if (insertIndex < 0) {
            return this.makeMainAxisSpaceMargin(0);
        }
        const entries = this.getItemsByPlacement(placement);
        for (let i = insertIndex; i < entries.length; i++) {
            if (this.isAdvEntryRendered(entries[i]) && !this.advEnteringMarginEntries.has(entries[i])) {
                return this.makeMainAxisSpaceMargin(Util.lengthMetricsToVp(this.getEffectiveSpacing()));
            }
        }
        return this.makeMainAxisSpaceMargin(0);
    }

    getAdvAreaResizeMarginCompensator(entry) {
        const raw = this.getAdvAreaResizeEntryRawWidth(entry);
        if (raw === undefined || raw >= 0) {
            return 0;
        }
        const hidden = new Set(this.advHiddenItems);
        if (this.computeAdvEntryUnitWidth(entry, hidden) > ADV_FIT_EPSILON) {
            return 0;
        }
        const spacing = Util.lengthMetricsToVp(this.getEffectiveSpacing());
        return Math.min(-raw, spacing);
    }

    getAdvEntryMargin(entry) {
        if (this.isBuoyMode()) {
            return this.makeMainAxisSpaceMargin(0);
        }
        if (this.isAdvEntryCollapsed(entry)) {
            const mainSize = this.isToolBarItemGroup(entry) ?
                this.getAdvGroupWrapperPadding(entry) :
                this.computeAdvSingleUnitWidth(entry);
            return this.makeCollapsedMainAxisMargin(mainSize);
        }
        const spacing = this.hasNextAdvAreaChild(entry) ? Util.lengthMetricsToVp(this.getEffectiveSpacing()) : 0;
        const compensator = this.getAdvAreaResizeMarginCompensator(entry);
        return this.makeMainAxisSpaceMargin(spacing - compensator);
    }

    collectVisibleOverflowItems(hasOverflow) {
        const visible = new Set();
        if (!hasOverflow) {
            return visible;
        }
        for (let i = 0; i < this.advEntries.length; i++) {
            const entry = this.advEntries[i];
            if (this.isToolBarItemGroup(entry)) {
                const group = entry;
                for (let j = 0; j < group.items.length; j++) {
                    const child = group.items[j];
                    if (this.isAdvOverflowTriggerActive(child) && this.shouldRenderAdvOverflowButtonItem(child)) {
                        visible.add(child);
                    }
                }
            } else {
                const item = entry;
                if (this.isAdvOverflowTriggerActive(item) && this.shouldRenderAdvOverflowButtonItem(item)) {
                    visible.add(item);
                }
            }
        }
        return visible;
    }

    isAdvItemRenderedWithHidden(item, hiddenSet, overflowVisible) {
        if (this.isAdvOverflowTriggerActive(item)) {
            return overflowVisible.has(item);
        }
        return !hiddenSet.has(item);
    }

    isAdvEntryRenderedWithHidden(entry, hiddenSet, overflowVisible) {
        if (this.isToolBarItemGroup(entry)) {
            const group = entry;
            if (this.isBuoyGroup(group) || this.shouldRenderAdvAreaResizeEntry(group)) {
                return true;
            }
            for (let i = 0; i < group.items.length; i++) {
                if (this.isAdvItemRenderedWithHidden(group.items[i], hiddenSet, overflowVisible)) {
                    return true;
                }
            }
            return false;
        }
        const item = entry;
        if (this.isAdvOverflowTriggerActive(item)) {
            return overflowVisible.has(item);
        }
        return !hiddenSet.has(item) || this.shouldRenderAdvAreaResizeEntry(item);
    }

    clearAdvExiting() {
        this.advExitingToken++;
        if (this.advExitingItems.size > 0) {
            this.advExitingItems = new Set();
        }
        if (this.advExitingEntries.size > 0) {
            this.advExitingEntries = new Set();
        }
        if (this.advExitingFadedItems.size > 0) {
            this.advExitingFadedItems = new Set();
        }
        if (this.advExitingFadedEntries.size > 0) {
            this.advExitingFadedEntries = new Set();
        }
    }

    startAdvExitingFade(uiContext) {
        if (this.advExitingItems.size === 0 && this.advExitingEntries.size === 0) {
            return;
        }
        const exitToken = ++this.advExitingToken;
        uiContext.animateTo({
            curve: Curve.EaseOut,
            duration: ADV_EXIT_FADE_DURATION,
            onFinish: () => {
                this.finishAdvExiting(exitToken);
            },
        }, () => {
            this.advExitingFadedItems = new Set(this.advExitingItems);
            this.advExitingFadedEntries = new Set(this.advExitingEntries);
        });
    }

    finishAdvExiting(token) {
        if (token !== this.advExitingToken) {
            return;
        }
        this.clearAdvExiting();
    }

    clearAdvEnteringMargins() {
        this.advEnteringMarginToken++;
        if (this.advEnteringMarginItems.size > 0) {
            this.advEnteringMarginItems = new Set();
        }
        if (this.advEnteringMarginEntries.size > 0) {
            this.advEnteringMarginEntries = new Set();
        }
        this.clearAdvExiting();
    }

    updateAdvEnteringMargins(previousHidden, nextHidden, animate) {
        const nextHiddenSet = new Set(nextHidden);
        const nextHasOverflow = this.isAdvOverflowNeeded(nextHiddenSet);
        const prevOverflowVisible = this.advPrevOverflowVisible;
        const nextOverflowVisible = this.collectVisibleOverflowItems(nextHasOverflow);
        this.advPrevOverflowVisible = nextOverflowVisible;
        if (!animate || this.isBuoyMode()) {
            this.clearAdvEnteringMargins();
            return false;
        }
        const prevHiddenSet = new Set(previousHidden);
        let enteringItemsChanged = false;
        let enteringEntriesChanged = false;
        let exitingItemsChanged = false;
        let exitingEntriesChanged = false;
        let fadedItemsChanged = false;
        let fadedEntriesChanged = false;
        let addedEntering = false;
        let addedExiting = false;
        const nextEnteringItems = new Set(this.advEnteringMarginItems);
        const nextEnteringEntries = new Set(this.advEnteringMarginEntries);
        const nextExitingItems = new Set(this.advExitingItems);
        const nextExitingEntries = new Set(this.advExitingEntries);
        const nextFadedItems = new Set(this.advExitingFadedItems);
        const nextFadedEntries = new Set(this.advExitingFadedEntries);
        for (let i = 0; i < this.advEntries.length; i++) {
            const entry = this.advEntries[i];
            const wasEntryRendered = this.isAdvEntryRenderedWithHidden(entry, prevHiddenSet, prevOverflowVisible);
            const isEntryRendered = this.isAdvEntryRenderedWithHidden(entry, nextHiddenSet, nextOverflowVisible);
            const isOverflowEntry = !this.isToolBarItemGroup(entry) &&
                this.isAdvOverflowTriggerActive(entry);
            if (isEntryRendered) {
                if (nextExitingEntries.delete(entry)) {
                    exitingEntriesChanged = true;
                    if (nextFadedEntries.delete(entry)) {
                        fadedEntriesChanged = true;
                    }
                } else if (!wasEntryRendered) {
                    if (!nextEnteringEntries.has(entry)) {
                        nextEnteringEntries.add(entry);
                        enteringEntriesChanged = true;
                        addedEntering = true;
                    }
                }
            } else {
                const wasPendingEnter = nextEnteringEntries.delete(entry);
                if (wasPendingEnter) {
                    enteringEntriesChanged = true;
                } else if (wasEntryRendered && !(isOverflowEntry && this.advOverflowMenuOpen)) {
                    if (!nextExitingEntries.has(entry)) {
                        nextExitingEntries.add(entry);
                        exitingEntriesChanged = true;
                        addedExiting = true;
                    }
                }
            }
            if (this.isToolBarItemGroup(entry)) {
                const group = entry;
                for (let j = 0; j < group.items.length; j++) {
                    const child = group.items[j];
                    const wasChildRendered =
                        this.isAdvItemRenderedWithHidden(child, prevHiddenSet, prevOverflowVisible);
                    const isChildRendered = this.isAdvItemRenderedWithHidden(child, nextHiddenSet, nextOverflowVisible);
                    const isOverflowChild = this.isAdvOverflowTriggerActive(child);
                    if (isChildRendered) {
                        if (nextExitingItems.delete(child)) {
                            exitingItemsChanged = true;
                            if (nextFadedItems.delete(child)) {
                                fadedItemsChanged = true;
                            }
                        } else if (!wasChildRendered) {
                            if (!nextEnteringItems.has(child)) {
                                nextEnteringItems.add(child);
                                enteringItemsChanged = true;
                                addedEntering = true;
                            }
                        }
                    } else {
                        const wasPendingEnter = nextEnteringItems.delete(child);
                        if (wasPendingEnter) {
                            enteringItemsChanged = true;
                        } else if (wasChildRendered && !(isOverflowChild && this.advOverflowMenuOpen)) {
                            if (!nextExitingItems.has(child)) {
                                nextExitingItems.add(child);
                                exitingItemsChanged = true;
                                addedExiting = true;
                            }
                        }
                    }
                }
            }
        }
        if (enteringItemsChanged) {
            this.advEnteringMarginItems = nextEnteringItems;
        }
        if (enteringEntriesChanged) {
            this.advEnteringMarginEntries = nextEnteringEntries;
        }
        if (exitingItemsChanged) {
            this.advExitingItems = nextExitingItems;
        }
        if (exitingEntriesChanged) {
            this.advExitingEntries = nextExitingEntries;
        }
        if (fadedItemsChanged) {
            this.advExitingFadedItems = nextFadedItems;
        }
        if (fadedEntriesChanged) {
            this.advExitingFadedEntries = nextFadedEntries;
        }
        if (addedEntering) {
            this.scheduleAdvEnteringMarginRelease();
        }
        if (addedExiting && this.advAxisConfigAnimating) {
            this.advAxisConfigAddedExiting = true;
        }
        return addedExiting;
    }

    scheduleAdvEnteringMarginRelease() {
        if (this.advEnteringMarginItems.size === 0 && this.advEnteringMarginEntries.size === 0) {
            return;
        }
        const uiContext = this.getUIContext();
        if (!uiContext) {
            this.advEnteringMarginToken++;
            if (this.advEnteringMarginItems.size > 0) {
                this.advEnteringMarginItems = new Set();
            }
            if (this.advEnteringMarginEntries.size > 0) {
                this.advEnteringMarginEntries = new Set();
            }
            return;
        }
        const token = ++this.advEnteringMarginToken;
        let released = false;
        const doRelease = () => {
            if (released || token !== this.advEnteringMarginToken) {
                return;
            }
            released = true;
            this.releaseAllAdvEnteringMargins();
        };
        uiContext.postFrameCallback(new AdvMarginFrameCallback(() => {
            if (token !== this.advEnteringMarginToken) {
                return;
            }
            uiContext.postFrameCallback(new AdvMarginFrameCallback(doRelease));
        }));
        uiContext.postDelayedFrameCallback(new AdvMarginFrameCallback(doRelease), 32);
    }

    releaseAllAdvEnteringMargins() {
        if (this.advEnteringMarginItems.size === 0 && this.advEnteringMarginEntries.size === 0) {
            return;
        }
        const release = () => {
            this.advEnteringMarginToken++;
            if (this.advEnteringMarginItems.size > 0) {
                this.advEnteringMarginItems = new Set();
            }
            if (this.advEnteringMarginEntries.size > 0) {
                this.advEnteringMarginEntries = new Set();
            }
        };
        if (this.advAreaResizePlacement === undefined && !this.isBuoyMode()) {
            const uiContext = this.getUIContext();
            if (uiContext) {
                uiContext.animateTo({
                    curve: advLayoutCurve(),
                    duration: ADV_LAYOUT_SPRING_DURATION,
                }, release);
                return;
            }
        }
        release();
    }

    shouldRenderAdvAreaResizeEntry(entry) {
        return this.getAdvAreaResizeEntryMainLength(entry) !== undefined;
    }

    isAdvAreaResizeHandleEdgeTitle(placement, isStart) {
        if (!this.hasAdvTitle()) {
            return false;
        }
        const insertIndex = this.getAdvTitleInsertIndex(placement);
        if (insertIndex < 0) {
            return false;
        }
        const entries = this.getItemsByPlacement(placement);
        const logicalStart = this.isAdvAreaLayoutRtl() ? !isStart : isStart;
        if (logicalStart) {
            for (let i = 0; i < insertIndex && i < entries.length; i++) {
                if (this.isAdvEntryVisible(entries[i])) {
                    return false;
                }
            }
            return true;
        }
        for (let i = insertIndex; i < entries.length; i++) {
            if (this.isAdvEntryVisible(entries[i])) {
                return false;
            }
        }
        return true;
    }

    getAdvAreaResizeHandleEdgeEntry(placement, isStart) {
        const entries = this.getItemsByPlacement(placement);
        const logicalStart = this.isAdvAreaLayoutRtl() ? !isStart : isStart;
        for (let i = 0; i < entries.length; i++) {
            const index = logicalStart ? i : entries.length - 1 - i;
            const entry = entries[index];
            if (this.isAdvEntryVisible(entry)) {
                return entry;
            }
        }
        return undefined;
    }

    getAdvAreaResizeHandleEdgeRadius(placement, isStart) {
        const groupLength = this.getEffectiveToolBarCross();
        const maxRadius = Math.max(0, groupLength / 2);
        const entry = this.getAdvAreaResizeHandleEdgeEntry(placement, isStart);
        const group = entry !== undefined && this.isToolBarItemGroup(entry) ?
            entry : undefined;
        const raw = group?.style?.borderRadius ?? this.advancedToolBarModifier?.styleConfigsValue?.borderRadius;
        if (raw !== undefined) {
            const radius = Util.lengthMetricsToVp(raw);
            if (radius >= 0) {
                return Math.min(radius, maxRadius);
            }
        }
        return maxRadius;
    }

    getAdvAreaResizeHandleArcCommands(placement, isStart) {
        const px = (value) => this.getUIContext().vp2px(value);
        const groupLength = this.getEffectiveToolBarCross();
        const edgeRadius = this.getAdvAreaResizeHandleEdgeRadius(placement, isStart);
        const arcRadius = edgeRadius + ADV_AREA_RESIZE_HANDLE_GAP + ADV_AREA_RESIZE_HANDLE_STROKE / 2;
        const arcHeight = 2 * arcRadius * ADV_AREA_RESIZE_HANDLE_ARC_HEIGHT_RATIO;
        const halfAngle = Math.asin(ADV_AREA_RESIZE_HANDLE_ARC_HEIGHT_RATIO);
        const endpointMain = -edgeRadius + arcRadius * Math.cos(halfAngle);
        const startCross = -arcHeight / 2;
        const endCross = arcHeight / 2;
        const direction = isStart ? -1 : 1;
        const sweep = isStart === this.isVertical() ? 1 : 0;
        const toPoint = (main, cross) => {
            const mainCoordinate = px(GROUP_RESIZE_HANDLE_SIZE / 2 + direction * main);
            const crossCoordinate = px(groupLength / 2 + cross);
            return this.isVertical() ? `${crossCoordinate} ${mainCoordinate}` : `${mainCoordinate} ${crossCoordinate}`;
        };
        return `M ${toPoint(endpointMain, startCross)} ` +
            `A ${px(arcRadius)} ${px(arcRadius)} 0 0 ${sweep} ${toPoint(endpointMain, endCross)}`;
    }

    getAdvToolBarContentWidthHeigth(isW) {
        if (this.isBuoyMode()) {
            return this.getBuoySizeVp();
        }
        const cap = isW ? this.constraintMaxWidth : this.constraintMaxHeight;
        if (this.isVertical() === isW) {
            if (this.bridge !== undefined && cap !== undefined) {
                return cap;
            }
            return this.toLengthString(this.getEffectiveCrossAxisLength());
        }
        if (this.bridge !== undefined && cap !== undefined) {
            return cap;
        }
        const main = this.getEffectiveMainAxisLength();
        if (main.unit === LengthUnit.PERCENT) {
            return this.toLengthString(main);
        }
        const value = Util.lengthMetricsToVp(main);
        return cap !== undefined ? Math.min(value, cap) : value;
    }

    getAdvContentAxisClamp(isW) {
        if (this.isBuoyMode()) {
            return isW ? this.constraintMaxWidth : this.constraintMaxHeight;
        }
        const cap = isW ? this.constraintMaxWidth : this.constraintMaxHeight;
        if (this.bridge !== undefined && cap !== undefined) {
            return undefined;
        }
        if (this.isVertical() !== isW) {
            const main = this.getEffectiveMainAxisLength();
            if (main.unit === LengthUnit.PERCENT) {
                return cap;
            }
            return undefined;
        }
        return cap;
    }

    advToolBarContent(parent = null) {
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            Stack.create();
            Stack.id(`adv_content`);
            Stack.width(this.getAdvToolBarContentWidthHeigth(true));
            Stack.height(this.getAdvToolBarContentWidthHeigth(false));
            Stack.hitTestBehavior(HitTestMode.Transparent);
            Stack.onSizeChange((_oldValue, newValue) => {
                this.onAdvContentMainAxisSizeChange(newValue);
            });
            Stack.constraintSize({
                maxWidth: this.getAdvContentAxisClamp(true),
                maxHeight: this.getAdvContentAxisClamp(false),
            });
        }, Stack);
        this.renderAdvArea.bind(this)(ToolBarV2ItemPlacement.LEADING);
        this.renderAdvArea.bind(this)(ToolBarV2ItemPlacement.TRAILING);
        this.renderAdvArea.bind(this)(ToolBarV2ItemPlacement.MAIN);
        Stack.pop();
    }

    updateComputedAdvAreaRects(mainRef, crossRef) {
        const placements = [
            ToolBarV2ItemPlacement.LEADING, ToolBarV2ItemPlacement.MAIN, ToolBarV2ItemPlacement.TRAILING
        ];
        for (let i = 0; i < placements.length; i++) {
            this.bridge?.setAreaRect(placements[i], 0, 0, 0, 0);
            this.syncResizeHandleRectsForAdvArea(placements[i], 0, 0, 0, 0);
        }
        const vertical = this.isVertical();
        const mainReference = vertical ? (crossRef ?? 0) : (mainRef ?? 0);
        const crossReference = vertical ? (mainRef ?? 0) : (crossRef ?? 0);
        const mainSize = this.getConstrainedAdvMainAxisLength(mainReference);
        const crossSize = this.getEffectiveToolBarCross(crossReference);
        if (mainSize > 0) {
            this.advBudgetSeeded = false;
            this.advStableBudget = -1;
            this.computeAdvVisibility(mainSize, false, true);
        }
        const metrics = this.computeAdvZoneWidths(new Set(this.advHiddenItems), this.advTitleRenderWidth);
        if (!this.bridge || !metrics) {
            return;
        }
        const zones = this.getComputedAdvZones(metrics, mainSize);
        for (let zi = 0; zi < zones.length; zi++) {
            const zone = zones[zi];
            if (zone[2] > 0) {
                if (vertical) {
                    this.bridge.setAreaRect(zone[0], 0, zone[1], crossSize, zone[2]);
                    this.syncResizeHandleRectsForAdvArea(zone[0], 0, zone[1], crossSize, zone[2]);
                } else {
                    this.bridge.setAreaRect(zone[0], zone[1], 0, zone[2], crossSize);
                    this.syncResizeHandleRectsForAdvArea(zone[0], zone[1], 0, zone[2], crossSize);
                }
            }
        }
    }

    getComputedAdvZones(metrics, mainSize) {
        const sizes = [metrics.leading, metrics.main, metrics.trailing];
        const placements = [
            ToolBarV2ItemPlacement.LEADING, ToolBarV2ItemPlacement.MAIN, ToolBarV2ItemPlacement.TRAILING
        ];
        const starts = [0, 0, 0];
        if (this.advAreaOverallAlign === ToolBarV2ItemPlacement.MAIN) {
            starts[2] = mainSize - sizes[2];
            starts[1] = (this.advMainClamped && this.advMainFlowOffset > 0)
                ? this.advMainFlowOffset : (mainSize - sizes[1]) / 2;
        } else {
            const fromEnd = this.advAreaOverallAlign === ToolBarV2ItemPlacement.TRAILING;
            let cursor = fromEnd ? mainSize : 0;
            for (let step = 0; step < 3; step++) {
                const zi = fromEnd ? 2 - step : step;
                if (sizes[zi] <= 0) {
                    continue;
                }
                if (fromEnd) {
                    cursor -= sizes[zi];
                    starts[zi] = cursor;
                    cursor -= DEFAULT_ZONE_GAP;
                } else {
                    starts[zi] = cursor;
                    cursor += sizes[zi] + DEFAULT_ZONE_GAP;
                }
            }
        }
        const result = [];
        for (let i = 0; i < placements.length; i++) {
            const size = Math.max(0, Math.min(sizes[i], mainSize));
            const start = Math.max(0, Math.min(mainSize - size, starts[i]));
            result.push([placements[i], start, size]);
        }
        return result;
    }

    getAdvAccessibilityText(item) {
        if (this.isBuoyRepresentativeItem(item)) {
            return '展开工具栏';
        }
        return item.accessibilityText ?? item.content?.text;
    }

    getAdvAccessibilityDescription(item) {
        if (this.isBuoyRepresentativeItem(item)) {
            return '展开工具栏';
        }
        return item.accessibilityDescription ?? '';
    }

    getAdvAccessibilityLevel(item) {
        if (this.isBuoyRepresentativeItem(item)) {
            return 'auto';
        }
        return item.accessibilityLevel ?? 'auto';
    }

    getFontSizeScale() {
        let context = this.getUIContext();
        let fontScaleSystem = context.getHostContext()?.config?.fontSizeScale ?? 1;
        if (!this.isFollowSystem) {
            return 1;
        } else {
            return Math.min(fontScaleSystem, this.maxFontSizeScale);
        }
    }

    isItemActivating(index) {
        return this.localActivatedIndex === index && (this.toolBarList[index]?.state === ToolBarV2ItemState.ACTIVATE);
    }

    getToolBarSymbolModifier(index) {
        if (this.isItemActivating(index)) {
            return this.toolBarList[index]?.symbol?.activated;
        }
        return this.toolBarList[index]?.symbol?.normal;
    }

    getIconColor(index) {
        if (this.isItemActivating(index)) {
            return this.toolBarList[index]?.image?.activatedColor?.color ?? this.theme.iconActivePrimaryColor;
        }
        return this.toolBarList[index]?.image?.color?.color ?? this.theme.iconPrimaryColor;
    }

    getTextColor(index) {
        if (this.isItemActivating(index)) {
            return this.toolBarList[index]?.content.activatedColor?.color ?? this.theme.fontActivatedPrimaryColor;
        }
        return this.toolBarList[index]?.content.color?.color ?? this.theme.fontPrimaryColor;
    }

    toLengthString(value) {
        if (value === undefined) {
            return '';
        }
        const length = value.value;
        let lengthString = '';
        switch (value.unit) {
            case LengthUnit.PX:
                lengthString = `${length}px`;
                break;
            case LengthUnit.FP:
                lengthString = `${length}fp`;
                break;
            case LengthUnit.LPX:
                lengthString = `${length}lpx`;
                break;
            case LengthUnit.PERCENT:
                lengthString = `${length * 100}%`;
                break;
            case LengthUnit.VP:
                lengthString = `${length}vp`;
                break;
            default:
                lengthString = `${length}vp`;
                break;
        }
        return lengthString;
    }

    clickEventAction(index) {
        let toolbar = this.toolBarList[index];
        if (toolbar.state === ToolBarV2ItemState.ACTIVATE) {
            if (this.localActivatedIndex === index) {
                this.localActivatedIndex = -1;
            } else {
                this.localActivatedIndex = index;
            }
        }
        if (toolbar.state !== ToolBarV2ItemState.DISABLE) {
            toolbar.action && toolbar.action(index);
        }
    }

    getItemGestureModifier(item, index) {
        if (!item?.icon) {
            return undefined;
        }
        let buttonGestureModifier = new ButtonGestureModifier();
        buttonGestureModifier.gestureCallBack = (event) => {
            if (this.fontSize >= ButtonGestureModifier.minFontSize) {
                event.addGesture(
                    new LongPressGestureHandler({ repeat: false, duration: ButtonGestureModifier.longPressTime })
                        .onAction(() => {
                            promptAction.openCustomDialog({
                                builder: () => {
                                    this.itemCardDialogBuilder(item, index);
                                },
                                onWillAppear: () => {
                                    try {
                                        let context = this.getUIContext().getHostContext();
                                        let mainWindowStage = context.windowStage.getMainWindowSync();
                                        let properties = mainWindowStage.getWindowProperties();
                                        if (px2vp(properties.windowRect.height) > SCREEN_WIDTH_BREAK_POINT) {
                                            this.itemCardTextMaxLine = VERTICAL_SCREEN_TEXT_MAX_LINES;
                                        } else {
                                            this.itemCardTextMaxLine = HORIZONTAL_SCREEN_TEXT_MAX_LINES;
                                        }
                                    } catch (err) {
                                        let code = err?.code;
                                        let message = err?.message;
                                        hilog.error(0x3900, 'Ace',
                                            `ToolBarV2 get window height failed, code: ${code}, message: ${message}`);
                                    }
                                },
                                maskColor: Color.Transparent,
                                isModal: true,
                                backgroundBlurStyle: BlurStyle.COMPONENT_ULTRA_THICK,
                                backgroundColor: Color.Transparent,
                                shadow: ShadowStyle.OUTER_DEFAULT_LG,
                                cornerRadius: {
                                    'id': 125830915,
                                    'type': 10002,
                                    params: ['sys.float.corner_radius_level10'],
                                    'bundleName': '__harDefaultBundleName__',
                                    'moduleName': '__harDefaultModuleName__'
                                },
                                width: this.fontSize === MAX_FONT_SIZE ? MAX_DIALOG : MIN_DIALOG
                            }).then((dialogId) => {
                                this.itemDialogId = dialogId;
                            });
                        })
                        .onActionEnd(() => {
                            if (this.itemDialogId) {
                                promptAction.closeCustomDialog(this.itemDialogId);
                            }
                        })
                        .onActionCancel(() => {
                            if (this.itemDialogId) {
                                promptAction.closeCustomDialog(this.itemDialogId);
                            }
                        }));
                return;
            }
            event.clearGestures();
        };
        return buttonGestureModifier;
    }

    isToolBarItemGroup(item) {
        return item instanceof ToolBarV2ItemGroup;
    }

    castToolBarV2ItemAsAdvanced(item) {
        if (item instanceof AdvancedToolBarV2Item) {
            return item;
        }
        let wrapped = this.advWrappedItems.get(item);
        if (wrapped === undefined) {
            wrapped = new AdvancedToolBarV2Item({
                content: item.content,
                action: item.action,
                icon: item.icon,
                state: item.state,
                accessibilityText: item.accessibilityText,
                accessibilityDescription: item.accessibilityDescription,
                accessibilityLevel: item.accessibilityLevel,
            });
            this.advWrappedItems.set(item, wrapped);
        } else {
            this.updateFromToolBarV2Item(wrapped, item);
        }
        return wrapped;
    }

    buildAdvEntries() {
        this.clearAdvEnteringMargins();
        this.advPrevOverflowVisible.clear();
        for (let k = 0; k < this.advEntries.length; k++) {
            const oldEntry = this.advEntries[k];
            if (this.isToolBarItemGroup(oldEntry)) {
                const group = oldEntry;
                for (let j = 0; j < group.items.length; j++) {
                    group.items[j].onStructureChange = undefined;
                }
            } else if (oldEntry instanceof AdvancedToolBarV2Item) {
                oldEntry.onStructureChange = undefined;
            }
        }
        const list = this.toolBarList;
        const previousEntries = this.advEntries;
        this.advItemOriginalIndex = new Map();
        const entries = [];
        const groupMap = new Map();
        this.advTitleConfigs = undefined;
        let overflowItem = undefined;
        for (let i = 0; i < list.length; i++) {
            const item = this.castToolBarV2ItemAsAdvanced(list[i]);
            this.advItemOriginalIndex.set(item, i);
            if (item.titleConfigs) {
                if (this.advTitleConfigs === undefined) {
                    this.advTitleConfigs = item.titleConfigs;
                    this.advTitleDeclItem = item;
                    this.advTitleDeclIndex = i;
                    item.titleConfigs.onChange = () => {
                        this.rebuildAdvState();
                    };
                }
                continue;
            }
            if (item.isShowOverflowMenu === true) {
                if (overflowItem === undefined) {
                    overflowItem = item;
                } else {
                    continue;
                }
            }
            if (item.groupID) {
                const existing = groupMap.get(item.groupID);
                if (existing) {
                    existing.items.push(item);
                    if (!existing.style && item.groupStyle) {
                        existing.style = item.groupStyle;
                        existing.placement = item.groupStyle.placement;
                        existing.space = item.groupStyle.space;
                    }
                } else {
                    const group = new ToolBarV2ItemGroup({
                        items: [item],
                        placement: item.groupStyle?.placement,
                        space: item.groupStyle?.space,
                        style: item.groupStyle,
                    });
                    groupMap.set(item.groupID, group);
                    entries.push(group);
                }
            } else {
                entries.push(item);
            }
        }
        this.advEntries = entries;
        this.buoyContext.advEntries = this.advEntries;
        if (!this.isSameAdvEntries(previousEntries, entries)) {
            this.advEntriesRevision++;
        }
        for (let k = 0; k < entries.length; k++) {
            const entry = entries[k];
            if (this.isToolBarItemGroup(entry)) {
                const group = entry;
                for (let j = 0; j < group.items.length; j++) {
                    group.items[j].onStructureChange = () => this.rebuildAdvState();
                }
            } else if (entry instanceof AdvancedToolBarV2Item) {
                entry.onStructureChange = () => this.rebuildAdvState();
            }
        }
        if (this.advWrappedItems.size > 0) {
            const alive = new Set();
            for (let i = 0; i < list.length; i++) {
                if (!(list[i] instanceof AdvancedToolBarV2Item)) {
                    alive.add(list[i]);
                }
            }
            const stale = [];
            this.advWrappedItems.forEach((_v, k) => {
                if (!alive.has(k)) {
                    stale.push(k);
                }
            });
            for (let i = 0; i < stale.length; i++) {
                this.advWrappedItems.delete(stale[i]);
            }
        }
    }

    isSameAdvEntries(previous, next) {
        if (previous.length !== next.length) {
            return false;
        }
        for (let i = 0; i < next.length; i++) {
            const a = previous[i];
            const b = next[i];
            if (this.isToolBarItemGroup(a) || this.isToolBarItemGroup(b)) {
                if (!this.isToolBarItemGroup(a) || !this.isToolBarItemGroup(b)) {
                    return false;
                }
                const groupA = a;
                const groupB = b;
                if (groupA.items.length !== groupB.items.length) {
                    return false;
                }
                for (let j = 0; j < groupB.items.length; j++) {
                    if (groupA.items[j] !== groupB.items[j]) {
                        return false;
                    }
                }
            } else if (a !== b) {
                return false;
            }
        }
        return true;
    }

    aboutToDisappear() {
        this.clearAdvEnteringMargins();
        this.cancelAdvTitleShowTimer();
        this.cancelAdvTitleHideTimer();
        this.attachAdvModifier(undefined);
        this.getUIContext()
            .getHostContext()?.getApplicationContext()?.offSystemConfigurationUpdated(this.sysConfigUpdatedCallback);
    }

    cancelAdvTitleShowTimer() {
        if (this.advTitleShowTimer >= 0) {
            clearTimeout(this.advTitleShowTimer);
            this.advTitleShowTimer = -1;
        }
    }

    cancelAdvTitleHideTimer() {
        if (this.advTitleHideTimer >= 0) {
            clearTimeout(this.advTitleHideTimer);
            this.advTitleHideTimer = -1;
        }
    }

    getAdvExplicitColor(color) {
        if (color === undefined || color === null) {
            return undefined;
        }
        if (typeof color.autoRefresh === 'function') {
            color.autoRefresh(true);
        }
        return color;
    }

    getAdvItemGroupId(item) {
        const raw = item.groupID;
        if (typeof raw !== 'string') {
            return undefined;
        }
        const trimmed = raw.trim();
        return trimmed === '' ? undefined : trimmed;
    }

    getAdvOverflowMenuFlatItems() {
        const groups = this.getAdvOverflowMenuGroups();
        const result = [];
        for (let i = 0; i < groups.length; i++) {
            for (let j = 0; j < groups[i].items.length; j++) {
                result.push(groups[i].items[j]);
            }
        }
        return result;
    }

    getAdvOverflowMenuGroups() {
        const items = this.getAdvOverflowMenuItems();
        const groups = [];
        const groupIndex = new Map();
        for (let i = 0; i < items.length; i++) {
            const item = items[i];
            const groupId = this.getAdvItemGroupId(item);
            const groupKey = groupId ?? '__ungrouped__';
            let index = groupIndex.get(groupKey);
            if (index === undefined) {
                index = groups.length;
                groupIndex.set(groupKey, index);
                groups.push({
                    key: groupKey,
                    groupId: groupId,
                    items: [],
                });
            }
            groups[index].items.push(item);
        }
        groups.sort((a, b) => {
            return this.getGroupFirstDeclarationIndex(a) - this.getGroupFirstDeclarationIndex(b);
        });
        return groups;
    }

    getAdvSubtitleDefaultColor(themed) {
        const resource = {
            'id': 125830983,
            'type': 10001,
            params: ['sys.color.font_secondary'],
            'bundleName': '__harDefaultBundleName__',
            'moduleName': '__harDefaultModuleName__'
        };
        return resource !== undefined ? resource : themed;
    }

    getAdvSubtitleFontColor() {
        const themed = this.theme.fontSecondaryColor;
        return this.getAdvExplicitColor(this.advTitleConfigs?.subTitleStyle?.fontColor) ??
            this.getAdvSubtitleDefaultColor(themed);
    }

    getAdvTitleContentKey(content) {
        if (content === undefined || content === null) {
            return '';
        }
        if (typeof content === 'string') {
            return `s:${content}`;
        }
        const resource = content;
        return `r:${resource.id ?? ''}_${resource.type ?? ''}`;
    }

    getAdvTitleDefaultColor(themed) {
        const resource = {
            'id': 125830982,
            'type': 10001,
            params: ['sys.color.font_primary'],
            'bundleName': '__harDefaultBundleName__',
            'moduleName': '__harDefaultModuleName__'
        };
        return resource !== undefined ? resource : themed;
    }

    getAdvTitleFontColor() {
        const themed = this.theme.fontPrimaryColor;
        return this.getAdvExplicitColor(this.advTitleConfigs?.style?.fontColor) ??
            this.getAdvTitleDefaultColor(themed);
    }

    getAdvTitleInsertIndex(placement) {
        if (this.getEffectiveTitlePlacement() !== placement || this.advTitleDeclIndex < 0) {
            return -1;
        }
        const entries = this.getItemsByPlacement(placement);
        let count = 0;
        for (let i = 0; i < entries.length; i++) {
            const declIndex = this.getEntryDeclIndex(entries[i]);
            if (declIndex >= 0 && declIndex < this.advTitleDeclIndex) {
                count++;
            }
        }
        return count;
    }

    getDefaultOverflowDivider() {
        return {
            strokeWidth: LengthMetrics.vp(0.5),
            startMargin: LengthMetrics.vp(0),
            endMargin: LengthMetrics.vp(0),
            color: {
                'id': 125831013,
                'type': 10001,
                params: ['sys.color.comp_divider'],
                'bundleName': '__harDefaultBundleName__',
                'moduleName': '__harDefaultModuleName__'
            },
        };
    }

    getEntryDeclIndex(entry) {
        if (this.isToolBarItemGroup(entry)) {
            const group = entry;
            return group.items.length > 0 ? this.computeFlatIndex(group.items[0]) : Number.MAX_SAFE_INTEGER;
        }
        return this.computeFlatIndex(entry);
    }

    getGroupFirstDeclarationIndex(group) {
        let first = Number.MAX_SAFE_INTEGER;
        for (let i = 0; i < group.items.length; i++) {
            const index = this.computeFlatIndex(group.items[i]);
            if (index >= 0 && index < first) {
                first = index;
            }
        }
        return first;
    }

    hasAdvOverflowGroups() {
        if (!this.isValidDivider(this.getOverflowMenuStyle()?.menuItemGroupDivider)) {
            return false;
        }
        for (let i = 0; i < this.advHiddenItems.length; i++) {
            const item = this.advHiddenItems[i];
            if (item.builder !== undefined) {
                continue;
            }
            if (this.getAdvItemGroupId(item) !== undefined) {
                return true;
            }
        }
        return false;
    }

    hasAdvSubtitleContent() {
        const content = this.advTitleConfigs?.subTitleContent;
        if (content === undefined || content === null) {
            return false;
        }
        if (typeof content === 'string') {
            return content.trim() !== '';
        }
        const resolved = this.resolveAdvTextResource(content);
        if (resolved === undefined) {
            return false;
        }
        return resolved.trim() !== '';
    }

    hasAdvTitleContent() {
        const content = this.advTitleConfigs?.content;
        if (content === undefined || content === null) {
            return false;
        }
        if (typeof content === 'string') {
            return content !== '';
        }
        const resolved = this.resolveAdvTextResource(content);
        if (resolved === undefined) {
            return false;
        }
        return resolved !== '';
    }

    onAdvTitleVisibleChange() {
        const visible = this.advTitleConfigs?.visible ?? true;
        if (!this.advTitleVisibleApplied) {
            this.advTitleVisibleApplied = true;
            this.advTitleVisibleValue = visible;
            this.advTitleGone = !visible;
            return;
        }
        if (this.advTitleVisibleValue === visible) {
            return;
        }
        this.advTitleVisibleValue = visible;
        this.playAdvTitleVisibilityTransition(visible);
    }

    playAdvTitleVisibilityTransition(visible) {
        const version = ++this.advTitleTransitionVersion;
        if (this.isVertical() || this.advTitleConfigs === undefined) {
            this.advTitleGone = !visible;
            this.advTitleBlur = 0;
            this.advTitleOpacity = 1;
            return;
        }
        if (visible) {
            this.advTitleGone = false;
            this.advTitleBlur = ADV_TITLE_BLUR_RADIUS;
            this.advTitleOpacity = 0;
            this.rebuildAdvState();
            this.cancelAdvTitleShowTimer();
            this.cancelAdvTitleHideTimer();
            this.advTitleShowTimer = setTimeout(() => {
                this.advTitleShowTimer = -1;
                if (this.advTitleGone) {
                    return;
                }
                this.getUIContext().animateTo({
                    curve: Curve.Linear,
                    duration: ADV_TITLE_SHOW_DURATION,
                }, () => {
                    this.advTitleBlur = 0;
                    this.advTitleOpacity = 1;
                });
            }, 16);
            return;
        }
        this.cancelAdvTitleShowTimer();
        this.cancelAdvTitleHideTimer();
        this.advTitleHideTimer = setTimeout(() => {
            this.advTitleHideTimer = -1;
            if (this.advTitleGone) {
                return;
            }
            this.getUIContext().animateTo({
                curve: Curve.Linear,
                duration: ADV_TITLE_HIDE_DURATION,
                onFinish: () => {
                    if (version !== this.advTitleTransitionVersion) {
                        return;
                    }
                    this.advTitleGone = true;
                    this.advTitleBlur = 0;
                    this.rebuildAdvState();
                },
            }, () => {
                this.advTitleBlur = ADV_TITLE_BLUR_RADIUS;
                this.advTitleOpacity = 0;
            });
        }, 16);
    }

    resolveAdvTextResource(content) {
        if (content === undefined || content === null || typeof content === 'string') {
            return undefined;
        }
        const resource = content;
        const resourceId = resource.id;
        if (resourceId === undefined || resourceId === null) {
            hilog.error(0x3900, 'Ace', 'ToolBarV2 title content resource has no id, skip rendering the title');
            return undefined;
        }
        try {
            const resolved = getContext().resourceManager.getStringSync(resource.id);
            return resolved;
        } catch (err) {
            let code = err?.code;
            let message = err?.message;
            hilog.error(0x3900, 'Ace',
                `ToolBarV2 resolve title content resource failed, id: ${resourceId}, code: ${code}, message: ${message}`);
            return undefined;
        }
    }

    rebuildAdvState(animate = true) {
        const rebuild = () => {
            if (this.advTitleConfigs !== undefined) {
                this.advTitleConfigs.onChange = undefined;
            }
            this.advTitleDeclItem = undefined;
            this.advTitleDeclIndex = -1;
            this.advTitleRenderWidth = 0;
            this.advRenderMetricsCache = undefined;
            this.advRenderMetricsKey = '';
            this.advMainFlowOffset = 0;
            this.advMainClamped = false;
            this.buoyContext.advEntries = this.advEntries;
            const previousHiddenItems = this.advHiddenItems;
            this.buildAdvEntries();
            if (this.advTitleDeclItem === undefined) {
                this.advTitleConfigs = undefined;
            }
            if (previousHiddenItems.length > 0) {
                this.advHiddenItems = this.remapAdvHiddenItems(previousHiddenItems);
            }
            const signature = this.getAdvTitleSignature();
            if (signature !== this.advTitleSignature) {
                this.advTitleSignature = signature;
                this.advTitleNaturalWidth = 0;
            }
            this.computeAdvVisibility();
        };
        if (animate) {
            this.getUIContext().animateTo({
                curve: advLayoutCurve(),
                duration: ADV_LAYOUT_SPRING_DURATION,
            }, rebuild);
        } else {
            rebuild();
        }
        this.onAdvTitleVisibleChange();
    }

    getAdvTitleSignature() {
        const configs = this.advTitleConfigs;
        if (configs === undefined) {
            return '';
        }
        const content = configs.content;
        let contentKey = '';
        if (typeof content === 'string') {
            contentKey = content;
        } else if (content !== undefined && content !== null) {
            const resource = content;
            contentKey = `${resource.id}_${resource.type ?? ''}`;
        }
        const subtitle = configs.subTitleContent;
        let subtitleKey = '';
        if (typeof subtitle === 'string') {
            subtitleKey = subtitle;
        } else if (subtitle !== undefined && subtitle !== null) {
            const subtitleResource = subtitle;
            subtitleKey = `${subtitleResource.id}_${subtitleResource.type ?? ''}`;
        }
        const style = configs.style;
        const fontSize = style?.fontSize;
        const subtitleStyle = configs.subTitleStyle;
        const subtitleFontSize = subtitleStyle?.fontSize;
        return `${contentKey}|${fontSize?.value ?? ''}_${fontSize?.unit ?? ''}|` +
            `${style?.fontWeight ?? ''}|${subtitleKey}|` +
            `${subtitleFontSize?.value ?? ''}_${subtitleFontSize?.unit ?? ''}|${subtitleStyle?.fontWeight ?? ''}`;
    }

    computeFlatIndex(target) {
        return this.advItemOriginalIndex.get(target) ?? -1;
    }

    setItemContentBuilder(item) {
        this.itemContentBuilder = item.builder;
        return this.itemContentBuilder ? true : false;
    }

    getEffectiveDirection() {
        return this.bridge?.directionValue ?? this.advancedToolBarModifier?.directionValue ?? Axis.Horizontal;
    }

    getEffectiveSpacing() {
        const raw = this.advancedToolBarModifier?.styleConfigsValue?.groupSpace;
        if (raw === undefined) {
            return LengthMetrics.vp(DEFAULT_GROUP_SPACE);
        }
        const rawValue = Util.lengthMetricsToVp(raw);
        if (rawValue < GROUP_SPACE_MIN) {
            return LengthMetrics.vp(GROUP_SPACE_MIN);
        }
        if (rawValue > GROUP_SPACE_MAX) {
            return LengthMetrics.vp(GROUP_SPACE_MAX);
        }
        return LengthMetrics.vp(rawValue);
    }

    getEffectiveMainAxisLength() {
        return this.advancedToolBarModifier?.mainAxisLengthValue ?? LengthMetrics.percent(1);
    }

    getAdvMainAxisBudget(percentRef) {
        const configured = this.getEffectiveMainAxisLength();
        if (configured.unit !== LengthUnit.PERCENT) {
            return Math.max(0, Util.lengthMetricsToVp(configured));
        }
        if (percentRef !== undefined) {
            return Math.max(0, Util.lengthMetricsToVp(configured, percentRef));
        }
        return Math.max(0, this.advMainAxisSize);
    }

    getConstrainedAdvMainAxisLength(percentRef) {
        const budget = this.getAdvMainAxisBudget(percentRef);
        if (this.isVertical()) {
            if (this.constraintMaxHeight !== undefined) {
                return Math.min(budget, this.constraintMaxHeight);
            }
        } else {
            if (this.constraintMaxWidth !== undefined) {
                return Math.min(budget, this.constraintMaxWidth);
            }
        }
        return budget;
    }

    getEffectiveCrossAxisLength() {
        return this.advancedToolBarModifier?.crossAxisLengthValue ?? LengthMetrics.vp(DEFAULT_TOOLBAR_HEIGHT);
    }

    getEffectiveToolBarCross(percentRef) {
        const cross = this.getEffectiveCrossAxisLength();
        return cross ? Util.lengthMetricsToVp(cross, percentRef) : DEFAULT_TOOLBAR_HEIGHT;
    }

    getHalfCrossAxis() {
        const cross = this.getEffectiveCrossAxisLength();
        const halfValue = (cross ? Util.lengthMetricsToVp(cross) : DEFAULT_TOOLBAR_HEIGHT) / 2;
        return `${halfValue}vp`;
    }

    getEffectiveBorderRadius() {
        const style = this.advancedToolBarModifier?.styleConfigsValue;
        if (style?.borderRadius) {
            return this.toLengthString(style.borderRadius);
        }
        return this.getHalfCrossAxis();
    }

    isBorderRadiusHalfCrossAxis(placement, isStart) {
        const cross = this.getEffectiveToolBarCross();
        if (cross <= 0 || this.isAdvAreaResizeHandleEdgeTitle(placement, isStart)) {
            return false;
        }
        const radius = this.getAdvAreaResizeHandleEdgeRadius(placement, isStart);
        return radius >= cross / 2 - 0.5;
    }

    getEffectiveBorderWidth() {
        const style = this.advancedToolBarModifier?.styleConfigsValue;
        if (style?.borderWidth) {
            return this.toLengthString(style.borderWidth);
        }
        return 0;
    }

    getEffectiveBorderColor() {
        const style = this.advancedToolBarModifier?.styleConfigsValue;
        if (style?.borderColor) {
            return style.borderColor.color;
        }
        return Color.Transparent;
    }

    getEffectiveGroupBorderRadius(group) {
        if (group?.style?.borderRadius) {
            return this.toLengthString(group.style.borderRadius);
        }
        const style = this.advancedToolBarModifier?.styleConfigsValue;
        if (style?.borderRadius) {
            return this.toLengthString(style.borderRadius);
        }
        return this.getHalfCrossAxis();
    }

    getEffectiveGroupBorderWidth(group) {
        if (group?.style?.borderWidth) {
            return this.toLengthString(group.style.borderWidth);
        }
        const style = this.advancedToolBarModifier?.styleConfigsValue;
        if (style?.borderWidth) {
            return this.toLengthString(style.borderWidth);
        }
        return 0;
    }

    getEffectiveGroupBorderColor(group) {
        if (group?.style?.borderColor) {
            return group.style.borderColor.color;
        }
        const style = this.advancedToolBarModifier?.styleConfigsValue;
        if (style?.borderColor) {
            return style.borderColor.color;
        }
        return Color.Transparent;
    }

    getEffectiveGroupBg(group) {
        if (this.getEffectiveSystemBackgroundMaterial()) {
            return Color.Transparent;
        }
        if (group?.style?.backgroundColor) {
            return group.style.backgroundColor.color;
        }
        const style = this.advancedToolBarModifier?.styleConfigsValue;
        if (style?.backgroundColor) {
            return style.backgroundColor.color;
        }
        return {
            'id': 125831004,
            'type': 10001,
            params: ['sys.color.comp_background_primary'],
            'bundleName': '__harDefaultBundleName__',
            'moduleName': '__harDefaultModuleName__'
        };
    }

    getEffectiveBackgroundBlurStyle() {
        if (this.getEffectiveSystemBackgroundMaterial()) {
            return BlurStyle.NONE;
        }
        return this.advancedToolBarModifier?.styleConfigsValue?.backgroundBlurStyle ?? BlurStyle.NONE;
    }

    getEffectiveSystemBackgroundMaterial() {
        const userMaterial = this.advancedToolBarModifier?.styleConfigsValue?.systemBackgroundMaterial;
        if (userMaterial && !(userMaterial instanceof uiMaterial.ImmersiveMaterial)) {
            return undefined;
        }
        if (userMaterial) {
            return userMaterial;
        }
        const stylePreset = this.advancedToolBarModifier?.styleConfigsValue?.systemMaterialStyle;
        if (stylePreset === ToolBarV2MaterialStyle.DEFAULT) {
            return new uiMaterial.ImmersiveMaterial({
                style: uiMaterial.ImmersiveStyle.THIN,
                interactive: true,
                lightEffect: { color: undefined },
            });
        }
        return undefined;
    }

    resolveItemMaterial() {
        return this.shouldUseEffectComponent() ? this.getECSubMaterial() : this.getEffectiveSystemBackgroundMaterial();
    }

    resolveGroupMaterial() {
        return this.shouldUseEffectComponent() ? this.getECSubMaterial() : this.getEffectiveSystemBackgroundMaterial();
    }

    shouldUseEffectComponent() {
        if (this.advEffectComponentDecided) {
            return this.advEffectComponentEnabled;
        }
        return enableEffectComponent(this.getEffectiveSystemBackgroundMaterial());
    }

    decideAdvEffectComponent() {
        if (this.advEffectComponentDecided) {
            return;
        }
        this.advEffectComponentDecided = true;
        let groupCount = this.advEntries.length;
        this.advEffectComponentEnabled =
            groupCount > 1 && enableEffectComponent(this.getEffectiveSystemBackgroundMaterial());
    }

    getECMaterial() {
        return createECMaterial(this.getEffectiveSystemBackgroundMaterial());
    }

    getECSubMaterial() {
        return createSubECMaterial(this.getEffectiveSystemBackgroundMaterial());
    }

    getEffectiveItemHoverBg(item) {
        return {
            'id': 125829168,
            'type': 10001,
            params: ['sys.color.ohos_id_color_hover'],
            'bundleName': '__harDefaultBundleName__',
            'moduleName': '__harDefaultModuleName__'
        };
    }

    getEffectiveItemIconColor(item) {
        if (item.isActivated()) {
            const useOnPrimary = this.isItemOnlyIcon(item) && this.hasActivatedBg(item);
            const defaultColor = useOnPrimary ? this.theme.iconOnPrimaryColor : this.theme.iconActivePrimaryColor;
            const icon = item.icon;
            if (icon instanceof ToolBarV2SymbolGlyph) {
                return defaultColor;
            }
            return icon?.activatedColor?.color ??
                icon?.color?.color ??
                defaultColor;
        }
        const icon = item.icon;
        if (icon instanceof ToolBarV2SymbolGlyph) {
            return this.theme.iconPrimaryColor;
        }
        return icon?.color?.color ?? this.theme.iconPrimaryColor;
    }

    getEffectiveItemTextColor(item) {
        if (item.isActivated()) {
            return item.content?.activatedColor?.color ?? this.theme.fontActivatedPrimaryColor;
        }
        return item.content?.color?.color ?? this.theme.fontSecondaryColor;
    }

    getEffectiveItemFontSize() {
        const raw = this.advancedToolBarModifier?.styleConfigsValue?.fontSize;
        if (raw) {
            return raw.value;
        }
        return {
            'id': 125829687,
            'type': 10002,
            params: ['sys.float.ohos_id_text_size_caption'],
            'bundleName': '__harDefaultBundleName__',
            'moduleName': '__harDefaultModuleName__'
        };
    }

    getEffectiveTitleFontSize() {
        const raw = this.advTitleConfigs?.style?.fontSize;
        if (raw) {
            return Util.lengthMetricsToVp(raw);
        }
        return DEFAULT_TITLE_FONT_SIZE;
    }

    getEffectiveTitleFontWeight() {
        return this.advTitleConfigs?.style?.fontWeight ?? DEFAULT_TITLE_FONT_WEIGHT;
    }

    getEffectiveSubtitleFontSize() {
        const raw = this.advTitleConfigs?.subTitleStyle?.fontSize;
        if (raw) {
            return Util.lengthMetricsToVp(raw);
        }
        return DEFAULT_SUBTITLE_FONT_SIZE;
    }

    getEffectiveSubtitleFontWeight() {
        return this.advTitleConfigs?.subTitleStyle?.fontWeight ?? DEFAULT_SUBTITLE_FONT_WEIGHT;
    }

    getEffectiveTitleMinLength() {
        const raw = this.advTitleConfigs?.style?.minLength;
        if (raw) {
            return Util.lengthMetricsToVp(raw);
        }
        return DEFAULT_TITLE_MIN_LENGTH;
    }

    getEffectiveStyleStateEffect() {
        return this.advancedToolBarModifier?.styleConfigsValue?.stateEffect ?? DEFAULT_STYLE_STATE_EFFECT;
    }

    getEffectiveGroupPadding(group) {
        const p = group?.style?.padding;
        const sp = this.advancedToolBarModifier?.styleConfigsValue?.padding;
        const mainStart = p?.mainAxisStart ? Util.lengthMetricsToVp(p.mainAxisStart)
            : (sp?.mainAxisStart ? Util.lengthMetricsToVp(sp.mainAxisStart) : GROUP_MAIN_AXIS_PADDING);
        const mainEnd = p?.mainAxisEnd ? Util.lengthMetricsToVp(p.mainAxisEnd)
            : (sp?.mainAxisEnd ? Util.lengthMetricsToVp(sp.mainAxisEnd) : GROUP_MAIN_AXIS_PADDING);
        const result = {};
        if (this.isVertical()) {
            result.top = mainStart;
            result.bottom = mainEnd;
            result.left = 0;
            result.right = 0;
        } else {
            result.left = mainStart;
            result.right = mainEnd;
            result.top = 0;
            result.bottom = 0;
        }
        return result;
    }

    getEffectiveItemPressedBg(item) {
        if (this.isBuoyMode()) {
            return Color.Transparent;
        }
        if (this.getEffectiveItemState(item) === ToolBarV2ItemState.DISABLE) {
            return Color.Transparent;
        }
        const groupEffect = this.getGroupStateEffectByItem(item);
        const stateEffect = groupEffect ?? this.getEffectiveStyleStateEffect();
        if (!stateEffect) {
            return Color.Transparent;
        }
        if (this.getEffectiveSystemBackgroundMaterial() &&
            uiMaterial.getGlobalMaterialLevel() !== uiMaterial.MaterialLevel.SMOOTH) {
            return Color.Transparent;
        }
        return {
            'id': 125829165,
            'type': 10001,
            params: ['sys.color.ohos_id_color_click_effect'],
            'bundleName': '__harDefaultBundleName__',
            'moduleName': '__harDefaultModuleName__'
        };
    }

    getGroupStateEffectByItem(item) {
        for (let i = 0; i < this.advEntries.length; i++) {
            const entry = this.advEntries[i];
            if (this.isToolBarItemGroup(entry)) {
                const group = entry;
                for (let j = 0; j < group.items.length; j++) {
                    if (group.items[j] === item) {
                        return group.style?.stateEffect;
                    }
                }
            }
        }
        return undefined;
    }

    hasActivatedBg(item) {
        if (!item.activatedBackgroundColor) {
            return false;
        }
        const c = item.activatedBackgroundColor;
        return c.alpha !== 0 || c.red !== 0 || c.green !== 0 || c.blue !== 0;
    }

    getDefaultItemBg() {
        if (this.getEffectiveSystemBackgroundMaterial()) {
            return Color.Transparent;
        }
        const style = this.advancedToolBarModifier?.styleConfigsValue;
        if (style?.backgroundColor) {
            return style.backgroundColor.color;
        }
        return {
            'id': 125831004,
            'type': 10001,
            params: ['sys.color.comp_background_primary'],
            'bundleName': '__harDefaultBundleName__',
            'moduleName': '__harDefaultModuleName__'
        };
    }

    getEffectiveItemActivatedBg(item) {
        if (item.isActivated() && this.isItemOnlyIcon(item) && this.hasActivatedBg(item)) {
            return item.activatedBackgroundColor.color;
        }
        return Color.Transparent;
    }

    getEffectiveItemState(item) {
        const s = item.state;
        if (s === ToolBarV2ItemState.ENABLE || s === ToolBarV2ItemState.DISABLE || s === ToolBarV2ItemState.ACTIVATE) {
            return s;
        }
        return ToolBarV2ItemState.ENABLE;
    }

    advClickEventAction(item) {
        if (this.getEffectiveItemState(item) === ToolBarV2ItemState.DISABLE) {
            return;
        }
        const flatIndex = this.computeFlatIndex(item);
        item.action && item.action(flatIndex);
    }

    getEffectiveItemDisplayBg(item) {
        if (this.getEffectiveItemState(item) === ToolBarV2ItemState.DISABLE) {
            return Color.Transparent;
        }
        if (this.advHoveredItems.has(item)) {
            return this.getEffectiveItemHoverBg(item);
        }
        return Color.Transparent;
    }

    getEffectiveItemInnerDisplayBg(item) {
        return this.getEffectiveItemActivatedBg(item);
    }

    setItemHovered(item, isHover) {
        if (this.getEffectiveItemState(item) === ToolBarV2ItemState.DISABLE) {
            return;
        }
        if (isHover) {
            const next = new Set(this.advHoveredItems);
            next.add(item);
            this.advHoveredItems = next;
        } else {
            const next = new Set(this.advHoveredItems);
            next.delete(item);
            this.advHoveredItems = next;
        }
    }

    getEffectivePadding() {
        const p = this.advancedToolBarModifier?.styleConfigsValue?.padding;
        const mainStart = p?.mainAxisStart ? Util.lengthMetricsToVp(p.mainAxisStart) : DEFAULT_MAIN_AXIS_PADDING;
        const mainEnd = p?.mainAxisEnd ? Util.lengthMetricsToVp(p.mainAxisEnd) : DEFAULT_MAIN_AXIS_PADDING;
        const result = {};
        if (this.isVertical()) {
            result.top = mainStart;
            result.bottom = mainEnd;
            result.left = 0;
            result.right = 0;
        } else {
            result.left = mainStart;
            result.right = mainEnd;
            result.top = 0;
            result.bottom = 0;
        }
        return result;
    }

    isItemWithIconAndText(item) {
        if (!item) {
            return false;
        }
        if (item.builder) {
            return false;
        }
        if (item.titleConfigs) {
            return false;
        }
        return !!item.icon && !!item.content && !!item.content.text && item.isShowText !== false;
    }

    clampMainAxis(raw, item) {
        if (this.isItemWithIconAndText(item)) {
            return Math.max(DEFAULT_ITEM_MAIN_AXIS, Math.min(MAX_ITEM_MAIN_AXIS, raw));
        }
        return raw;
    }

    clampCrossAxis(raw) {
        const max = Util.lengthMetricsToVp(this.getEffectiveCrossAxisLength());
        return Math.min(max, Math.max(0, raw));
    }

    getEffectiveItemWidth(item) {
        const styleItemSize = this.advancedToolBarModifier?.styleConfigsValue?.itemSize;
        const effectiveSize = item?.itemSize ?? styleItemSize;
        if (effectiveSize) {
            if (this.isVertical()) {
                return LengthMetrics.vp(this.clampCrossAxis(Math.max(0, effectiveSize.height)));
            }
            return LengthMetrics.vp(this.clampMainAxis(Math.max(0, effectiveSize.width), item));
        }
        if (this.isVertical()) {
            return LengthMetrics.vp(DEFAULT_ITEM_CROSS_AXIS);
        }
        return LengthMetrics.vp(DEFAULT_ITEM_MAIN_AXIS);
    }

    isItemOnlyIcon(item) {
        return !!item?.icon && (!item.content || !item.content.text || item.isShowText === false);
    }

    getEffectiveItemHeight(item) {
        const styleItemSize = this.advancedToolBarModifier?.styleConfigsValue?.itemSize;
        const effectiveSize = item?.itemSize ?? styleItemSize;
        if (effectiveSize) {
            if (this.isVertical()) {
                return LengthMetrics.vp(this.clampMainAxis(Math.max(0, effectiveSize.width), item));
            }
            return LengthMetrics.vp(this.clampCrossAxis(Math.max(0, effectiveSize.height)));
        }
        if (this.isVertical()) {
            return LengthMetrics.vp(DEFAULT_ITEM_MAIN_AXIS);
        }
        return LengthMetrics.vp(DEFAULT_ITEM_CROSS_AXIS);
    }

    getItemsByPlacement(placement) {
        const result = [];
        for (let i = 0; i < this.advEntries.length; i++) {
            const entry = this.advEntries[i];
            const entryPlacement = ToolBarParamUtils.getEffectivePlacement(entry.placement);
            if (entryPlacement === placement) {
                result.push(entry);
            }
        }
        return result;
    }

    getEntryKey(item, index) {
        if (this.isToolBarItemGroup(item)) {
            const group = item;
            return `group_${index}_${group.items.length}`;
        }
        const advItem = item;
        return `item_${index}_${advItem.id ?? ''}`;
    }

    getGroupItemKey(item, index) {
        return item.id ?? `group_item_${index}`;
    }

    normalizeDisplayPriority(item) {
        const raw = item.displayPriority;
        if (raw === undefined || raw === null) {
            return DISPLAY_PRIORITY_DEFAULT;
        }
        if (typeof raw !== 'number' || !Number.isFinite(raw) || raw < DISPLAY_PRIORITY_MIN) {
            return DISPLAY_PRIORITY_DEFAULT;
        }
        return raw;
    }

    collectAdvPriorityEntries() {
        const entries = [];
        for (let i = 0; i < this.toolBarList.length; i++) {
            const item = this.castToolBarV2ItemAsAdvanced(this.toolBarList[i]);
            if (item.titleConfigs !== undefined || item.isShowOverflowMenu === true) {
                continue;
            }
            entries.push({ item: item, index: i, priority: this.normalizeDisplayPriority(item) });
        }
        return entries;
    }

    getAdvFoldOrder(entries) {
        const forcedHidden = [];
        const foldables = [];
        for (let i = 0; i < entries.length; i++) {
            if (entries[i].priority <= DISPLAY_PRIORITY_MIN) {
                forcedHidden.push(entries[i]);
            } else {
                foldables.push(entries[i]);
            }
        }
        foldables.sort((a, b) => {
            if (a.priority !== b.priority) {
                return a.priority - b.priority;
            }
            return b.index - a.index;
        });
        return forcedHidden.concat(foldables);
    }

    isAdvOverflowTrigger(item) {
        return item.isShowOverflowMenu === true;
    }

    isAdvOverflowTriggerActive(item) {
        return this.isAdvOverflowTrigger(item);
    }

    isAdvOverflowNeeded(hidden) {
        for (const item of hidden) {
            if (item.builder === undefined) {
                return true;
            }
        }
        return false;
    }

    hasAdvOverflowItems() {
        for (let i = 0; i < this.advHiddenItems.length; i++) {
            if (this.advHiddenItems[i].builder === undefined) {
                return true;
            }
        }
        return false;
    }

    remapAdvHiddenItems(previous) {
        if (previous.length === 0) {
            return [];
        }
        const keys = [];
        for (let i = 0; i < previous.length; i++) {
            const key = this.getAdvItemCacheKey(previous[i]);
            if (key !== '') {
                keys.push(key);
            }
        }
        if (keys.length === 0) {
            return [];
        }
        const remapped = [];
        for (let i = 0; i < this.advEntries.length; i++) {
            const entry = this.advEntries[i];
            if (this.isToolBarItemGroup(entry)) {
                const group = entry;
                for (let j = 0; j < group.items.length; j++) {
                    const child = group.items[j];
                    const key = this.getAdvItemCacheKey(child);
                    if (key !== '' && keys.includes(key)) {
                        remapped.push(child);
                    }
                }
            } else {
                const item = entry;
                const key = this.getAdvItemCacheKey(item);
                if (key !== '' && keys.includes(key)) {
                    remapped.push(item);
                }
            }
        }
        return remapped;
    }

    isAdvEntryVisible(entry) {
        if (this.shouldRenderAdvAreaResizeEntry(entry)) {
            return true;
        }
        if (this.isToolBarItemGroup(entry)) {
            return this.hasVisibleGroupChild(entry);
        }
        return this.shouldRenderAdvItem(entry);
    }

    getAdvItemVisibleKey(entry) {
        const exiting = this.advExitingEntries.has(entry) ||
            (this.isToolBarItemGroup(entry) && this.hasExitingGroupChild(entry));
        return (this.isAdvEntryVisible(entry) || exiting) ? '1' : '0';
    }

    isAdvEntryInBuoyLayout(entry) {
        if (this.isToolBarItemGroup(entry)) {
            const group = entry;
            return this.isBuoyGroup(group) || this.hasVisibleGroupChild(group);
        }
        return this.shouldRenderAdvItem(entry);
    }

    shouldRenderAdvItem(item) {
        if (this.isAdvOverflowTriggerActive(item) &&
            (!this.hasAdvOverflowItems() || !this.shouldRenderAdvOverflowButtonItem(item))) {
            return false;
        }
        return !this.isAdvItemHidden(item);
    }

    shouldRenderAdvOverflowButtonItem(item) {
        const budget = this.getConstrainedAdvMainAxisLength();
        if (budget <= 0) {
            return true;
        }
        let triggerZone = ToolBarParamUtils.getEffectivePlacement(item.placement);
        for (let i = 0; i < this.advEntries.length; i++) {
            const entry = this.advEntries[i];
            if (this.isToolBarItemGroup(entry) && entry.items.includes(item)) {
                triggerZone = ToolBarParamUtils.getEffectivePlacement(entry.placement);
                break;
            }
        }
        const metrics = this.getRenderMetrics();
        const zoneWidth = triggerZone === ToolBarV2ItemPlacement.LEADING ? metrics.leading :
            (triggerZone === ToolBarV2ItemPlacement.TRAILING ? metrics.trailing : metrics.main);
        const margin = this.getAdvZoneMargin(triggerZone);
        const zoneStart = this.isVertical() ? margin.top : margin.start;
        const zoneStartVp = zoneStart === undefined ? 0 : Util.lengthMetricsToVp(zoneStart);
        return budget - zoneStartVp >= zoneWidth - ADV_FIT_EPSILON;
    }

    isAdvItemHidden(item) {
        if (this.advHiddenItems.includes(item)) {
            return true;
        }
        const key = this.getAdvItemCacheKey(item);
        if (key === '') {
            return false;
        }
        for (let i = 0; i < this.advHiddenItems.length; i++) {
            if (this.getAdvItemCacheKey(this.advHiddenItems[i]) === key) {
                return true;
            }
        }
        return false;
    }

    shouldRenderAdvSeparator(group, index, hidden) {
        const items = group.items;
        if (index < 0 || index >= items.length) {
            return false;
        }
        if (items[index].isShowSeparator !== true) {
            return false;
        }
        if (hidden === undefined) {
            for (let i = index + 1; i < items.length; i++) {
                if (this.shouldRenderAdvItem(items[i])) {
                    return true;
                }
            }
        } else {
            for (let i = index + 1; i < items.length; i++) {
                const child = items[i];
                if (!hidden.has(child) && !(this.isAdvOverflowTrigger(child) && !this.isAdvOverflowNeeded(hidden))) {
                    return true;
                }
            }
        }
        return false;
    }

    hasVisibleGroupChild(group) {
        for (let i = 0; i < group.items.length; i++) {
            if (this.shouldRenderAdvItem(group.items[i])) {
                return true;
            }
        }
        return false;
    }

    hasAdvTitle() {
        return !this.isVertical() && this.advTitleConfigs !== undefined &&
            this.hasAdvTitleContent() && !this.advTitleGone &&
            (this.bridge?.isTopVertical ?? true);
    }

    hasAdvSubtitle() {
        return this.hasAdvSubtitleContent();
    }

    getEffectiveTitlePlacement() {
        return ToolBarParamUtils.getEffectivePlacement(this.advTitleConfigs?.placement, ToolBarV2ItemPlacement.LEADING);
    }

    getAdvTitleMaxWidth() {
        if (this.advTitleRenderWidth <= 0) {
            return undefined;
        }
        return this.advTitleRenderWidth;
    }

    getAdvTitleConstraintSize() {
        const size = { minWidth: this.getEffectiveTitleMinLength() };
        const maxWidth = this.getAdvTitleMaxWidth();
        if (maxWidth !== undefined) {
            size.maxWidth = maxWidth;
        }
        return size;
    }

    getAdvSubtitleConstraintSize() {
        const size = {};
        const maxWidth = this.getAdvTitleMaxWidth();
        if (maxWidth !== undefined) {
            size.maxWidth = maxWidth;
        }
        return size;
    }

    measureAdvTitleNaturalWidth() {
        const configs = this.advTitleConfigs;
        if (configs === undefined) {
            return 0;
        }
        const measure = this.getUIContext().getMeasureUtils();
        let widthVp = 0;
        const content = configs.content;
        if (typeof content === 'string' && content.length > 0) {
            const size = measure.measureTextSize({
                textContent: content,
                fontSize: this.getEffectiveTitleFontSize(),
                fontWeight: this.getEffectiveTitleFontWeight()
            });
            if (size !== undefined) {
                widthVp = Math.max(widthVp, this.getUIContext().px2vp(Number(size.width)));
            }
        }
        const subtitle = configs.subTitleContent;
        if (typeof subtitle === 'string' && subtitle.length > 0) {
            const size = measure.measureTextSize({
                textContent: subtitle,
                fontSize: this.getEffectiveSubtitleFontSize(),
                fontWeight: this.getEffectiveSubtitleFontWeight()
            });
            if (size !== undefined) {
                widthVp = Math.max(widthVp, this.getUIContext().px2vp(Number(size.width)));
            }
        }
        return widthVp;
    }

    getAdvItemMainSize(item) {
        return Util.lengthMetricsToVp(
            this.isVertical() ? this.getEffectiveItemHeight(item) : this.getEffectiveItemWidth(item));
    }

    getAdvItemWrapperPadding() {
        const padding = this.getEffectivePadding();
        if (this.isVertical()) {
            return this.paddingEdgeVp(padding.top) +
                this.paddingEdgeVp(padding.bottom);
        }
        return this.paddingEdgeVp(padding.left) + this.paddingEdgeVp(padding.right);
    }

    getAdvGroupWrapperPadding(group) {
        const padding = this.getEffectiveGroupPadding(group);
        if (this.isVertical()) {
            return this.paddingEdgeVp(padding.top) + this.paddingEdgeVp(padding.bottom);
        }
        return this.paddingEdgeVp(padding.left) + this.paddingEdgeVp(padding.right);
    }

    computeAdvSingleUnitWidth(item) {
        return this.getAdvItemMainSize(item) + this.getAdvItemWrapperPadding();
    }

    computeAdvGroupUnitWidth(group, hidden) {
        return this.computeAdvGroupNaturalWidth(group, hidden);
    }

    computeAdvGroupNaturalWidth(group, hidden) {
        let childCount = 0;
        let separatorCount = 0;
        let width = 0;
        for (let i = 0; i < group.items.length; i++) {
            const child = group.items[i];
            if (hidden.has(child)) {
                continue;
            }
            if (this.isAdvOverflowTrigger(child) && !this.isAdvOverflowNeeded(hidden)) {
                continue;
            }
            width += this.getAdvItemMainSize(child);
            childCount++;
            if (this.shouldRenderAdvSeparator(group, i, hidden)) {
                separatorCount++;
            }
        }
        if (childCount === 0) {
            return 0;
        }
        const space = this.getEffectiveGroupSpace(group);
        width += separatorCount * (GROUP_DIVIDER_THICKNESS + space);
        width += space * (childCount - 1);
        width += this.getAdvGroupWrapperPadding(group);
        const border = group.style?.borderWidth ?? this.advancedToolBarModifier?.styleConfigsValue?.borderWidth;
        if (border !== undefined) {
            width += Math.max(0, Util.lengthMetricsToVp(border)) * 2;
        }
        return width;
    }

    sumAdvUnitWidth(units, spacing) {
        if (units.length === 0) {
            return 0;
        }
        let total = 0;
        for (let i = 0; i < units.length; i++) {
            total += units[i];
        }
        return total + spacing * (units.length - 1);
    }

    computeAdvZoneWidths(hidden, titleTextWidth) {
        const spacing = Util.lengthMetricsToVp(this.getEffectiveSpacing());
        const titlePlacement = this.getEffectiveTitlePlacement();
        const overflowVisible = this.isAdvOverflowNeeded(hidden);
        const leadingUnits = [];
        const mainUnits = [];
        const trailingUnits = [];
        if (this.hasAdvTitle()) {
            const titleUnit = titleTextWidth + 2 * ITEM_PADDING;
            if (titlePlacement === ToolBarV2ItemPlacement.TRAILING) {
                trailingUnits.push(titleUnit);
            } else if (titlePlacement === ToolBarV2ItemPlacement.MAIN) {
                mainUnits.push(titleUnit);
            } else {
                leadingUnits.push(titleUnit);
            }
        }
        for (let i = 0; i < this.advEntries.length; i++) {
            const entry = this.advEntries[i];
            const placement = ToolBarParamUtils.getEffectivePlacement(entry.placement);
            let unitWidth = 0;
            if (this.isToolBarItemGroup(entry)) {
                unitWidth = this.computeAdvGroupUnitWidth(entry, hidden);
            } else {
                const item = entry;
                if (hidden.has(item)) {
                    unitWidth = 0;
                } else if (this.isAdvOverflowTrigger(item)) {
                    unitWidth = overflowVisible ? this.computeAdvSingleUnitWidth(item) : 0;
                } else {
                    unitWidth = this.computeAdvSingleUnitWidth(item);
                }
            }
            if (unitWidth <= 0) {
                continue;
            }
            if (placement === ToolBarV2ItemPlacement.LEADING) {
                leadingUnits.push(unitWidth);
            } else if (placement === ToolBarV2ItemPlacement.TRAILING) {
                trailingUnits.push(unitWidth);
            } else {
                mainUnits.push(unitWidth);
            }
        }
        const leadingContent = leadingUnits.length === 0 ? 0 : this.sumAdvUnitWidth(leadingUnits, spacing);
        const mainContent = mainUnits.length === 0 ? 0 : this.sumAdvUnitWidth(mainUnits, spacing);
        const trailingContent = trailingUnits.length === 0 ? 0 : this.sumAdvUnitWidth(trailingUnits, spacing);
        const leadingApplied =
            this.applyAdvAreaManualWidth(ToolBarV2ItemPlacement.LEADING, leadingContent, hidden, titleTextWidth);
        const mainApplied =
            this.applyAdvAreaManualWidth(ToolBarV2ItemPlacement.MAIN, mainContent, hidden, titleTextWidth);
        const trailingApplied =
            this.applyAdvAreaManualWidth(ToolBarV2ItemPlacement.TRAILING, trailingContent, hidden, titleTextWidth);
        const metrics = {
            leading: leadingApplied > 0 ? leadingApplied : 0,
            main: mainApplied > 0 ? mainApplied : 0,
            trailing: trailingApplied > 0 ? trailingApplied : 0,
            titleTextWidth: titleTextWidth,
        };
        return metrics;
    }

    applyAdvAreaManualWidth(placement, naturalWidth, hidden, titleTextWidth) {
        const manual = this.getEffectiveManualSize(placement);
        if (manual === undefined) {
            return naturalWidth;
        }
        if (naturalWidth <= 0) {
            return 0;
        }
        const effective = this.advAreaResizePlacement === placement ? manual : Math.min(manual, naturalWidth);
        if (effective <= 0) {
            return 0;
        }
        return effective;
    }

    computeAdvGapCount(metrics) {
        let count = 0;
        if (metrics.leading > 0) {
            count++;
        }
        if (metrics.main > 0) {
            count++;
        }
        if (metrics.trailing > 0) {
            count++;
        }
        return count > 0 ? count - 1 : 0;
    }

    computeAdvIsFeasible(metrics, budget) {
        const total = metrics.leading + metrics.main + metrics.trailing +
            this.computeAdvGapCount(metrics) * DEFAULT_ZONE_GAP;
        return total <= budget + ADV_FIT_EPSILON;
    }

    computeAdvMainOffset(metrics, budget) {
        if (metrics.main <= 0) {
            return 0;
        }
        const centered = (budget - metrics.main) / 2;
        let lower = 0;
        let upper = budget - metrics.main;
        if (metrics.leading > 0) {
            lower = metrics.leading + DEFAULT_ZONE_GAP;
        }
        if (metrics.trailing > 0) {
            upper = budget - metrics.trailing - DEFAULT_ZONE_GAP - metrics.main;
        }
        if (lower > upper) {
            return Math.max(0, lower);
        }
        return Math.min(Math.max(centered, lower), upper);
    }

    isAdvMainOffsetClamped(metrics, budget, offset) {
        if (metrics.main <= 0) {
            return false;
        }
        return Math.abs(offset - (budget - metrics.main) / 2) > ADV_FIT_EPSILON;
    }

    isAdvHiddenItemsEqual(a, b) {
        if (a.length !== b.length) {
            return false;
        }
        for (let i = 0; i < a.length; i++) {
            if (a[i] !== b[i]) {
                return false;
            }
        }
        return true;
    }

    getAdvItemCacheKey(item) {
        if (item.id !== undefined && item.id !== null) {
            return `id:${item.id}`;
        }
        const text = item.content?.text;
        if (typeof text === 'string') {
            return `t:${text}`;
        }
        return '';
    }

    getAdvCacheFingerprint() {
        if (this.toolBarList.length === 0) {
            return '';
        }
        const first = this.castToolBarV2ItemAsAdvanced(this.toolBarList[0]);
        const last = this.castToolBarV2ItemAsAdvanced(this.toolBarList[this.toolBarList.length - 1]);
        return `${this.toolBarList.length}|${this.getAdvItemCacheKey(first)}|${this.getAdvItemCacheKey(last)}`;
    }

    seedAdvVisibilityFromCache() {
        if (this.advSeedApplied) {
            return;
        }
        this.advSeedApplied = true;
        const fp = this.getAdvCacheFingerprint();
        if (fp === '') {
            return;
        }
        const cached = advVisibilityCache.get(fp);
        if (cached === undefined) {
            return;
        }
        if (cached.budget > 0) {
            this.advMainAxisSize = cached.budget;
            this.advBudgetSeeded = true;
        }
        const seedKeys = cached.everHiddenKeys.length > 0 ? cached.everHiddenKeys : cached.hiddenKeys;
        if (seedKeys.length === 0) {
            return;
        }
        const seeded = [];
        for (let i = 0; i < this.toolBarList.length; i++) {
            const item = this.castToolBarV2ItemAsAdvanced(this.toolBarList[i]);
            if (seedKeys.includes(this.getAdvItemCacheKey(item))) {
                seeded.push(item);
            }
        }
        if (seeded.length > 0) {
            this.advHiddenItems = seeded;
        }
    }

    storeAdvVisibilityCache(hiddenItems, budget) {
        const fp = this.getAdvCacheFingerprint();
        if (fp === '') {
            return;
        }
        const keys = [];
        for (let i = 0; i < hiddenItems.length; i++) {
            const key = this.getAdvItemCacheKey(hiddenItems[i]);
            if (key !== '') {
                keys.push(key);
            }
        }
        const previous = advVisibilityCache.get(fp);
        const ever = previous === undefined ? [] : previous.everHiddenKeys.slice();
        for (let i = 0; i < keys.length; i++) {
            if (!ever.includes(keys[i])) {
                ever.push(keys[i]);
            }
        }
        advVisibilityCache.set(fp, { hiddenKeys: keys, everHiddenKeys: ever, budget: budget });
    }

    scheduleAdvVisibilityRecompute() {
        if (this.advRecomputeScheduled || this.advRecomputeRetry >= 3) {
            return;
        }
        this.advRecomputeScheduled = true;
        setTimeout(() => {
            this.advRecomputeScheduled = false;
            this.advRecomputeRetry++;
            this.computeAdvVisibility();
            if (this.advRecomputeRetry >= 3) {
                this.advRecomputeRetry = 0;
            }
        }, 0);
    }

    applyAdvVisibilityState(hiddenItems, titleWidth, mainOffset, mainClamped, animateVisible = true,
        allowTransition = true) {
        const animate = animateVisible && this.advAreaResizePlacement === undefined;
        const commit = () => {
            let hiddenChanged = false;
            if (this.advMainClamped !== mainClamped) {
                this.advMainClamped = mainClamped;
            }
            if (!this.isAdvHiddenItemsEqual(this.advHiddenItems, hiddenItems)) {
                this.advHiddenItems = hiddenItems;
                hiddenChanged = true;
            }
            if (this.advTitleRenderWidth !== titleWidth) {
                this.advTitleRenderWidth = titleWidth;
            }
            if (this.advMainFlowOffset !== mainOffset) {
                this.advMainFlowOffset = mainOffset;
            }
            if (hiddenChanged) {
                this.advVisibilityRevision++;
            }
        };
        const previousHidden = this.advHiddenItems;
        const animateEnteringMargin = allowTransition && (animate || this.advAxisConfigAnimating) &&
            this.advAreaResizePlacement === undefined;
        if (!animate) {
            commit();
            this.updateAdvEnteringMargins(previousHidden, hiddenItems, animateEnteringMargin);
        } else {
            const uiContext = this.getUIContext();
            let addedExiting = false;
            uiContext.animateTo({
                curve: advLayoutCurve(),
                duration: ADV_LAYOUT_SPRING_DURATION,
            }, () => {
                commit();
                addedExiting = this.updateAdvEnteringMargins(previousHidden, hiddenItems, animateEnteringMargin);
            });
            if (addedExiting) {
                this.startAdvExitingFade(uiContext);
            }
        }
    }

    commitAdvVisibility(ordered, hidden, metrics, titleWidth, budget, animateVisible = true, forceFresh = false) {
        const finalHidden = [];
        for (let i = 0; i < ordered.length; i++) {
            if (hidden.has(ordered[i].item)) {
                finalHidden.push(ordered[i].item);
            }
        }
        const mainOffset = this.computeAdvMainOffset(metrics, budget);
        const mainClamped = this.isAdvMainOffsetClamped(metrics, budget, mainOffset);
        const budgetStable = !forceFresh && !this.advBudgetSeeded && this.advStableBudget === budget;
        const wasStable = this.advStableBudget >= 0;
        this.advStableBudget = budget;
        let effectiveHidden = finalHidden;
        if (!budgetStable && !forceFresh) {
            const previous = this.advHiddenItems;
            for (let i = 0; i < previous.length; i++) {
                if (!effectiveHidden.includes(previous[i])) {
                    effectiveHidden = effectiveHidden.concat([previous[i]]);
                }
            }
            if (wasStable) {
                this.scheduleAdvVisibilityRecompute();
            }
        }
        const allowTransition = this.advInitialSettled || this.advAxisConfigAnimating;
        this.applyAdvVisibilityState(effectiveHidden, titleWidth, mainOffset, mainClamped, animateVisible,
            allowTransition);
        if (budgetStable) {
            this.advInitialSettled = true;
        }
        this.storeAdvVisibilityCache(effectiveHidden, budget);
    }

    setAdvAreaManualSize(placement, size) {
        const next = new Map(this.advAreaManualMainSizes);
        next.set(placement, size);
        this.advAreaManualMainSizes = next;
    }

    getAdvTitleNaturalWidth() {
        if (!this.hasAdvTitle()) {
            return 0;
        }
        if (this.advTitleNaturalWidth <= 0) {
            this.advTitleNaturalWidth = this.measureAdvTitleNaturalWidth();
        }
        const minLength = this.getEffectiveTitleMinLength();
        if (this.advTitleNaturalWidth > 0) {
            return Math.max(minLength, this.advTitleNaturalWidth);
        }
        return Math.max(minLength, this.advTitleRenderWidth);
    }

    getAdvAreaItems(placement) {
        const result = [];
        const entries = this.getItemsByPlacement(placement);
        for (let i = 0; i < entries.length; i++) {
            const entry = entries[i];
            if (this.isToolBarItemGroup(entry)) {
                const group = entry;
                for (let j = 0; j < group.items.length; j++) {
                    result.push(group.items[j]);
                }
            } else {
                result.push(entry);
            }
        }
        return result;
    }

    computeAdvAreaNaturalWidth(placement, hidden, titleTextWidth, includeTitle = true) {
        const units = [];
        if (includeTitle && this.hasAdvTitle() && this.getEffectiveTitlePlacement() === placement) {
            units.push(titleTextWidth + 2 * ITEM_PADDING);
        }
        const entries = this.getItemsByPlacement(placement);
        const overflowVisible = this.isAdvOverflowNeeded(hidden);
        for (let i = 0; i < entries.length; i++) {
            const entry = entries[i];
            let unitWidth = 0;
            if (this.isToolBarItemGroup(entry)) {
                unitWidth = this.computeAdvGroupUnitWidth(entry, hidden);
            } else {
                const item = entry;
                if (hidden.has(item)) {
                    unitWidth = 0;
                } else if (this.isAdvOverflowTrigger(item)) {
                    unitWidth = overflowVisible ? this.computeAdvSingleUnitWidth(item) : 0;
                } else {
                    unitWidth = this.computeAdvSingleUnitWidth(item);
                }
            }
            if (unitWidth > 0) {
                units.push(unitWidth);
            }
        }
        if (units.length === 0) {
            return 0;
        }
        let total = 0;
        for (let i = 0; i < units.length; i++) {
            total += units[i];
        }
        total += Util.lengthMetricsToVp(this.getEffectiveSpacing()) * (units.length - 1);
        return total;
    }

    isAdvAreaResizable(placement) {
        const visibleWidth =
            this.computeAdvAreaNaturalWidth(placement, new Set(this.advHiddenItems), this.advTitleRenderWidth);
        if (visibleWidth <= 0) {
            return false;
        }
        const bounds = this.getAdvAreaResizeBounds(placement);
        return bounds[1] - bounds[0] > ADV_FIT_EPSILON;
    }

    getAdvAreaResizeMode(placement) {
        const configs = this.advancedToolBarModifier?.resizeConfigsValue;
        if (configs === undefined) {
            return ToolBarV2ResizeMode.NONE;
        }
        if (placement === ToolBarV2ItemPlacement.LEADING) {
            return ToolBarParamUtils.normalizeAdvAreaResizeMode(configs.leading);
        }
        if (placement === ToolBarV2ItemPlacement.TRAILING) {
            return ToolBarParamUtils.normalizeAdvAreaResizeMode(configs.trailing);
        }
        return ToolBarParamUtils.normalizeAdvAreaResizeMode(configs.main);
    }

    onAdvAreaResizeModeChange(placement, mode) {
        if (mode === ToolBarV2ResizeMode.NONE) {
            this.clearAdvAreaManualSize(placement);
        }
        this.advBudgetSeeded = false;
        this.computeAdvVisibility();
        this.bridge?.onGroupResizeEnd?.();
    }

    clearAdvAreaManualSize(placement) {
        if (this.advAreaManualMainSizes.has(placement)) {
            const next = new Map(this.advAreaManualMainSizes);
            next.delete(placement);
            this.advAreaManualMainSizes = next;
        }
        if (this.advAreaResizePlacement === placement) {
            this.advAreaResizePlacement = undefined;
            this.advAreaResizeLimitedByToolbar = false;
        }
    }

    isAdvAreaLayoutRtl() {
        return !this.isVertical() && this.layoutDirectionRtl;
    }

    shouldRenderAdvAreaResizeHandle(placement) {
        const mode = this.getAdvAreaResizeMode(placement);
        if (mode === ToolBarV2ResizeMode.NONE) {
            return false;
        }
        if (!this.isAdvAreaResizable(placement)) {
            return false;
        }
        return true;
    }

    isAdvAreaResizeHandleVisible(placement, rawIsStart) {
        const mode = this.getAdvAreaResizeMode(placement);
        if (mode === ToolBarV2ResizeMode.NONE) {
            return false;
        }
        if (this.bridge?.isFixedState) {
            return false;
        }
        const isStart = this.isAdvAreaLayoutRtl() ? !rawIsStart : rawIsStart;
        if (this.advAreaOverallAlign === ToolBarV2ItemPlacement.LEADING) {
            return !isStart;
        }
        if (this.advAreaOverallAlign === ToolBarV2ItemPlacement.TRAILING) {
            return isStart;
        }
        if (placement === ToolBarV2ItemPlacement.MAIN) {
            if (mode === ToolBarV2ResizeMode.START_PREFERRED) {
                return isStart;
            }
            if (mode === ToolBarV2ResizeMode.END_PREFERRED) {
                return !isStart;
            }
            return true;
        }
        if (placement === ToolBarV2ItemPlacement.LEADING && isStart) {
            return false;
        }
        if (placement === ToolBarV2ItemPlacement.TRAILING && !isStart) {
            return false;
        }
        return true;
    }

    syncResizeHandleRectsForAdvArea(placement, x, y, w, h) {
        const vertical = this.isVertical();
        const size = GROUP_RESIZE_HANDLE_SIZE;
        const sides = [true, false];
        for (let i = 0; i < sides.length; i++) {
            const isStart = sides[i];
            if (!this.isAdvAreaResizeHandleVisible(placement, isStart) || this.isBuoyMode() || w === 0 || h === 0) {
                this.bridge?.clearResizeHandleRect(placement, isStart);
                continue;
            }
            let rx = x;
            let ry = y;
            let rw = w;
            let rh = h;
            if (vertical) {
                rh = size;
                ry = (isStart ? y : y + h) - size / 2;
            } else {
                rw = size;
                rx = (isStart ? x : x + w) - size / 2;
            }
            this.bridge?.setResizeHandleRect(placement, isStart, rx, ry, rw, rh);
        }
    }

    getAdvAreaContentLength(placement) {
        if (!this.hasAdvAreaResizeManualSize(placement)) {
            return undefined;
        }
        const hidden = new Set(this.advHiddenItems);
        const width = this.getAdvAreaEffectiveMainSize(placement, hidden, this.advTitleRenderWidth);
        return `${width}vp`;
    }

    getAdvAreaEffectiveMainSize(placement, hidden, titleTextWidth) {
        const naturalWidth = this.computeAdvAreaNaturalWidth(placement, hidden, titleTextWidth);
        if (naturalWidth <= 0) {
            return 0;
        }
        const manual = this.getEffectiveManualSize(placement);
        if (manual === undefined) {
            return naturalWidth;
        }
        if (this.advAreaResizePlacement === placement) {
            return manual;
        }
        return Math.min(manual, naturalWidth);
    }

    getAdvAreaInnerJustifyContent(placement) {
        if (!this.hasAdvAreaResizeManualSize(placement)) {
            return FlexAlign.Start;
        }
        if (this.advAreaOverallAlign === ToolBarV2ItemPlacement.LEADING) {
            return FlexAlign.Start;
        }
        if (this.advAreaOverallAlign === ToolBarV2ItemPlacement.TRAILING) {
            return FlexAlign.End;
        }
        if (placement === ToolBarV2ItemPlacement.LEADING) {
            return FlexAlign.Start;
        }
        if (placement === ToolBarV2ItemPlacement.TRAILING) {
            return FlexAlign.End;
        }
        return FlexAlign.Center;
    }

    getAdvAreaFoldableEntries(placement) {
        const entries = [];
        const items = this.getAdvAreaItems(placement);
        for (let i = 0; i < items.length; i++) {
            const item = items[i];
            if (this.isAdvOverflowTrigger(item)) {
                continue;
            }
            const priority = this.normalizeDisplayPriority(item);
            if (priority <= DISPLAY_PRIORITY_MIN) {
                continue;
            }
            entries.push({ item: item, index: this.advItemOriginalIndex.get(item) ?? i, priority: priority });
        }
        entries.sort((a, b) => {
            if (a.priority !== b.priority) {
                return a.priority - b.priority;
            }
            return b.index - a.index;
        });
        return entries;
    }

    countAdvAreaFixedItems(placement) {
        let count = 0;
        const items = this.getAdvAreaItems(placement);
        for (let i = 0; i < items.length; i++) {
            const item = items[i];
            if (item.isShowOverflowMenu === true) {
                count++;
            }
        }
        if (this.hasAdvTitle() && this.getEffectiveTitlePlacement() === placement) {
            count++;
        }
        return count;
    }

    getAdvOtherZoneHidden(placement) {
        const own = new Set(this.getAdvAreaItems(placement));
        const result = new Set();
        for (let i = 0; i < this.advHiddenItems.length; i++) {
            const item = this.advHiddenItems[i];
            if (!own.has(item) || this.normalizeDisplayPriority(item) <= DISPLAY_PRIORITY_MIN) {
                result.add(item);
            }
        }
        return result;
    }

    getAdvAreaResizeBounds(placement) {
        const key = this.getAdvAreaResizeBoundsKey();
        if (key !== this.advAreaResizeBoundsKey) {
            this.advAreaResizeBoundsKey = key;
            this.advAreaResizeBoundsCache = new Map();
        }
        const cached = this.advAreaResizeBoundsCache.get(placement);
        if (cached !== undefined) {
            return cached;
        }
        const result = this.computeAdvAreaResizeBounds(placement);
        this.advAreaResizeBoundsCache.set(placement, result);
        return result;
    }

    getAdvAreaResizeBoundsKey() {
        const style = this.advancedToolBarModifier?.styleConfigsValue;
        const itemSize = style?.itemSize;
        return `${this.advEntriesRevision}_${this.advVisibilityRevision}_` +
            `${Math.round(this.getAdvTitleNaturalWidth())}_${Math.round(this.getEffectiveTitleMinLength())}_` +
            `${this.hasAdvTitle() ? this.getEffectiveTitlePlacement() : -1}_` +
            `${Math.round(itemSize?.width ?? 0)}_${Math.round(itemSize?.height ?? 0)}_` +
            `${Math.round(Util.lengthMetricsToVp(this.getEffectiveSpacing()))}_` +
            `${this.isVertical() ? 1 : 0}_${this.isBuoyMode() ? 1 : 0}`;
    }

    computeAdvAreaResizeBounds(placement) {
        const titleNatural = this.getAdvTitleNaturalWidth();
        const otherHidden = this.getAdvOtherZoneHidden(placement);
        const maxSize = this.computeAdvAreaNaturalWidth(placement, otherHidden, titleNatural);
        const foldables = this.getAdvAreaFoldableEntries(placement);
        const minTitle = this.hasAdvTitle() && this.getEffectiveTitlePlacement() === placement
            ? this.getEffectiveTitleMinLength() : 0;
        if (foldables.length === 0) {
            const minSize = this.computeAdvAreaNaturalWidth(placement, otherHidden, minTitle);
            return [Math.min(minSize, maxSize), maxSize];
        }
        const maxHide = this.countAdvAreaFixedItems(placement) > 0 ? foldables.length : foldables.length - 1;
        const hidden = new Set(otherHidden);
        for (let i = 0; i < maxHide; i++) {
            hidden.add(foldables[i].item);
        }
        const minSize = this.computeAdvAreaNaturalWidth(placement, hidden, minTitle);
        return [Math.min(minSize, maxSize), maxSize];
    }

    hasAdvAreaResizeManualSize(placement) {
        return this.advAreaManualMainSizes.get(placement) !== undefined;
    }

    getEffectiveManualSize(placement) {
        const manual = this.advAreaManualMainSizes.get(placement);
        if (manual === undefined) {
            return undefined;
        }
        const bounds = this.getAdvAreaResizeBounds(placement);
        return Math.min(Math.max(manual, bounds[0]), bounds[1]);
    }

    getAdvAreaManualTitleWidth(hidden) {
        if (!this.hasAdvTitle()) {
            return this.advTitleRenderWidth;
        }
        const placement = this.getEffectiveTitlePlacement();
        const manual = this.getEffectiveManualSize(placement);
        if (manual === undefined) {
            return this.advTitleRenderWidth;
        }
        const minLength = this.getEffectiveTitleMinLength();
        const naturalWidth = this.getAdvTitleNaturalWidth();
        const otherWidth = this.computeAdvAreaNaturalWidth(placement, hidden, 0, false);
        const gap = otherWidth > 0 ? Util.lengthMetricsToVp(this.getEffectiveSpacing()) : 0;
        const available = Math.max(0, manual - otherWidth - 2 * ITEM_PADDING - gap);
        return Math.max(minLength, Math.min(naturalWidth, available));
    }

    foldAdvAreaItemsByManualWidth(hidden, manualTitleWidth) {
        const placements = [
            ToolBarV2ItemPlacement.LEADING, ToolBarV2ItemPlacement.MAIN, ToolBarV2ItemPlacement.TRAILING
        ];
        const titlePlacement = this.getEffectiveTitlePlacement();
        for (let p = 0; p < placements.length; p++) {
            const placement = placements[p];
            const manual = this.getEffectiveManualSize(placement);
            if (manual === undefined) {
                continue;
            }
            const titleWidth = placement === titlePlacement ? manualTitleWidth : this.advTitleRenderWidth;
            if (placement === titlePlacement) {
                const itemWidth = this.computeAdvAreaNaturalWidth(placement, hidden, 0, false);
                const minTitleWidth = this.getEffectiveTitleMinLength() + 2 * ITEM_PADDING;
                if (manual >= itemWidth + minTitleWidth +
                    (itemWidth > 0 ? Util.lengthMetricsToVp(this.getEffectiveSpacing()) : 0) - ADV_FIT_EPSILON) {
                    continue;
                }
            }
            const foldables = this.getAdvAreaFoldableEntries(placement);
            const maxHide = this.countAdvAreaFixedItems(placement) > 0 ? foldables.length : foldables.length - 1;
            let cursor = 0;
            let contentWidth = this.computeAdvAreaNaturalWidth(placement, hidden, titleWidth);
            while (contentWidth > manual + ADV_FIT_EPSILON && cursor < foldables.length && cursor < maxHide) {
                hidden.add(foldables[cursor].item);
                cursor++;
                contentWidth = this.computeAdvAreaNaturalWidth(placement, hidden, titleWidth);
            }
        }
    }

    getAdvAreaResizeMaxSize(placement) {
        const bounds = this.getAdvAreaResizeBounds(placement);
        const budget = this.getConstrainedAdvMainAxisLength();
        if (budget <= 0) {
            return bounds[1];
        }
        const hidden = new Set(this.advHiddenItems);
        const metrics = this.computeAdvZoneWidths(hidden, this.advTitleRenderWidth);
        const areaUnit = placement === ToolBarV2ItemPlacement.LEADING ? metrics.leading :
            (placement === ToolBarV2ItemPlacement.TRAILING ? metrics.trailing : metrics.main);
        const total = metrics.leading + metrics.main + metrics.trailing +
            this.computeAdvGapCount(metrics) * DEFAULT_ZONE_GAP;
        const otherWidth = Math.max(0, total - areaUnit);
        const available = budget - otherWidth;
        return Math.max(bounds[0], Math.min(bounds[1], available));
    }

    startAdvAreaResize(placement, isStart) {
        this.advAreaResizePlacement = placement;
        this.advAreaResizeIsStart = isStart;
        const hidden = new Set(this.advHiddenItems);
        this.advAreaResizeStartSize = this.getEffectiveManualSize(placement) ??
            this.computeAdvAreaNaturalWidth(placement, hidden, this.advTitleRenderWidth);
        this.advAreaResizeLimitedByToolbar = false;
    }

    updateAdvAreaResize(placement, isStart, offsetX, offsetY) {
        if (this.advAreaResizePlacement !== placement) {
            return;
        }
        const delta = this.isVertical() ? offsetY : offsetX;
        const rawSize = this.advAreaResizeStartSize + (isStart ? -delta : delta);
        const bounds = this.getAdvAreaResizeBounds(placement);
        const maxSize = this.getAdvAreaResizeMaxSize(placement);
        const limitedByToolbar = rawSize > maxSize && maxSize < bounds[1] - ADV_FIT_EPSILON;
        const target = Math.min(Math.max(rawSize, bounds[0]), maxSize);
        this.advAreaResizeLimitedByToolbar = limitedByToolbar;
        this.setAdvAreaManualSize(placement, target);
        this.computeAdvVisibility();
    }

    endAdvAreaResize() {
        const placement = this.advAreaResizePlacement;
        if (placement === undefined) {
            return;
        }
        this.getUIContext().animateTo({
            curve: advLayoutCurve(),
            duration: ADV_LAYOUT_SPRING_DURATION,
        }, () => {
            this.snapAdvAreaWidthOnResizeEnd(placement);
            this.advAreaResizePlacement = undefined;
            this.advAreaResizeLimitedByToolbar = false;
            this.bridge?.onGroupResizeEnd?.();
        });
    }

    snapAdvAreaWidthOnResizeEnd(placement) {
        const manual = this.getEffectiveManualSize(placement);
        if (manual === undefined) {
            return;
        }
        const bounds = this.getAdvAreaResizeBounds(placement);
        const maxSize = this.getAdvAreaResizeMaxSize(placement);
        const hidden = new Set(this.advHiddenItems);
        const foldables = this.getAdvAreaFoldableEntries(placement);
        const currentWidth = this.computeAdvAreaNaturalWidth(placement, hidden, this.advTitleRenderWidth);
        let smallerWidth = undefined;
        let largerWidth = undefined;
        let smallerItem = undefined;
        let largerItem = undefined;
        for (let i = 0; i < foldables.length; i++) {
            if (!hidden.has(foldables[i].item)) {
                smallerItem = foldables[i].item;
                const next = new Set(hidden);
                next.add(smallerItem);
                smallerWidth = this.computeAdvAreaNaturalWidth(placement, next, this.advTitleRenderWidth);
                break;
            }
        }
        for (let i = foldables.length - 1; i >= 0; i--) {
            if (hidden.has(foldables[i].item)) {
                largerItem = foldables[i].item;
                const next = new Set(hidden);
                next.delete(largerItem);
                largerWidth = this.computeAdvAreaNaturalWidth(placement, next, this.advTitleRenderWidth);
                break;
            }
        }
        const largerFeasible = largerWidth !== undefined && largerWidth <= maxSize + ADV_FIT_EPSILON;
        let targetWidth = currentWidth;
        if (manual > currentWidth + ADV_FIT_EPSILON) {
            if (largerWidth !== undefined && largerFeasible &&
                largerWidth - manual < manual - currentWidth - ADV_FIT_EPSILON) {
                targetWidth = largerWidth;
            }
        } else if (manual < currentWidth - ADV_FIT_EPSILON) {
            if (smallerWidth !== undefined && currentWidth - manual > manual - smallerWidth - ADV_FIT_EPSILON) {
                targetWidth = smallerWidth;
            }
        }
        this.setAdvAreaManualSize(placement, Math.min(Math.max(targetWidth, bounds[0]), maxSize));
        this.computeAdvVisibility();
        const natural =
            this.computeAdvAreaNaturalWidth(placement, new Set(this.advHiddenItems), this.advTitleRenderWidth);
        this.setAdvAreaManualSize(placement, Math.min(Math.max(natural, bounds[0]), maxSize));
    }

    isItemInResizingZone(item) {
        const resizePlacement = this.advAreaResizePlacement;
        if (resizePlacement === undefined) {
            return false;
        }
        return this.getAdvAreaItems(resizePlacement).includes(item);
    }

    computeAdvOtherWidthExcludingTitle(hidden) {
        const metrics = this.computeAdvZoneWidths(hidden, 0);
        const titlePlacement = this.getEffectiveTitlePlacement();
        let applied = metrics.main;
        if (titlePlacement === ToolBarV2ItemPlacement.LEADING) {
            applied = metrics.leading;
        } else if (titlePlacement === ToolBarV2ItemPlacement.TRAILING) {
            applied = metrics.trailing;
        }
        const natural = this.computeAdvAreaNaturalWidth(titlePlacement, hidden, 0);
        return metrics.leading + metrics.main + metrics.trailing - applied + natural +
            this.computeAdvGapCount(metrics) * DEFAULT_ZONE_GAP;
    }

    computeAdvVisibility(budgetOverride, animateVisible = true, forceFresh = false) {
        if (!forceFresh && this.advIsComputingVisibility) {
            this.scheduleAdvVisibilityRecompute();
            return;
        }
        const budget = budgetOverride ?? this.getConstrainedAdvMainAxisLength();
        if (budget <= 0) {
            return;
        }
        this.advIsComputingVisibility = true;
        try {
            const ordered = this.getAdvFoldOrder(this.collectAdvPriorityEntries());
            const hidden = new Set();
            for (let i = 0; i < ordered.length; i++) {
                if (ordered[i].priority <= DISPLAY_PRIORITY_MIN) {
                    hidden.add(ordered[i].item);
                }
            }
            const manualTitleWidth = this.getAdvAreaManualTitleWidth(hidden);
            this.foldAdvAreaItemsByManualWidth(hidden, manualTitleWidth);
            let titleTextWidth = 0;
            let metrics = this.computeAdvZoneWidths(hidden, 0);
            if (this.hasAdvTitle()) {
                const minLength = this.getEffectiveTitleMinLength();
                const otherWidth = this.computeAdvOtherWidthExcludingTitle(hidden);
                const available = Math.max(0, budget - otherWidth);
                const natural = this.getAdvTitleNaturalWidth();
                const maxTitleWidth = Math.max(minLength, Math.min(natural, available));
                titleTextWidth = maxTitleWidth;
                const titlePlacement = this.getEffectiveTitlePlacement();
                const areaManual = this.getEffectiveManualSize(titlePlacement);
                if (areaManual !== undefined) {
                    const otherAreaWidth = this.computeAdvAreaNaturalWidth(titlePlacement, hidden, 0, false);
                    const titleGap = otherAreaWidth > 0 ? Util.lengthMetricsToVp(this.getEffectiveSpacing()) : 0;
                    const areaTitleMax = Math.max(minLength, areaManual - otherAreaWidth - 2 * ITEM_PADDING - titleGap);
                    titleTextWidth = Math.min(titleTextWidth, areaTitleMax, manualTitleWidth);
                }
                metrics = this.computeAdvZoneWidths(hidden, titleTextWidth);
            }
            let cursor = 0;
            while (!this.computeAdvIsFeasible(metrics, budget)) {
                while (cursor < ordered.length && (ordered[cursor].priority <= DISPLAY_PRIORITY_MIN ||
                    hidden.has(ordered[cursor].item) || this.isItemInResizingZone(ordered[cursor].item))) {
                    cursor++;
                }
                if (cursor >= ordered.length) {
                    break;
                }
                hidden.add(ordered[cursor].item);
                cursor++;
                metrics = this.computeAdvZoneWidths(hidden, titleTextWidth);
            }
            this.commitAdvVisibility(ordered, hidden, metrics, titleTextWidth, budget, animateVisible, forceFresh);
        } finally {
            this.advIsComputingVisibility = false;
        }
    }

    getAdvRenderMainAxisLength() {
        const cap = this.isVertical() ? this.constraintMaxHeight : this.constraintMaxWidth;
        if (this.bridge !== undefined && cap !== undefined) {
            return cap;
        }
        return this.getConstrainedAdvMainAxisLength();
    }

    getAdvZoneJustifyContent(placement) {
        if (this.advAreaOverallAlign === ToolBarV2ItemPlacement.LEADING) {
            return FlexAlign.Start;
        } else if (this.advAreaOverallAlign === ToolBarV2ItemPlacement.TRAILING) {
            return FlexAlign.End;
        }
        if (placement === ToolBarV2ItemPlacement.LEADING) {
            return FlexAlign.Start;
        }
        if (placement === ToolBarV2ItemPlacement.TRAILING) {
            return FlexAlign.End;
        }
        const budget = this.getAdvRenderMainAxisLength();
        const renderMetrics = this.getRenderMetrics();
        const liveOffset = this.computeAdvMainOffset(renderMetrics, budget);
        return this.isAdvMainOffsetClamped(renderMetrics, budget, liveOffset) ?
            FlexAlign.Start : FlexAlign.Center;
    }

    getAdvAreaManualFingerprint() {
        return `${this.formatAdvAreaManualSize(this.advAreaManualMainSizes.get(ToolBarV2ItemPlacement.LEADING))}` +
            `_${this.formatAdvAreaManualSize(this.advAreaManualMainSizes.get(ToolBarV2ItemPlacement.MAIN))}` +
            `_${this.formatAdvAreaManualSize(this.advAreaManualMainSizes.get(ToolBarV2ItemPlacement.TRAILING))}`;
    }

    formatAdvAreaManualSize(size) {
        return size === undefined ? 'x' : `${Math.round(size * 100)}`;
    }

    getRenderMetrics() {
        const key = `${this.advVisibilityRevision}_${this.advHiddenItems.length}` +
            `_${Math.round(this.advTitleRenderWidth)}_${this.advTitleGone ? 1 : 0}` +
            `_${this.getEffectiveTitlePlacement()}` +
            `_${this.getAdvAreaManualFingerprint()}`;
        if (this.advAreaResizePlacement === undefined &&
            this.advRenderMetricsCache !== undefined && this.advRenderMetricsKey === key) {
            return this.advRenderMetricsCache;
        }
        const metrics = this.computeAdvZoneWidths(new Set(this.advHiddenItems), this.advTitleRenderWidth);
        this.advRenderMetricsCache = metrics;
        this.advRenderMetricsKey = key;
        return metrics;
    }

    getAdvZoneMargin(placement) {
        const padding = {
            start: LengthMetrics.vp(0),
            end: LengthMetrics.vp(0),
            top: LengthMetrics.vp(0),
            bottom: LengthMetrics.vp(0)
        };
        const renderMetrics = this.getRenderMetrics();
        const l = renderMetrics.leading;
        const m = renderMetrics.main;
        const t = renderMetrics.trailing;
        const gap = DEFAULT_ZONE_GAP;
        let offset = 0;
        if (this.advAreaOverallAlign === ToolBarV2ItemPlacement.LEADING) {
            if (placement === ToolBarV2ItemPlacement.MAIN) {
                offset = l > 0 ? l + gap : 0;
            } else if (placement === ToolBarV2ItemPlacement.TRAILING) {
                offset = (l > 0 ? l + gap : 0) + (m > 0 ? m + gap : 0);
            }
        } else if (this.advAreaOverallAlign === ToolBarV2ItemPlacement.TRAILING) {
            if (placement === ToolBarV2ItemPlacement.LEADING) {
                offset = (t > 0 ? t + gap : 0) + (m > 0 ? m + gap : 0);
            } else if (placement === ToolBarV2ItemPlacement.MAIN) {
                offset = t > 0 ? t + gap : 0;
            }
        } else {
            const budget = this.getAdvRenderMainAxisLength();
            const liveOffset = this.computeAdvMainOffset(renderMetrics, budget);
            if (placement === ToolBarV2ItemPlacement.MAIN && liveOffset > 0 &&
                this.isAdvMainOffsetClamped(renderMetrics, budget, liveOffset)) {
                offset = liveOffset;
            }
        }
        if (offset <= 0) {
            return padding;
        }
        if (this.isVertical()) {
            if (this.advAreaOverallAlign === ToolBarV2ItemPlacement.TRAILING) {
                padding.bottom = LengthMetrics.vp(offset);
            } else {
                padding.top = LengthMetrics.vp(offset);
            }
        } else {
            if (this.advAreaOverallAlign === ToolBarV2ItemPlacement.TRAILING) {
                padding.end = LengthMetrics.vp(offset);
            } else {
                padding.start = LengthMetrics.vp(offset);
            }
        }
        return padding;
    }

    getOverflowMenuStyle() {
        const style = this.advancedToolBarModifier?.overflowMenuStyleValue;
        if (!style || typeof style !== 'object') {
            return undefined;
        }
        return style;
    }

    getOverflowMenuFont() {
        const font = this.getOverflowMenuStyle()?.font;
        if (font && typeof font === 'object') {
            const keys = Object.keys(font);
            if (keys.length > 0) {
                return font;
            }
        }
        return { weight: FontWeight.Medium };
    }

    getOverflowMenuFontColor() {
        const colorMetrics = this.getOverflowMenuStyle()?.fontColor;
        if (!colorMetrics || typeof colorMetrics !== 'object') {
            return {
                'id': 125830982,
                'type': 10001,
                params: ['sys.color.font_primary'],
                'bundleName': '__harDefaultBundleName__',
                'moduleName': '__harDefaultModuleName__'
            };
        }
        const color = colorMetrics.color;
        if (color === undefined || color === null) {
            return {
                'id': 125830982,
                'type': 10001,
                params: ['sys.color.font_primary'],
                'bundleName': '__harDefaultBundleName__',
                'moduleName': '__harDefaultModuleName__'
            };
        }
        return color;
    }

    getOverflowMenuRadius() {
        const radius = this.getOverflowMenuStyle()?.radius;
        if (radius === undefined || radius === null) {
            return DEFAULT_OVERFLOW_MENU_RADIUS;
        }
        if (typeof radius === 'number') {
            return radius >= 0 ? radius : DEFAULT_OVERFLOW_MENU_RADIUS;
        }
        if (typeof radius === 'string') {
            return radius;
        }
        if (typeof radius === 'object') {
            return radius;
        }
        return DEFAULT_OVERFLOW_MENU_RADIUS;
    }

    isValidDivider(divider) {
        if (!divider || typeof divider !== 'object') {
            return false;
        }
        const strokeWidth = divider.strokeWidth;
        if (strokeWidth !== undefined && strokeWidth !== null &&
            typeof strokeWidth !== 'number' && typeof strokeWidth !== 'string' && typeof strokeWidth !== 'object') {
            return false;
        }
        const startMargin = divider.startMargin;
        if (startMargin !== undefined && startMargin !== null &&
            typeof startMargin !== 'number' && typeof startMargin !== 'string' && typeof startMargin !== 'object') {
            return false;
        }
        const endMargin = divider.endMargin;
        if (endMargin !== undefined && endMargin !== null &&
            typeof endMargin !== 'number' && typeof endMargin !== 'string' && typeof endMargin !== 'object') {
            return false;
        }
        return true;
    }

    getOverflowMenuItemDivider() {
        const divider = this.getOverflowMenuStyle()?.menuItemDivider;
        if (this.isValidDivider(divider)) {
            return divider;
        }
        return this.getDefaultOverflowDivider();
    }

    getOverflowMenuGroupDivider() {
        const divider = this.getOverflowMenuStyle()?.menuItemGroupDivider;
        return this.isValidDivider(divider) ? divider : undefined;
    }

    getAdvOverflowMenuItems() {
        const result = [];
        const seen = new Set();
        for (let i = 0; i < this.advHiddenItems.length; i++) {
            const item = this.advHiddenItems[i];
            if (item.builder !== undefined) {
                continue;
            }
            if (!seen.has(item)) {
                seen.add(item);
                result.push(item);
            }
        }
        result.sort((a, b) => {
            const priorityA = this.normalizeDisplayPriority(a);
            const priorityB = this.normalizeDisplayPriority(b);
            if (priorityA !== priorityB) {
                return priorityB - priorityA;
            }
            return this.computeFlatIndex(a) - this.computeFlatIndex(b);
        });
        return result;
    }

    getOverflowMenuItemLabel(item) {
        const text = item.content?.text;
        if (text !== undefined && text !== null) {
            return text;
        }
        return '';
    }

    getOverflowMenuItemIcon(item) {
        const icon = item.icon;
        if (!icon || icon instanceof ToolBarV2SymbolGlyph) {
            return undefined;
        }
        return icon.src;
    }

    getOverflowMenuItemKey(item) {
        const index = this.computeFlatIndex(item);
        if (index >= 0) {
            return `overflow_item_${index}`;
        }
        return `overflow_item_${item.id ?? 'unknown'}`;
    }

    onAdvContentMainAxisSizeChange(newValue) {
        if (this.isBuoyMode()) {
            return;
        }
        if (this.isVertical()) {
            this.advMainAxisSize = Number(newValue.height) || 0;
        } else {
            this.advMainAxisSize = Number(newValue.width) || 0;
        }
        this.advBudgetSeeded = false;
        this.computeAdvVisibility();
    }

    getEffectiveItemBorderRadius(inGroup, item) {
        if (inGroup) {
            if (item && item.isActivated() && this.isItemOnlyIcon(item) && this.hasActivatedBg(item)) {
                const size = this.isVertical() ? this.getEffectiveItemWidth(item) : this.getEffectiveItemHeight(item);
                return `${Util.lengthMetricsToVp(size) / 2}vp`;
            }
            return 0;
        }
        const firstLayerSize = this.isVertical()
            ? this.getEffectiveItemWidth(undefined)
            : this.getEffectiveItemHeight(undefined);
        return `${Util.lengthMetricsToVp(firstLayerSize) / 2}vp`;
    }

    paddingEdgeVp(edge) {
        if (edge === undefined || edge === null) {
            return 0;
        }
        return Number(edge);
    }

    getEffectiveGroupSpace(group) {
        const raw = group.space ? Util.lengthMetricsToVp(group.space) :
            (group.style?.space ? Util.lengthMetricsToVp(group.style.space) : DEFAULT_ITEM_SPACE);
        return Math.max(0, raw);
    }

    isBuoyMode() {
        return this.bridge?.buoyMinimized === true || this.bridge?.buoyDragging === true;
    }

    isBuoySingleItem(item) {
        return this.isBuoyMode() && this.getRepresentativeSingleItem() === item;
    }

    isBuoyGroup(group) {
        return this.isBuoyMode() && this.getRepresentativeGroup() === group;
    }

    isBuoyZone(placement) {
        if (!this.isBuoyMode()) {
            return false;
        }
        const entry = this.buoyContext.getBuoyRepresentativeEntry();
        if (entry instanceof ToolBarV2ItemGroup) {
            return ToolBarParamUtils.getEffectivePlacement(entry.placement) === placement;
        } else if (entry instanceof AdvancedToolBarV2Item) {
            return ToolBarParamUtils.getEffectivePlacement(entry.placement) === placement;
        } else {
            return false;
        }
    }

    isBuoyFadingItem(item) {
        if (!this.isBuoyMode()) {
            return false;
        }
        const group = this.getRepresentativeGroup();
        if (group !== undefined) {
            return this.buoyContext.getBuoyGroupRepresentativeItem(group) !== item;
        }
        return this.getRepresentativeSingleItem() === item && this.buoyContext.hasCustomBuoyContent();
    }

    isBuoyRepresentativeItem(item) {
        if (!this.isBuoyMode()) {
            return false;
        }
        return this.buoyContext.getBuoyRepresentativeItem() === item;
    }

    getRepresentativeSingleItem() {
        const entry = this.buoyContext.getBuoyRepresentativeEntry();
        return entry instanceof ToolBarV2ItemGroup ? undefined : entry;
    }

    getRepresentativeGroup() {
        const entry = this.buoyContext.getBuoyRepresentativeEntry();
        return entry instanceof AdvancedToolBarV2Item ? undefined : entry;
    }

    getBuoySingleItemContentOffset(item) {
        if (!this.isBuoyMode() || !this.isBuoySingleItem(item)) {
            return 0;
        }
        const border = this.advancedToolBarModifier?.styleConfigsValue?.borderWidth;
        const borderVp = border !== undefined ? Math.max(0, Util.lengthMetricsToVp(border)) : 0;
        const itemW = this.getAdvItemMainSize(item);
        if (this.buoyContext.hasCustomBuoyContent()) {
            const space = Util.lengthMetricsToVp(this.getEffectiveSpacing());
            return -(itemW + space) - borderVp;
        }
        return (this.getBuoySizeVp() - itemW) / 2 - borderVp;
    }

    getBuoyGroupContentOffset(group) {
        if (!this.isBuoyMode() || !this.isBuoyGroup(group)) {
            return 0;
        }
        const rep = this.buoyContext.getBuoyGroupRepresentativeItem(group);
        if (rep === undefined && !this.buoyContext.hasCustomBuoyContent()) {
            return 0;
        }
        const space = this.getEffectiveGroupSpace(group);
        const hidden = new Set(this.advHiddenItems);
        let beforeW = 0;
        let afterW = 0;
        let repW = 0;
        let repFound = false;
        let prevRendered = false;
        for (let i = 0; i < group.items.length; i++) {
            const child = group.items[i];
            if (this.isAdvItemHidden(child) ||
                (this.isAdvOverflowTrigger(child) && !this.isAdvOverflowNeeded(hidden))) {
                continue;
            }
            const w = this.getAdvItemMainSize(child);
            if (prevRendered) {
                if (!repFound) {
                    beforeW += space;
                } else {
                    afterW += space;
                }
            }
            if (child === rep) {
                repFound = true;
                repW += w;
            } else if (!repFound) {
                beforeW += w;
            } else {
                afterW += w;
            }
            if (this.shouldRenderAdvSeparator(group, i, hidden)) {
                if (!repFound) {
                    beforeW += GROUP_DIVIDER_THICKNESS + space;
                } else {
                    afterW += GROUP_DIVIDER_THICKNESS + space;
                }
            }
            prevRendered = true;
        }
        const border = group.style?.borderWidth ?? this.advancedToolBarModifier?.styleConfigsValue?.borderWidth;
        const borderVp = border !== undefined ? Math.max(0, Util.lengthMetricsToVp(border)) : 0;
        if (this.buoyContext.hasCustomBuoyContent()) {
            return -(borderVp + beforeW + repW + afterW + space);
        }
        return -beforeW + (this.getBuoySizeVp() - repW) / 2 - borderVp;
    }

    getBuoyEntryOffset(entry, placement) {
        if (!this.isBuoyMode()) {
            return 0;
        }
        const zone = ToolBarParamUtils.getEffectivePlacement(placement);
        const entries = this.getItemsByPlacement(zone);
        let index = -1;
        for (let i = 0; i < entries.length; i++) {
            if (!this.isAdvEntryInBuoyLayout(entries[i])) {
                continue;
            }
            index++;
            if (entries[i] === entry) {
                return -index * this.getBuoySizeVp();
            }
        }
        return 0;
    }

    getBuoySizeVp() {
        const size = this.bridge?.buoySizeVp;
        return size !== undefined && Number.isFinite(size) && size > 0 ? size : DEFAULT_BUOY_SIZE;
    }

    getBuoyIconContentSizeVp() {
        const size = this.bridge?.buoyIconSize;
        if (size !== undefined) {
            const vp = Util.lengthMetricsToVp(size);
            if (Number.isFinite(vp) && vp > 0) {
                return vp;
            }
        }
        return BUOY_ICON_SIZE;
    }

    getBuoyIconInfo() {
        const customModifier = this.bridge?.buoySymbolModifier;
        if (customModifier !== undefined) {
            return {
                kind: 'symbol',
                modifier: customModifier,
                color: {
                    'id': 125830991,
                    'type': 10001,
                    params: ['sys.color.icon_primary'],
                    'bundleName': '__harDefaultBundleName__',
                    'moduleName': '__harDefaultModuleName__'
                }
            };
        }
        const customIcon = this.bridge?.buoyIcon;
        if (customIcon !== undefined) {
            return {
                kind: Util.isSymbolResource(customIcon) ? 'symbol' : 'resource',
                resource: customIcon,
                color: {
                    'id': 125830991,
                    'type': 10001,
                    params: ['sys.color.icon_primary'],
                    'bundleName': '__harDefaultBundleName__',
                    'moduleName': '__harDefaultModuleName__'
                }
            };
        }
        return undefined;
    }

    getBuoySymbolModifier() {
        const info = this.getBuoyIconInfo();
        return info !== undefined && info.kind === 'symbol' ? info.modifier : undefined;
    }

    getBuoySymbolResource() {
        const info = this.getBuoyIconInfo();
        return info !== undefined && info.kind === 'symbol' && info.modifier === undefined ? info.resource : undefined;
    }

    getBuoyImageResource() {
        const info = this.getBuoyIconInfo();
        return info !== undefined && info.kind === 'resource' ? info.resource : undefined;
    }

    getBuoyIconColor() {
        const customColor = this.bridge?.buoyIconColor;
        if (customColor !== undefined) {
            return customColor.color;
        }
        return this.getBuoyIconInfo()?.color ?? {
            'id': 125830991,
            'type': 10001,
            params: ['sys.color.icon_primary'],
            'bundleName': '__harDefaultBundleName__',
            'moduleName': '__harDefaultModuleName__'
        };
    }

    getBuoyText() {
        const text = this.bridge?.buoyText;
        if (typeof text === 'string' && text.length === 0) {
            return undefined;
        }
        return text;
    }

    getBuoyTextColor() {
        const customColor = this.bridge?.buoyTextColor;
        if (customColor !== undefined) {
            return customColor.color;
        }
        return {
            'id': 125830982,
            'type': 10001,
            params: ['sys.color.font_primary'],
            'bundleName': '__harDefaultBundleName__',
            'moduleName': '__harDefaultModuleName__'
        };
    }

    buoyIconContent(parent = null) {
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            Column.create();
            Column.id(`adv_customBuoyContent`);
            Column.justifyContent(FlexAlign.Center);
            Column.alignItems(HorizontalAlign.Center);
            Column.width('100%');
            Column.height('100%');
            Column.accessibilityText('展开工具栏');
            Column.accessibilityGroup(true);
            Column.accessibilityLevel('yes');
            globalThis.Gesture.create(GesturePriority.Low);
            GestureGroup.create(GestureMode.Exclusive);
            TapGesture.create({ count: 1 });
            TapGesture.onAction(() => {
                this.bridge?.onBuoyTap?.();
            });
            TapGesture.pop();
            GestureGroup.pop();
            globalThis.Gesture.pop();
        }, Column);
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            If.create();
            if (this.bridge?.buoyHasBuilder === true && this.bridge?.buoyBuilder !== undefined) {
                this.ifElseBranchUpdateFunction(0, () => {
                    {
                        this.observeComponentCreation2((elmtId, isInitialRender) => {
                            if (isInitialRender) {
                                let componentCall =
                                    new BuoyCustomBuilderHost(this, { content: this.bridge.buoyBuilder }, undefined,
                                        elmtId, () => {
                                        },
                                        { page: 'library/src/main/ets/components/toolbarV2.ets', line: 6609, col: 9 });
                                ViewV2.create(componentCall);
                                let paramsLambda = () => {
                                    return {
                                        content: this.bridge.buoyBuilder
                                    };
                                };
                                componentCall.paramsGenerator_ = paramsLambda;
                            } else {
                                this.updateStateVarsOfChildByElmtId(elmtId, {
                                    content: this.bridge.buoyBuilder
                                });
                            }
                        }, { name: 'BuoyCustomBuilderHost' });
                    }
                });
            } else {
                this.ifElseBranchUpdateFunction(1, () => {
                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                        Column.create({ space: BUOY_TEXT_SPACE });
                        Column.justifyContent(FlexAlign.Center);
                        Column.alignItems(HorizontalAlign.Center);
                        Column.width('100%');
                        Column.height('100%');
                    }, Column);
                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                        If.create();
                        if (this.getBuoySymbolModifier() !== undefined) {
                            this.ifElseBranchUpdateFunction(0, () => {
                                this.observeComponentCreation2((elmtId, isInitialRender) => {
                                    SymbolGlyph.create();
                                    SymbolGlyph.fontSize(this.getBuoyIconContentSizeVp());
                                    SymbolGlyph.symbolEffect(new SymbolEffect(), false);
                                    SymbolGlyph.attributeModifier.bind(this)(this.getBuoySymbolModifier());
                                    SymbolGlyph.fontColor([this.getBuoyIconColor()]);
                                }, SymbolGlyph);
                            });
                        } else if (this.getBuoySymbolResource() !== undefined) {
                            this.ifElseBranchUpdateFunction(1, () => {
                                this.observeComponentCreation2((elmtId, isInitialRender) => {
                                    SymbolGlyph.create(this.getBuoySymbolResource());
                                    SymbolGlyph.fontSize(this.getBuoyIconContentSizeVp());
                                    SymbolGlyph.fontColor([this.getBuoyIconColor()]);
                                }, SymbolGlyph);
                            });
                        } else if (this.getBuoyImageResource() !== undefined) {
                            this.ifElseBranchUpdateFunction(2, () => {
                                this.observeComponentCreation2((elmtId, isInitialRender) => {
                                    Image.create(this.getBuoyImageResource());
                                    Image.width(this.getBuoyIconContentSizeVp());
                                    Image.height(this.getBuoyIconContentSizeVp());
                                    Image.fillColor(this.getBuoyIconColor());
                                }, Image);
                            });
                        } else {
                            this.ifElseBranchUpdateFunction(3, () => {
                            });
                        }
                    }, If);
                    If.pop();
                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                        If.create();
                        if (this.getBuoyText() !== undefined) {
                            this.ifElseBranchUpdateFunction(0, () => {
                                this.observeComponentCreation2((elmtId, isInitialRender) => {
                                    Text.create(this.getBuoyText());
                                    Text.fontSize(BUOY_TEXT_SIZE);
                                    Text.fontColor(this.getBuoyTextColor());
                                    Text.maxLines(1);
                                    Text.textOverflow({ overflow: TextOverflow.Ellipsis });
                                    Text.textAlign(TextAlign.Center);
                                    Text.width('100%');
                                }, Text);
                                Text.pop();
                            });
                        } else {
                            this.ifElseBranchUpdateFunction(1, () => {
                            });
                        }
                    }, If);
                    If.pop();
                    Column.pop();
                });
            }
        }, If);
        If.pop();
        Column.pop();
    }

    initialRender() {
        this.observeComponentCreation2((elmtId, isInitialRender) => {
            If.create();
            if (this.isAdvancedMode) {
                this.ifElseBranchUpdateFunction(0, () => {
                    if (!If.canRetake(`adv_root`)) {
                        this.observeComponentCreation2((elmtId, isInitialRender) => {
                            Column.create();
                            Column.id(`adv_root`);
                            Column.scale({ x: this.getRootAnimScaleX(), y: this.getRootAnimScaleY() });
                        }, Column);
                        this.advToolBarContent.bind(this)();
                        Column.pop();
                    }
                });
            } else {
                this.ifElseBranchUpdateFunction(1, () => {
                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                        Column.create();
                        Column.attributeModifier.bind(this)(this.toolBarModifier);
                        Column.scale({ x: this.getRootAnimScaleX(), y: this.getRootAnimScaleY() });
                    }, Column);
                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                        Divider.create();
                        Divider.width('100%');
                        Divider.height(1);
                        Divider.attributeModifier.bind(this)(this.dividerModifier);
                    }, Divider);
                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                        Row.create();
                        Row.justifyContent(FlexAlign.Center);
                        Row.constraintSize({
                            minHeight: this.toLengthString(this.toolBarModifier?.heightValue),
                            maxHeight: this.toLengthString(this.toolBarModifier?.heightValue),
                        });
                        Row.width('100%');
                        Row.height(this.toLengthString(this.toolBarModifier?.heightValue));
                        Row.padding({
                            start: this.toolBarList.length < TOOLBAR_MAX_LENGTH ?
                                this.toolBarModifier?.paddingValue : LengthMetrics.resource({
                                    'id': 125830919,
                                    'type': 10002,
                                    params: ['sys.float.padding_level0'],
                                    'bundleName': '__harDefaultBundleName__',
                                    'moduleName': '__harDefaultModuleName__'
                                }),
                            end: this.toolBarList.length < TOOLBAR_MAX_LENGTH ?
                                this.toolBarModifier?.paddingValue : LengthMetrics.resource({
                                    'id': 125830919,
                                    'type': 10002,
                                    params: ['sys.float.padding_level0'],
                                    'bundleName': '__harDefaultBundleName__',
                                    'moduleName': '__harDefaultModuleName__'
                                }),
                        });
                    }, Row);
                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                        ForEach.create();
                        const forEachItemGenFunction = (_item, index) => {
                            const item = _item;
                            this.observeComponentCreation2((elmtId, isInitialRender) => {
                                If.create();
                                if (this.toolBarList.length <= TOOLBAR_MAX_LENGTH || index < TOOLBAR_MAX_LENGTH - 1) {
                                    this.ifElseBranchUpdateFunction(0, () => {
                                        this.observeComponentCreation2((elmtId, isInitialRender) => {
                                            Row.create();
                                            Row.height('100%');
                                            Row.flexShrink(1);
                                        }, Row);
                                        this.TabBuilder.bind(this)(index);
                                        Row.pop();
                                    });
                                } else {
                                    this.ifElseBranchUpdateFunction(1, () => {
                                    });
                                }
                            }, If);
                            If.pop();
                        };
                        this.forEachUpdateFunction(elmtId, this.toolBarList, forEachItemGenFunction, (item, index) => {
                            return `${this.getUniqueId}__${index}}`;
                        }, true, true);
                    }, ForEach);
                    ForEach.pop();
                    this.observeComponentCreation2((elmtId, isInitialRender) => {
                        If.create();
                        if (this.toolBarList.length > TOOLBAR_MAX_LENGTH) {
                            this.ifElseBranchUpdateFunction(0, () => {
                                this.observeComponentCreation2((elmtId, isInitialRender) => {
                                    Row.create();
                                    Row.height('100%');
                                    Row.flexShrink(1);
                                }, Row);
                                this.MoreTabBuilder.bind(this)(TOOLBAR_MAX_LENGTH - 1);
                                Row.pop();
                            });
                        } else {
                            this.ifElseBranchUpdateFunction(1, () => {
                            });
                        }
                    }, If);
                    If.pop();
                    Row.pop();
                    Column.pop();
                });
            }
        }, If);
        If.pop();
    }

    updateStateVars(params) {
        if (params === undefined) {
            return;
        }
        if ('toolBarList' in params) {
            this.updateParam('toolBarList', params.toolBarList);
        }
        if ('activatedIndex' in params) {
            this.updateParam('activatedIndex', params.activatedIndex);
        }
        if ('dividerModifier' in params) {
            this.updateParam('dividerModifier', params.dividerModifier);
        }
        if ('toolBarModifier' in params) {
            this.updateParam('toolBarModifier', params.toolBarModifier);
        }
        if ('advancedToolBarModifier' in params) {
            this.updateParam('advancedToolBarModifier', params.advancedToolBarModifier);
        }
    }

    rerender() {
        this.updateDirtyElements();
    }
}
__decorate([
    Param
], ToolBarV2.prototype, 'toolBarList', void 0);
__decorate([
    Param
], ToolBarV2.prototype, 'activatedIndex', void 0);
__decorate([
    Param
], ToolBarV2.prototype, 'dividerModifier', void 0);
__decorate([
    Param
], ToolBarV2.prototype, 'toolBarModifier', void 0);
__decorate([
    Param
], ToolBarV2.prototype, 'advancedToolBarModifier', void 0);
__decorate([
    Consumer('__ToolBarContainerBridge')
], ToolBarV2.prototype, 'bridge', void 0);
__decorate([
    Local
], ToolBarV2.prototype, 'advAreaOverallAlign', void 0);
__decorate([
    Local
], ToolBarV2.prototype, 'localActivatedIndex', void 0);
__decorate([
    Local
], ToolBarV2.prototype, 'menuContent', void 0);
__decorate([
    Local
], ToolBarV2.prototype, 'fontSize', void 0);
__decorate([
    Local
], ToolBarV2.prototype, 'theme', void 0);
__decorate([
    Local
], ToolBarV2.prototype, 'isAdvancedMode', void 0);
__decorate([
    Local
], ToolBarV2.prototype, 'advMainAxisSize', void 0);
__decorate([
    Local
], ToolBarV2.prototype, 'advHoveredItems', void 0);
__decorate([
    Local
], ToolBarV2.prototype, 'advEnteringMarginItems', void 0);
__decorate([
    Local
], ToolBarV2.prototype, 'advEnteringMarginEntries', void 0);
__decorate([
    Local
], ToolBarV2.prototype, 'advExitingItems', void 0);
__decorate([
    Local
], ToolBarV2.prototype, 'advExitingEntries', void 0);
__decorate([
    Local
], ToolBarV2.prototype, 'advExitingFadedItems', void 0);
__decorate([
    Local
], ToolBarV2.prototype, 'advExitingFadedEntries', void 0);
__decorate([
    Local
], ToolBarV2.prototype, 'advTitleConfigs', void 0);
__decorate([
    Local
], ToolBarV2.prototype, 'advEntries', void 0);
__decorate([
    Local
], ToolBarV2.prototype, 'advEntriesRevision', void 0);
__decorate([
    Local
], ToolBarV2.prototype, 'advHiddenItems', void 0);
__decorate([
    Local
], ToolBarV2.prototype, 'advVisibilityRevision', void 0);
__decorate([
    Local
], ToolBarV2.prototype, 'advTitleRenderWidth', void 0);
__decorate([
    Local
], ToolBarV2.prototype, 'advMainFlowOffset', void 0);
__decorate([
    Local
], ToolBarV2.prototype, 'advMainClamped', void 0);
__decorate([
    Local
], ToolBarV2.prototype, 'constraintMaxWidth', void 0);
__decorate([
    Local
], ToolBarV2.prototype, 'constraintMaxHeight', void 0);
__decorate([
    Local
], ToolBarV2.prototype, 'advAreaManualMainSizes', void 0);
__decorate([
    Local
], ToolBarV2.prototype, 'advAreaResizePlacement', void 0);
__decorate([
    Local
], ToolBarV2.prototype, 'advAreaResizeIsStart', void 0);
__decorate([
    Local
], ToolBarV2.prototype, 'advTitleGone', void 0);
__decorate([
    Local
], ToolBarV2.prototype, 'advTitleBlur', void 0);
__decorate([
    Local
], ToolBarV2.prototype, 'advTitleOpacity', void 0);
__decorate([
    Local
], ToolBarV2.prototype, 'advOverflowMenuShowItem', void 0);
__decorate([
    Local
], ToolBarV2.prototype, 'advOverflowMenuOpen', void 0);
__decorate([
    Local
], ToolBarV2.prototype, 'layoutDirectionRtl', void 0);
__decorate([
    Computed
], ToolBarV2.prototype, 'advPlainItemsSyncKey', null);
__decorate([
    Monitor('advPlainItemsSyncKey')
], ToolBarV2.prototype, 'onAdvPlainItemsSync', null);
__decorate([
    Computed
], ToolBarV2.prototype, 'advTitleVisible', null);
__decorate([
    Monitor('advTitleVisible')
], ToolBarV2.prototype, 'onAdvTitleVisibleComputedChange', null);
__decorate([
    Local
], ToolBarV2.prototype, 'advGroupFadeProgress', void 0);
__decorate([
    Local
], ToolBarV2.prototype, 'advBuoyItemFadeProgress', void 0);
__decorate([
    Computed
], ToolBarV2.prototype, 'menus', null);
__decorate([
    Monitor('activatedIndex')
], ToolBarV2.prototype, 'onActivateIndexChange', null);
__decorate([
    Monitor('toolBarList')
], ToolBarV2.prototype, 'onToolBarListChange', null);
__decorate([
    Computed
], ToolBarV2.prototype, 'mainAxisConfig', null);
__decorate([
    Computed
], ToolBarV2.prototype, 'crossAxisConfig', null);
__decorate([
    Monitor('advancedToolBarModifier')
], ToolBarV2.prototype, 'onAdvancedToolBarModifierChange', null);
__decorate([
    Monitor('mainAxisConfig')
], ToolBarV2.prototype, 'onMainAxisConfigChange', null);
__decorate([
    Monitor('crossAxisConfig')
], ToolBarV2.prototype, 'onCrossAxisConfigChange', null);
__decorate([
    Computed
], ToolBarV2.prototype, 'leadingResizeMode', null);
__decorate([
    Computed
], ToolBarV2.prototype, 'mainResizeMode', null);
__decorate([
    Computed
], ToolBarV2.prototype, 'trailingResizeMode', null);
__decorate([
    Monitor('leadingResizeMode')
], ToolBarV2.prototype, 'onLeadingResizeModeChange', null);
__decorate([
    Monitor('mainResizeMode')
], ToolBarV2.prototype, 'onMainResizeModeChange', null);
__decorate([
    Monitor('trailingResizeMode')
], ToolBarV2.prototype, 'onTrailingResizeModeChange', null);

export default {
    ToolBarV2ItemState,
    ToolBarV2ItemPlacement,
    ToolBarV2MaterialStyle,
    ToolBarV2ResizeMode,
    ToolBarV2,
    ToolBarV2SymbolGlyph,
    ToolBarV2ItemText,
    ToolBarV2ItemImage,
    ToolBarV2Item,
    ToolBarV2ItemGroupStyle,
    AdvancedToolBarV2Item,
    ToolBarV2TitleStyle,
    ToolBarV2TitleConfigs,
    ToolBarV2StyleConfigs,
    ToolBarV2ResizeConfigs,
    AdvancedToolBarV2Modifier,
    ToolBarV2Modifier
};