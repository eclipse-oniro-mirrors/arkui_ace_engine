/*
 * Copyright (c) 2024-2026 Huawei Device Co., Ltd.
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

import { Theme } from '@ohos.arkui.theme';
import { LengthMetrics, LengthUnit, ColorMetrics } from '@ohos.arkui.node';
import { DividerModifier, SymbolGlyphModifier } from '@ohos.arkui.modifier';
import hilog from '@ohos.hilog';
import window from '@ohos.window';
import common from '@ohos.app.ability.common';
import { BusinessError } from '@ohos.base';
import promptAction from '@ohos.promptAction';
import uiMaterial from '@ohos.arkui.uiMaterial';

import {
  ColumnLayoutAlgorithm,
  DynamicLayout,
  FrameCallback,
  LayoutAlgorithm,
  RowLayoutAlgorithm,
  curves
} from '@kit.ArkUI';
import { systemConfiguration } from '@kit.AbilityKit';
import { i18n } from '@kit.LocalizationKit';

export enum ToolBarV2ItemState {
  ENABLE = 1,
  DISABLE = 2,
  ACTIVATE = 3,
}

export enum ToolBarV2ItemPlacement {
  MAIN = 0,
  LEADING = 1,
  TRAILING = 2,
}

export enum ToolBarV2MaterialStyle {
  NONE = 0,
  DEFAULT = 1,
}

// “更多”栏图标
const PUBLIC_MORE: Resource = $r('sys.symbol.dot_grid_2x2');
const IMAGE_SIZE: VP = '24vp';
const DEFAULT_TOOLBAR_HEIGHT: number = 56;
const TOOLBAR_MAX_LENGTH: number = 5;
const MAX_FONT_SIZE: number = 3.2;
const DIALOG_IMAGE_SIZE: VP = '64vp';
const MAX_DIALOG: VP = '256vp';
const MIN_DIALOG: VP = '216vp';
const TEXT_TOOLBAR_DIALOG: FP = '18.3fp';
const SCREEN_WIDTH_BREAK_POINT: number = 640;
const VERTICAL_SCREEN_TEXT_MAX_LINES: number = 6;
const HORIZONTAL_SCREEN_TEXT_MAX_LINES: number = 1;
const FOCUS_BOX_MARGIN: number = -2;
const FOCUS_BOX_BORDER_WIDTH: number = 2;
const RESOURCE_TYPE_SYMBOL: number = 40000;
const DEFAULT_ITEM_MAIN_AXIS: number = 56;
const MAX_ITEM_MAIN_AXIS: number = 76;
const ITEM_PADDING: number = 4;
const ICON_TEXT_MARGIN: number = 2;
const DEFAULT_TITLE_FONT_SIZE: number = 20;
const DEFAULT_TITLE_MIN_LENGTH: number = 48;
const DEFAULT_TITLE_FONT_WEIGHT: FontWeight = FontWeight.Bold;
const DEFAULT_SUBTITLE_FONT_SIZE: number = 14;
const DEFAULT_SUBTITLE_FONT_WEIGHT: FontWeight = FontWeight.Regular;
const ADV_TITLE_HIDE_DURATION: number = 300;
const ADV_TITLE_SHOW_DURATION: number = 500;
const ADV_TITLE_BLUR_RADIUS: number = 12;
// ---- 跨实例的收纳结果缓存 --------------------------------------------
// 父容器（例如 NavDestination.title）在布局变化时会重建 ToolBarV2 实例，
// 新实例的首帧渲染发生在 onSizeChange 之前，隐藏集合还是空的，
// 于是会出现一帧“被收纳的 item 全被放出来”。
// 这里按“工具栏指纹”缓存上一实例的收纳结果，新实例首帧直接沿用。
interface AdvCachedVisibility {
  hiddenKeys: string[]; // 最近一次提交的隐藏集合
  everHiddenKeys: string[]; // 历史并集：首帧保守预置，宁可多藏也不要多露
  budget: number; // 最近一次预算
}

const advVisibilityCache: Map<string, AdvCachedVisibility> = new Map();
// 收纳/返场动效：100% -> 80% 缩放 + 不透明度 100% -> 0%，反向自动对称
const ADV_ITEM_SPRING_STIFFNESS: number = 224;
const ADV_ITEM_OPACITY_SPRING_STIFFNESS: number = 324;
const ADV_ITEM_SPRING_DAMPING: number = 22;
const ADV_ITEM_OPACITY_SPRING_DAMPING: number = 36;
const ADV_ITEM_SPRING_DURATION: number = 500;
const ADV_ITEM_SCALE_MIN: number = 0.4;
// 布局重排动效：宽度变化或收纳集合变化引起的移动
const ADV_LAYOUT_SPRING_STIFFNESS: number = 228;
const ADV_LAYOUT_SPRING_DAMPING: number = 22;
const ADV_LAYOUT_SPRING_DURATION: number = 400;
const ADV_EXIT_FADE_DURATION: number = 300;
const TRAIL_OPTIMIZATION: curves.TrailOptimization = {
  progressThreshold: 0.95,
  responseDecayFactor: 0.85
};
const DEFAULT_ITEM_SPACE: number = 0;
const GROUP_SPACE_MIN: number = 8;
const GROUP_SPACE_MAX: number = 20;
const DEFAULT_GROUP_SPACE: number = 12;
const DEFAULT_ZONE_GAP: number = 24;
const DISPLAY_PRIORITY_MIN: number = 0;
const DEFAULT_ITEM_CROSS_AXIS: number = 48;
const DEFAULT_MAIN_AXIS_PADDING: number = 4;
const GROUP_MAIN_AXIS_PADDING: number = 12;
const DEFAULT_STYLE_STATE_EFFECT: boolean = true;
const GROUP_DIVIDER_LENGTH: number = 18;
// 组内分隔线在主轴上占的厚度（水平布局看宽度、竖向布局看高度），Divider 默认 1vp
const GROUP_DIVIDER_THICKNESS: number = 1;
const GROUP_RESIZE_HANDLE_SIZE: number = 24;
const ADV_AREA_RESIZE_HANDLE_GAP: number = 4;
const ADV_AREA_RESIZE_HANDLE_STROKE: number = 4;
const ADV_AREA_RESIZE_HANDLE_BAR_LENGTH: number = 24;
const ADV_AREA_RESIZE_HANDLE_ARC_HEIGHT_RATIO: number = 1 / 3;
const DISPLAY_PRIORITY_DEFAULT: number = 1;
const ADV_FIT_EPSILON: number = 0.5;
const OVERFLOW_MENU_ITEM_HEIGHT: number = 48;
const OVERFLOW_MENU_PADDING_HORIZONTAL: number = 4;
const OVERFLOW_MENU_PADDING_VERTICAL: number = 4;
const DEFAULT_OVERFLOW_MENU_RADIUS: number = 16;
const DEFAULT_BUOY_SIZE: number = 48;
const BUOY_ICON_SIZE: number = 24;
const BUOY_TEXT_SIZE: number = 10;
const BUOY_TEXT_SPACE: number = 2;

interface ToolBarV2BuoyIconInfo {
  kind: 'symbol' | 'resource';
  modifier?: SymbolGlyphModifier;
  resource?: ResourceStr;
  color: ResourceColor;
}

interface MenuController {
  value: ResourceStr;
  action: () => void;
  enabled?: boolean;
}

class Util {
  public static isSymbolResource(resourceStr: ResourceStr | undefined | null): boolean {
    if (!Util.isResourceType(resourceStr)) {
      return false;
    }
    let resource: Resource = resourceStr as Resource;
    return resource.type === RESOURCE_TYPE_SYMBOL;
  }

  public static isResourceType(resource: ResourceStr | Resource | undefined | null): boolean {
    if (!resource) {
      return false;
    }
    if (typeof resource === 'string' || typeof resource === 'undefined') {
      return false;
    }
    return true;
  }

  public static lengthMetricsToVp(lengthMetrics: LengthMetrics, percentRefVp?: number): number {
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

function enableEffectComponent(material: uiMaterial.Material | undefined): boolean {
  if (material) {
    return material instanceof uiMaterial.ImmersiveMaterial;
  }
  return false;
}

function createECMaterial(material: uiMaterial.Material | undefined): uiMaterial.Material | undefined {
  if (!material) {
    return undefined;
  }
  if (material instanceof uiMaterial.ImmersiveMaterial) {
    return uiMaterial.convertToECMaterial(material);
  }
  return material;
}

function createSubECMaterial(material: uiMaterial.Material | undefined): uiMaterial.Material | undefined {
  if (!material) {
    return undefined;
  }
  if (material instanceof uiMaterial.ImmersiveMaterial) {
    return uiMaterial.convertToECSubMaterial(material);
  }
  return material;
}

@ObservedV2
export class ToolBarV2SymbolGlyph {
  @Trace
  public normal: SymbolGlyphModifier;
  @Trace
  public activated?: SymbolGlyphModifier;

  constructor(options: ToolBarV2SymbolGlyphOptions) {
    this.normal = options.normal;
    this.activated = options.activated;
  }
}

export interface ToolBarV2SymbolGlyphOptions {
  normal: SymbolGlyphModifier;
  activated?: SymbolGlyphModifier;
}

class ButtonGestureModifier implements GestureModifier {
  public static readonly longPressTime: number = 500;
  public static readonly minFontSize: number = 1.75;
  public gestureCallBack?: (event: UIGestureEvent) => void = undefined;

  applyGesture(event: UIGestureEvent): void {
    this.gestureCallBack?.(event);
  }
}

@ObservedV2
export class ToolBarV2ItemText {
  @Trace
  public text: ResourceStr;
  @Trace
  public color?: ColorMetrics = ColorMetrics.resourceColor($r('sys.color.font_primary'));
  @Trace
  public activatedColor?: ColorMetrics = ColorMetrics.resourceColor($r('sys.color.font_emphasize'));

  constructor(options: ToolBarV2ItemTextOptions) {
    this.text = options.text;
    this.color = options.color;
    this.activatedColor = options.activatedColor;
  }
}

export interface ToolBarV2ItemTextOptions {
  text: ResourceStr;
  color?: ColorMetrics;
  activatedColor?: ColorMetrics;
}

@ObservedV2
export class ToolBarV2ItemImage {
  @Trace
  public src: ResourceStr;
  @Trace
  public color?: ColorMetrics = undefined;
  @Trace
  public activatedColor?: ColorMetrics = undefined;

  constructor(options: ToolBarV2ItemImageOptions) {
    this.src = options.src;
    this.color = options.color;
    this.activatedColor = options.activatedColor;
  }
}

export declare type ToolBarV2ItemIconType = ToolBarV2ItemImage | ToolBarV2SymbolGlyph;

export interface ToolBarV2ItemImageOptions {
  src: ResourceStr;
  color?: ColorMetrics;
  activatedColor?: ColorMetrics;
}

export type ToolBarV2ItemAction = (index: number) => void;

@ObservedV2
export class ToolBarV2Item {
  @Trace
  public content: ToolBarV2ItemText = new ToolBarV2ItemText({ text: '' });
  @Trace
  public action?: (index: number) => void = undefined;
  @Trace
  public icon?: ToolBarV2ItemIconType = undefined;
  @Trace
  public state?: ToolBarV2ItemState = 1;
  @Trace
  public accessibilityText?: ResourceStr = '';
  @Trace
  public accessibilityDescription?: ResourceStr = '';
  @Trace
  public accessibilityLevel?: string = 'auto';
  // item background, not exported
  @Trace
  public backgroundColor: ResourceColor = Color.Transparent;

  constructor(options: ToolBarV2ItemOptions) {
    this.content = options.content;
    this.action = options.action;
    this.icon = options.icon;
    this.state = options.state;
    this.accessibilityText = options.accessibilityText;
    this.accessibilityDescription = options.accessibilityDescription;
    this.accessibilityLevel = options.accessibilityLevel;
  }

  @Computed
  get symbol(): ToolBarV2SymbolGlyph | undefined {
    if (this.icon instanceof ToolBarV2SymbolGlyph) {
      return this.icon;
    }
    return undefined;
  }

  @Computed
  get image(): ToolBarV2ItemImage | undefined {
    if (!(this.icon instanceof ToolBarV2SymbolGlyph)) {
      return this.icon;
    }
    return undefined;
  }
}

export interface ToolBarV2ItemOptions {
  content: ToolBarV2ItemText;
  action?: (index: number) => void;
  icon?: ToolBarV2ItemIconType;
  state?: ToolBarV2ItemState;
  accessibilityText?: ResourceStr;
  accessibilityDescription?: ResourceStr;
  accessibilityLevel?: string;
}

export interface ToolBarV2PaddingOptions {
  mainAxisStart?: LengthMetrics;
  mainAxisEnd?: LengthMetrics;
}

@ObservedV2
export class ToolBarV2ItemGroupStyle {
  @Trace
  public placement?: ToolBarV2ItemPlacement;
  @Trace
  public space?: LengthMetrics;
  @Trace
  public backgroundColor?: ColorMetrics;
  @Trace
  public padding?: ToolBarV2PaddingOptions;
  @Trace
  public borderRadius?: LengthMetrics;
  @Trace
  public borderWidth?: LengthMetrics;
  @Trace
  public borderColor?: ColorMetrics;
  @Trace
  public stateEffect?: boolean;

  constructor(init?: ToolBarV2ItemGroupStyleOptions) {
    this.placement = init?.placement;
    this.space = init?.space;
    this.backgroundColor = init?.backgroundColor;
    this.padding = init?.padding;
    this.borderRadius = init?.borderRadius;
    this.borderWidth = init?.borderWidth;
    this.borderColor = init?.borderColor;
    this.stateEffect = init?.stateEffect;
  }
}

export interface ToolBarV2ItemGroupStyleOptions {
  placement?: ToolBarV2ItemPlacement;
  space?: LengthMetrics;
  backgroundColor?: ColorMetrics;
  padding?: ToolBarV2PaddingOptions;
  borderRadius?: LengthMetrics;
  borderWidth?: LengthMetrics;
  borderColor?: ColorMetrics;
  stateEffect?: boolean;
}

interface ToolBarV2ItemGroupOptions {
  placement?: ToolBarV2ItemPlacement;
  items?: AdvancedToolBarV2Item[];
  space?: LengthMetrics;
  style?: ToolBarV2ItemGroupStyle;
}

@ObservedV2
class ToolBarV2ItemGroup {
  @Trace
  public placement?: ToolBarV2ItemPlacement;
  @Trace
  public items: AdvancedToolBarV2Item[];
  @Trace
  public space?: LengthMetrics;
  @Trace
  public style?: ToolBarV2ItemGroupStyle;

  constructor(options?: ToolBarV2ItemGroupOptions) {
    this.placement = options?.placement;
    this.items = options?.items ?? [];
    this.space = options?.space;
    this.style = options?.style;
  }
}

@ObservedV2
export class AdvancedToolBarV2Item extends ToolBarV2Item {
  @Trace
  public builder?: CustomBuilder;
  @Trace
  public titleConfigs?: ToolBarV2TitleConfigs;
  @Trace
  public placement?: ToolBarV2ItemPlacement;
  /**
   * 收纳优先级：<= 0 恒收纳；> 0 时数值越大越晚被收纳，没有上限。
   * 不存在“设到某个值就永久显示”的约定，需要某一项尽量常驻请给一个足够大的值。
   * 未设置或非法值按默认优先级处理。
   */
  @Trace
  public displayPriority?: number;
  @Trace
  public activatedBackgroundColor?: ColorMetrics;
  @Trace
  public id?: string;
  @Trace
  public itemSize?: Size;
  @Trace
  public isShowSeparator?: boolean;
  @Trace
  public isShowText?: boolean;
  @Trace
  public isShowOverflowMenu?: boolean;
  @Trace
  public groupID?: string;
  @Trace
  public groupStyle?: ToolBarV2ItemGroupStyle;
  public onStructureChange?: () => void = undefined;

  constructor(options: AdvancedToolBarV2ItemParams) {
    super({
      content: options.content,
      action: options.action,
      icon: options.icon,
      state: options.state,
      accessibilityText: options.accessibilityText,
      accessibilityDescription: options.accessibilityDescription,
      accessibilityLevel: options.accessibilityLevel,
    });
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

  @Monitor('groupID')
  onGroupIDChange(monitor: IMonitor): void {
    this.onStructureChange?.();
  }

  @Monitor('groupStyle')
  onGroupStyleChange(monitor: IMonitor): void {
    this.onStructureChange?.();
  }

  @Monitor('titleConfigs')
  onTitleConfigsChange(monitor: IMonitor): void {
    this.onStructureChange?.();
  }

  @Monitor('displayPriority')
  onDisplayPriorityChange(monitor: IMonitor): void {
    this.onStructureChange?.();
  }

  // 以下字段都会改变 item 的占位（主轴/交叉轴），必须触发重新折叠，
  // 否则动态切换后布局会停在旧的收纳结果上，出现区域互相重叠
  @Monitor('isShowText')
  onShowTextChange(monitor: IMonitor): void {
    this.onStructureChange?.();
  }

  @Monitor('isShowSeparator')
  onShowSeparatorChange(monitor: IMonitor): void {
    this.onStructureChange?.();
  }

  @Monitor('itemSize')
  onItemSizeChange(monitor: IMonitor): void {
    this.onStructureChange?.();
  }

  @Monitor('placement')
  onPlacementChange(monitor: IMonitor): void {
    this.onStructureChange?.();
  }

  @Monitor('isShowOverflowMenu')
  onShowOverflowMenuChange(monitor: IMonitor): void {
    this.onStructureChange?.();
  }

  isActivated(): boolean {
    return this.state === ToolBarV2ItemState.ACTIVATE;
  }

  isAdvOverflowTrigger(): boolean {
    return this.isShowOverflowMenu === true;
  }
}

export interface AdvancedToolBarV2ItemParams extends ToolBarV2ItemOptions {
  builder?: CustomBuilder;
  titleConfigs?: ToolBarV2TitleConfigs;
  placement?: ToolBarV2ItemPlacement;

  /** 收纳优先级：<= 0 恒收纳；> 0 时越大越晚收纳，无上限（不存在“设了就永久显示”） */
  displayPriority?: number;
  activatedBackgroundColor?: ColorMetrics;
  id?: string;
  itemSize?: Size;
  isShowSeparator?: boolean;
  isShowText?: boolean;
  isShowOverflowMenu?: boolean;
  groupID?: string;
  groupStyle?: ToolBarV2ItemGroupStyle;
}

export interface ToolBarV2OverflowMenuStyle {
  font?: Font;
  fontColor?: ColorMetrics;
  radius?: Dimension | BorderRadiuses;
  menuItemDivider?: DividerStyleOptions;
  menuItemGroupDivider?: DividerStyleOptions;
}

@ObservedV2
export class ToolBarV2TitleStyle {
  @Trace
  public fontSize?: LengthMetrics;
  @Trace
  public fontColor?: ColorMetrics;
  @Trace
  public fontWeight?: FontWeight;
  @Trace
  public minLength?: LengthMetrics;

  constructor(init?: ToolBarV2TitleStyleOptions) {
    this.fontSize = init?.fontSize;
    this.fontColor = init?.fontColor;
    this.fontWeight = init?.fontWeight;
    this.minLength = init?.minLength;
  }
}

export interface ToolBarV2TitleStyleOptions {
  fontSize?: LengthMetrics;
  fontColor?: ColorMetrics;
  fontWeight?: FontWeight;
  minLength?: LengthMetrics;
}

@ObservedV2
export class ToolBarV2TitleConfigs {
  @Trace
  public content: ResourceStr;
  @Trace
  public subTitleContent?: ResourceStr;
  @Trace
  public placement?: ToolBarV2ItemPlacement;
  @Trace
  public visible?: boolean;
  @Trace
  public style?: ToolBarV2TitleStyle;
  @Trace
  public subTitleStyle?: ToolBarV2TitleStyle;
  // 内部通知：titleConfigs 的字段被就地修改时，让 ToolBarV2 重新测量标题宽度/重新布局
  onChange?: () => void;

  @Monitor('content', 'subTitleContent', 'style', 'placement', 'visible', 'subTitleStyle')
  onTitleConfigFieldChange(monitor: IMonitor): void {
    this.onChange?.();
  }

  constructor(init?: ToolBarV2TitleOptions) {
    this.content = init?.content ?? '';
    this.subTitleContent = init?.subTitleContent;
    this.placement = init?.placement;
    this.visible = init?.visible;
    this.style = init?.style;
    this.subTitleStyle = init?.subTitleStyle;
  }
}

export interface ToolBarV2TitleOptions {
  content?: ResourceStr;
  subTitleContent?: ResourceStr;
  placement?: ToolBarV2ItemPlacement;
  visible?: boolean;
  style?: ToolBarV2TitleStyle;
  subTitleStyle?: ToolBarV2TitleStyle;
}

@ObservedV2
export class ToolBarV2StyleConfigs {
  @Trace
  public padding?: ToolBarV2PaddingOptions;
  @Trace
  public backgroundColor?: ColorMetrics;
  @Trace
  public backgroundBlurStyle?: BlurStyle;
  @Trace
  public systemBackgroundMaterial?: uiMaterial.Material;
  @Trace
  public systemMaterialStyle?: ToolBarV2MaterialStyle = ToolBarV2MaterialStyle.NONE;
  @Trace
  public groupSpace?: LengthMetrics;
  @Trace
  public itemSize?: Size;
  @Trace
  public fontSize?: LengthMetrics;
  @Trace
  public borderWidth?: LengthMetrics;
  @Trace
  public borderColor?: ColorMetrics;
  @Trace
  public borderRadius?: LengthMetrics;
  @Trace
  public stateEffect?: boolean;

  constructor(init?: ToolBarV2StyleOptions) {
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
}

export interface ToolBarV2StyleOptions {
  padding?: ToolBarV2PaddingOptions;
  backgroundColor?: ColorMetrics;
  backgroundBlurStyle?: BlurStyle;
  systemBackgroundMaterial?: uiMaterial.Material;
  systemMaterialStyle?: ToolBarV2MaterialStyle;
  groupSpace?: LengthMetrics;
  itemSize?: Size;
  fontSize?: LengthMetrics;
  borderWidth?: LengthMetrics;
  borderColor?: ColorMetrics;
  borderRadius?: LengthMetrics;
  stateEffect?: boolean;
}

export enum ToolBarV2ResizeMode {
  NONE = 0,
  ENABLED = 1,
  START_PREFERRED = 2,
  END_PREFERRED = 3
}

export interface ToolBarV2ResizeOptions {
  leading?: ToolBarV2ResizeMode;
  main?: ToolBarV2ResizeMode;
  trailing?: ToolBarV2ResizeMode;
}

@ObservedV2
export class ToolBarV2ResizeConfigs {
  @Trace
  public leading?: ToolBarV2ResizeMode;
  @Trace
  public main?: ToolBarV2ResizeMode;
  @Trace
  public trailing?: ToolBarV2ResizeMode;

  constructor(init?: ToolBarV2ResizeOptions) {
    this.leading = init?.leading;
    this.main = init?.main;
    this.trailing = init?.trailing;
  }
}

// 主/交叉轴长度变更监听接口：支持多个 ToolBarV2 共享同一 modifier
// 拆为 prepare（先关溢出菜单）/ sync（写值后同步布局）/ runAnimated（包一层 animateTo）三段协作
interface AdvAxisLengthListener {
  prepare: () => boolean;
  sync: (source: AdvancedToolBarV2Modifier) => void;
  runAnimated: (action: () => void) => boolean;
}

class AdvMarginFrameCallback extends FrameCallback {
  private onFrameAction: () => void;

  constructor(onFrameAction: () => void) {
    super();
    this.onFrameAction = onFrameAction;
  }

  onFrame(_frameTimeInNano: number): void {
    this.onFrameAction();
  }
}

@ObservedV2
export class AdvancedToolBarV2Modifier {
  @Trace
  public mainAxisLengthValue?: LengthMetrics = LengthMetrics.percent(1);
  @Trace
  public crossAxisLengthValue?: LengthMetrics;
  @Trace
  public directionValue: Axis = Axis.Horizontal;
  @Trace
  public styleConfigsValue?: ToolBarV2StyleConfigs;
  @Trace
  public overflowMenuStyleValue?: ToolBarV2OverflowMenuStyle;
  @Trace
  public resizeConfigsValue?: ToolBarV2ResizeConfigs;
  private axisLengthListeners: AdvAxisLengthListener[] = [];

  public addAxisLengthListener(listener: AdvAxisLengthListener): void {
    if (!this.axisLengthListeners.includes(listener)) {
      this.axisLengthListeners.push(listener);
    }
  }

  public removeAxisLengthListener(listener: AdvAxisLengthListener): void {
    const index = this.axisLengthListeners.indexOf(listener);
    if (index >= 0) {
      this.axisLengthListeners.splice(index, 1);
    }
  }

  // 任一监听者此前开着溢出菜单时直接同步执行 run()，否则由首个接受动画的监听者用 animateTo 包裹统一生效
  private notifyAxisLengthChange(apply: () => void): void {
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
    const run = (): void => {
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

  private static isSameLengthMetrics(a?: LengthMetrics, b?: LengthMetrics): boolean {
    if (a === b) {
      return true;
    }
    if (a === undefined || b === undefined) {
      return false;
    }
    return a.unit === b.unit && a.value === b.value;
  }

  mainAxisLength(value: LengthMetrics): AdvancedToolBarV2Modifier {
    if (AdvancedToolBarV2Modifier.isSameLengthMetrics(this.mainAxisLengthValue, value)) {
      return this;
    }
    this.notifyAxisLengthChange(() => {
      this.mainAxisLengthValue = value;
    });
    return this;
  }

  crossAxisLength(value: LengthMetrics): AdvancedToolBarV2Modifier {
    if (AdvancedToolBarV2Modifier.isSameLengthMetrics(this.crossAxisLengthValue, value)) {
      return this;
    }
    this.notifyAxisLengthChange(() => {
      this.crossAxisLengthValue = value;
    });
    return this;
  }

  direction(value: Axis): AdvancedToolBarV2Modifier {
    this.directionValue = value;
    return this;
  }

  style(styleConfigs: ToolBarV2StyleConfigs): AdvancedToolBarV2Modifier {
    this.styleConfigsValue = styleConfigs;
    return this;
  }

  overflowMenuStyle(menuStyle: ToolBarV2OverflowMenuStyle): AdvancedToolBarV2Modifier {
    this.overflowMenuStyleValue = menuStyle;
    return this;
  }

  resizeConfigs(configs: ToolBarV2ResizeConfigs): AdvancedToolBarV2Modifier {
    this.resizeConfigsValue = configs;
    return this;
  }
}

@ObservedV2
export class ToolBarV2Modifier implements AttributeModifier<ColumnAttribute> {
  @Trace
  public backgroundColorValue?: ResourceColor = $r('sys.color.ohos_id_color_toolbar_bg');
  @Trace
  public heightValue?: LengthMetrics = LengthMetrics.vp(DEFAULT_TOOLBAR_HEIGHT);
  @Trace
  public stateEffectValue?: boolean = true;
  @Trace
  public paddingValue?: LengthMetrics = LengthMetrics.resource($r('sys.float.padding_level12'));

  applyNormalAttribute(instance: ColumnAttribute): void {
    instance.backgroundColor(this.backgroundColorValue ?? $r('sys.color.ohos_id_color_toolbar_bg'));
  }

  public backgroundColor(backgroundColor: ColorMetrics): ToolBarV2Modifier {
    this.backgroundColorValue = backgroundColor.color;
    return this;
  }

  public height(height: LengthMetrics): ToolBarV2Modifier {
    this.heightValue = height;
    return this;
  }

  public stateEffect(stateEffect: boolean): ToolBarV2Modifier {
    this.stateEffectValue = stateEffect;
    return this;
  }

  public padding(padding: LengthMetrics): ToolBarV2Modifier {
    this.paddingValue = padding;
    return this;
  }
}

@ObservedV2
class ToolBarV2Theme {
  @Trace
  public iconPrimaryColor: ResourceColor = $r('sys.color.icon_primary');
  @Trace
  public iconActivePrimaryColor: ResourceColor = $r('sys.color.icon_emphasize');
  @Trace
  public iconOnPrimaryColor: ResourceColor = $r('sys.color.icon_on_primary');
  @Trace
  public fontPrimaryColor: ResourceColor = $r('sys.color.font_primary');
  @Trace
  public fontActivatedPrimaryColor: ResourceColor = $r('sys.color.font_emphasize');
  @Trace
  public fontSecondaryColor: ResourceColor = $r('sys.color.font_secondary');
}

interface AdvPriorityEntry {
  item: AdvancedToolBarV2Item;
  index: number;
  priority: number;
}

// 溢出菜单分组：仅当调用方配置了 menuItemGroupDivider 时才用 MenuItemGroup 渲染，
// 否则分组容器会叠加组标题/组尾分割线，观感与普通分隔线不一致
interface AdvOverflowMenuGroup {
  key: string;
  groupId?: string;
  items: AdvancedToolBarV2Item[];
}

// 布局重排曲线：与收纳动效分开，避免位移和缩放抢同一条曲线
function advLayoutCurve(): ICurve {
  return curves.interpolatingSpring(0, 1, ADV_LAYOUT_SPRING_STIFFNESS, ADV_LAYOUT_SPRING_DAMPING);
}

// 收纳/返场过渡：节点被摘除或插入时按弹簧曲线播放。
// 关键：过渡不脱离布局流——节点一被删除就把位置让出来，其余项由 228/22 的布局弹簧补位，
// 因此不会出现“幽灵悬浮在其他 item 之上”的问题。
function advItemTransition(): TransitionEffect {
  const effect = TransitionEffect.scale({ x: ADV_ITEM_SCALE_MIN, y: ADV_ITEM_SCALE_MIN })
    .animation({
      curve: curves.trailOptimizedInterpolatingSpring(0, 1, ADV_ITEM_SPRING_STIFFNESS, ADV_ITEM_SPRING_DAMPING,
        TRAIL_OPTIMIZATION),
      duration: ADV_ITEM_SPRING_DURATION,
    })
    .combine(
      TransitionEffect.OPACITY.animation({
        curve: curves.trailOptimizedInterpolatingSpring(0, 1, ADV_ITEM_OPACITY_SPRING_STIFFNESS,
          ADV_ITEM_OPACITY_SPRING_DAMPING, TRAIL_OPTIMIZATION),
        duration: ADV_ITEM_SPRING_DURATION,
      })
    );
  return TransitionEffect.asymmetric(effect, effect);
}

interface AdvZoneMetrics {
  leading: number;
  main: number;
  trailing: number;
  titleTextWidth: number;
}

type AdvancedToolBarV2Entry = AdvancedToolBarV2Item | ToolBarV2ItemGroup;

//=====参数规范化=====
class ToolBarParamUtils {
  static getEffectivePlacement(placement: ToolBarV2ItemPlacement | undefined,
    defaultPlacement: ToolBarV2ItemPlacement = ToolBarV2ItemPlacement.MAIN): ToolBarV2ItemPlacement {
    if (placement === ToolBarV2ItemPlacement.MAIN || placement === ToolBarV2ItemPlacement.LEADING ||
      placement === ToolBarV2ItemPlacement.TRAILING) {
      return placement;
    }
    return defaultPlacement;
  }

  static normalizeAdvAreaResizeMode(mode?: ToolBarV2ResizeMode,
    defaultMode: ToolBarV2ResizeMode = ToolBarV2ResizeMode.NONE): ToolBarV2ResizeMode {
    if (mode === ToolBarV2ResizeMode.ENABLED ||
      mode === ToolBarV2ResizeMode.START_PREFERRED ||
      mode === ToolBarV2ResizeMode.END_PREFERRED) {
      return mode;
    }
    return defaultMode;
  }
}

/**
 * 内部 bridge 接口，由容器侧实现并通过 @Provider 注入。
 * 跨 SO 时各模块独立定义此接口，运行时按对象引用匹配，不共享 class 定义。
 *
 * Modifier accessor 系列方法由 ToolBarV2 侧注册，容器侧间接读写 modifier 内部 @Trace 字段
 * （d.ts 不暴露这些字段，跨 SO 时只能通过 bridge 间接访问）。
 */
interface IToolBarBridge {
  //-----直通的状态变量-----
  directionValue?: Axis;
  isFixedState?: boolean;
  isTopVertical?: boolean;

  //悬浮球相关:
  buoyMinimized?: boolean;
  buoyDragging?: boolean;
  buoySizeVp?: number;
  buoyIconSize?: LengthMetrics;
  buoyIcon?: ResourceStr;
  buoySymbolModifier?: SymbolGlyphModifier;
  buoyIconColor?: ColorMetrics;
  buoyText?: ResourceStr;
  buoyTextColor?: ColorMetrics;
  buoyBuilder?: () => void;
  buoyHasBuilder?: boolean;

  //动效相关:
  animScaleX?: number;
  animScaleY?: number;

  //-----方法属性-----
  onAccessorReady?: () => void;

  //事件回调类（注册给ToolBarV2调用以通知ToolBarContainer的）:
  onDragStart?: () => void;
  onDragUpdate?: (offsetX: number, offsetY: number) => void;
  onDragEnd?: (offsetX: number, offsetY: number) => void;
  onDragCancel?: () => void;
  onBuoyTap?: () => void;
  onGroupResizeEnd?: () => void;
  onAxisConfigChange?: () => void;

  //控制类（调用来控制ToolBarV2的）:
  setGroupFade?: (active: boolean) => void;
  setDirection?: (dir: number) => void;
  getEffectiveMainAxisVp?: () => number;
  getEffectiveCrossAxisVp?: () => number;
  setConstraintMaxSize?: (maxWidth?: number, maxHeight?: number) => void;
  setAdvAreaAlign?: (placement: ToolBarV2ItemPlacement) => void;
  updateComputedAdvAreaRects?: (mainRef?: number, crossRef?: number) => void;
  isResizing?: () => boolean;
  stopResize?: () => void;
  closeOverflowMenu?: () => void;

  //-----提供给ToolBarV2用的方法-----
  setAreaRect(placement: number, x: number, y: number, w: number, h: number): void;

  clearAreaRect(placement: number): void;

  setResizeHandleRect(placement: number, isStart: boolean, x: number, y: number, w: number, h: number): void;

  clearResizeHandleRect(placement: number, isStart: boolean): void;

  clearAllResizeHandleRects(): void;
}

//=====悬浮球相关=====
class ToolBarBuoyUtils {
  static getBuoyDragScale(h: number): number {
    if (h <= 40) {
      return 1.35;
    }
    if (h <= 72) {
      return 1.35 - (h - 40) / 32 * 0.35;
    }
    return 72 / h;
  }
}

@ObservedV2
class ToolBarBuoyContext {
  @Trace advEntries: Array<AdvancedToolBarV2Entry> = [];
  private advBuoyEntry?: AdvancedToolBarV2Entry = undefined; //悬浮球是哪个组/单独项变成的
  private isItemHidden: (item: AdvancedToolBarV2Item) => boolean;
  private bridge?: IToolBarBridge;

  constructor(isItemHidden: (item: AdvancedToolBarV2Item) => boolean, bridge?: IToolBarBridge) {
    this.bridge = bridge;
    this.isItemHidden = isItemHidden;
  }

  updateOnTouchEntry(entry: AdvancedToolBarV2Entry) {
    this.advBuoyEntry = entry;
  }

  hasCustomBuoyContent(): boolean {
    return this.bridge?.buoyIcon !== undefined ||
      this.bridge?.buoySymbolModifier !== undefined ||
      this.bridge?.buoyHasBuilder === true;
  }

  private checkBuoyEntryValid() {
    for (let i = 0; i < this.advEntries.length; i++) {
      if (this.advEntries[i] === this.advBuoyEntry) {
        return;
      }
    }
    this.advBuoyEntry = undefined;
  }

  private isGroupHidden(group: ToolBarV2ItemGroup): boolean {
    for (let i = 0; i < group.items.length; i++) {
      if (!this.isItemHidden(group.items[i])) {
        return false;
      }
    }
    return true;
  }

  private isEntryHidden(entry: AdvancedToolBarV2Entry): boolean {
    if (entry instanceof ToolBarV2ItemGroup) {
      return this.isGroupHidden(entry);
    } else {
      return this.isItemHidden(entry);
    }
  }

  private isEntryActivated(entry: AdvancedToolBarV2Entry): boolean {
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

  public getBuoyRepresentativeEntry(): AdvancedToolBarV2Entry | undefined {
    this.checkBuoyEntryValid();
    if (this.advBuoyEntry !== undefined) {
      if (!this.isEntryHidden(this.advBuoyEntry)) {
        return this.advBuoyEntry;
      }
    }
    //如果没有操作过的项，回退到从全局中找
    let firstEntry: AdvancedToolBarV2Entry | undefined = undefined;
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

  public getBuoyGroupRepresentativeItem(group: ToolBarV2ItemGroup): AdvancedToolBarV2Item | undefined {
    if (this.hasCustomBuoyContent()) {
      return undefined;
    }
    let firstItem: AdvancedToolBarV2Item | undefined = undefined;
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

  public getBuoyRepresentativeItem(): AdvancedToolBarV2Item | undefined {
    const entry = this.getBuoyRepresentativeEntry();
    if (!(entry instanceof ToolBarV2ItemGroup)) {
      return entry;
    }
    return this.getBuoyGroupRepresentativeItem(entry);
  }

  public isBuoyEntry(entry: AdvancedToolBarV2Entry): boolean {
    return this.getBuoyRepresentativeEntry() === entry;
  }
}

@ComponentV2
struct BuoyCustomBuilderHost {
  @Require
  @BuilderParam
  content: () => void;

  build() {
    Stack() {
      this.content()
    }
    .width('100%')
    .height('100%')
    .alignContent(Alignment.Center)
  }
}

@ObservedV2
class ToolBarAnimationContext {
}

@ComponentV2
export struct ToolBarV2 {
  @Require @Param
  toolBarList: ToolBarV2Item[]; //注意，advanced模式下不要直接读这个，而是读advEntries
  @Param
  activatedIndex?: number = -1;
  @Param
  dividerModifier?: DividerModifier = new DividerModifier();
  @Param
  toolBarModifier?: ToolBarV2Modifier =
    new ToolBarV2Modifier()
      .padding(LengthMetrics.resource($r('sys.float.padding_level12')))
      .stateEffect(true)
      .height(LengthMetrics.vp(DEFAULT_TOOLBAR_HEIGHT));
  @Param
  advancedToolBarModifier?: AdvancedToolBarV2Modifier = undefined;
  @Consumer('__ToolBarContainerBridge')
  bridge?: IToolBarBridge = undefined;
  @Local
  advAreaOverallAlign: ToolBarV2ItemPlacement = ToolBarV2ItemPlacement.MAIN;
  @Local
  localActivatedIndex: number = -1;
  @Local
  menuContent: MenuController[] = [];
  @Local
  fontSize: number = 1;
  @Local
  theme: ToolBarV2Theme = new ToolBarV2Theme();
  @Local
  isAdvancedMode: boolean = false;
  @Local
  advMainAxisSize: number = 0;
  @Local
  advHoveredItems: Set<AdvancedToolBarV2Item> = new Set();
  // 进/退场过渡三组集合（Items 对应组内子项，Entries 对应区域级组/独立项）：
  // 1) advEnteringMargin*：新出现节点首帧先以折叠态（负半宽 margin、scale 0、opacity 0）挂载，两帧后释放触发展开动画
  // 2) advExiting*：待消失节点先切折叠态（负半宽 margin、scale 0）并保持挂载，由布局弹簧收回空间
  // 3) advExitingFaded*：由独立 300ms EaseOut 动画置位，驱动 opacity 淡出到 0，结束后统一卸载
  @Local
  advEnteringMarginItems: Set<AdvancedToolBarV2Item> = new Set();
  @Local
  advEnteringMarginEntries: Set<AdvancedToolBarV2Entry> = new Set();
  @Local
  advExitingItems: Set<AdvancedToolBarV2Item> = new Set();
  @Local
  advExitingEntries: Set<AdvancedToolBarV2Entry> = new Set();
  @Local
  advExitingFadedItems: Set<AdvancedToolBarV2Item> = new Set();
  @Local
  advExitingFadedEntries: Set<AdvancedToolBarV2Entry> = new Set();
  @Local
  advTitleConfigs: ToolBarV2TitleConfigs | undefined = undefined;
  @BuilderParam
  itemContentBuilder?: CustomBuilder;
  @Local
  advEntries: Array<AdvancedToolBarV2Entry> = [];
  // 条目实例变化计数，并入 ForEach key：列表被整体替换时子节点必须重建（见 buildAdvEntries）
  @Local
  advEntriesRevision: number = 0;
  advWrappedItems: Map<ToolBarV2Item, AdvancedToolBarV2Item> = new Map();
  @Local
  advHiddenItems: AdvancedToolBarV2Item[] = [];
  @Local
  advVisibilityRevision: number = 0;
  @Local
  advTitleRenderWidth: number = 0;
  @Local
  advMainFlowOffset: number = 0;
  @Local
  advMainClamped: boolean = false;
  private advRenderMetricsCache?: AdvZoneMetrics;
  private advRenderMetricsKey: string = '';
  @Local
  constraintMaxWidth: number | undefined = undefined;
  @Local
  constraintMaxHeight: number | undefined = undefined;
  @Local
  advAreaManualMainSizes: Map<ToolBarV2ItemPlacement, number> = new Map();
  @Local
  advAreaResizePlacement?: ToolBarV2ItemPlacement = undefined;
  @Local
  advAreaResizeIsStart: boolean = false;
  private advAreaResizeStartSize: number = 0;
  private advAreaResizeLimitedByToolbar: boolean = false;
  private advAreaResizeBoundsCache: Map<ToolBarV2ItemPlacement, [number, number]> = new Map();
  private advAreaResizeBoundsKey: string = '';
  @Local
  advTitleGone: boolean = false;
  @Local
  advTitleBlur: number = 0;
  @Local
  advTitleOpacity: number = 1;
  // 标题可见性过渡只在“可见值真的变化”时播放
  private advTitleVisibleApplied: boolean = false;
  private advTitleVisibleValue: boolean = true;
  // 初始化时按分组数量一次性决定是否启用 EC（EffectComponent）材质：
  // 只有 1 个分组时无多组联动收益、不用 EC；分组数 > 1 且材质支持时才用
  private advEffectComponentEnabled: boolean = false;
  private advEffectComponentDecided: boolean = false;
  @Local
  private advOverflowMenuShowItem: AdvancedToolBarV2Item | undefined = undefined;
  // 记录溢出菜单是否打开：菜单开启期间溢出按钮若需消失，跳过退场动画直接卸载，避免与菜单关闭冲突
  @Local
  private advOverflowMenuOpen: boolean = false;
  @Local
  private layoutDirectionRtl: boolean = false;
  private sysConfigUpdatedCallback: systemConfiguration.UpdatedCallback = {
    onLanguageUpdated: (language: string) => {
      this.layoutDirectionRtl = i18n.isRTL(language);
    }
  };

  private closeAdvOverflowMenu() {
    // onWillDisappear 与 bridge.closeOverflowMenu（命令式 minimize 等）均走此入口，统一复位打开标记
    this.advOverflowMenuOpen = false;
    if (this.advOverflowMenuShowItem !== undefined) {
      this.advOverflowMenuShowItem = undefined;
    }
  }

  @Computed
  get advPlainItemsSyncKey(): string {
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
          const src = (icon as ToolBarV2ItemImage).src;
          iconKey = typeof src === 'string' ? `image:${src}` : `res:${src.id ?? ''}`;
        }
      }
      key += `${i}|${raw.state}|${raw.action !== undefined}|${raw.accessibilityText ?? ''}|` +
        `${raw.accessibilityDescription ?? ''}|${raw.accessibilityLevel ?? ''}|` +
        `${raw.content?.text ?? ''}|${iconKey};`;
    }
    return key;
  }

  private updateFromToolBarV2Item(wrapped: AdvancedToolBarV2Item, raw: ToolBarV2Item) {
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

  @Monitor('advPlainItemsSyncKey')
  onAdvPlainItemsSync(): void {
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

  @Computed
  get advTitleVisible(): boolean {
    return this.advTitleConfigs?.visible ?? true;
  }

  @Monitor('advTitleVisible')
  onAdvTitleVisibleComputedChange(): void {
    this.onAdvTitleVisibleChange();
  }

  buoyContext: ToolBarBuoyContext = new ToolBarBuoyContext((item: AdvancedToolBarV2Item): boolean => {
    if (item.isAdvOverflowTrigger() && this.advHiddenItems.length === 0) {
      return true;
    }
    return this.isAdvItemHidden(item);
  }, this.bridge);
  @Local advGroupFadeProgress: number = 1;
  private advGroupFadeTarget: boolean = false;
  private advGroupFadeInitialized: boolean = false;
  @Local advBuoyItemFadeProgress: number = 1;
  // 出现/隐藏过渡的延迟启动定时器：起始态渲染一帧后再播动画
  private advTitleShowTimer: number = -1;
  private advTitleHideTimer: number = -1;
  private advTitleTransitionVersion: number = 0;
  private attachedAdvModifier?: AdvancedToolBarV2Modifier = undefined;
  private lastSyncedMainAxis?: LengthMetrics = undefined;
  private lastSyncedCrossAxis?: LengthMetrics = undefined;
  // 标记当前是否处于 runAxisConfigAnimated 的 animateTo 事务内，以及该事务是否新增了退场项
  private advAxisConfigAnimating: boolean = false;
  private advAxisConfigAddedExiting: boolean = false;
  // 首次预算稳定后置 true：避免初始挂载阶段触发进/退场过渡动画（modifier 主动改轴长时例外）
  private advInitialSettled: boolean = false;
  // 版本号守卫：屏蔽被新一轮变更或清空覆盖掉的过期帧回调 / 退场 onFinish 回调
  private advEnteringMarginToken: number = 0;
  private advExitingToken: number = 0;
  // 记录上次提交后实际可见的溢出按钮，供 updateAdvEnteringMargins 判定变前是否渲染
  private advPrevOverflowVisible: Set<AdvancedToolBarV2Item> = new Set();
  private axisLengthListener: AdvAxisLengthListener = {
    prepare: (): boolean => this.prepareAxisConfigChange(),
    sync: (source: AdvancedToolBarV2Modifier): void => {
      this.syncAxisConfigChange(source);
    },
    runAnimated: (action: () => void): boolean => this.runAxisConfigAnimated(action),
  };
  // title 承载在 item 上：记录它的声明下标与实例，渲染时按声明顺序插入所属 zone
  private advTitleDeclIndex: number = -1;
  private advTitleDeclItem: AdvancedToolBarV2Item | undefined = undefined;
  private advTitleNaturalWidth: number = 0;
  private advIsComputingVisibility: boolean = false;
  private advTitleSignature: string = '';
  private advItemOriginalIndex: Map<AdvancedToolBarV2Item, number> = new Map();
  private itemCardTextMaxLine: number = 1;
  private itemDialogId?: number = undefined;
  private isFollowSystem: boolean = false;
  private maxFontSizeScale: number = 3.2;
  private moreItem: ToolBarV2Item = new ToolBarV2Item({
    content: new ToolBarV2ItemText({
      text: $r('sys.string.ohos_toolbar_more'),
    }),
    icon: new ToolBarV2ItemImage({
      src: PUBLIC_MORE
    })
  })
  private moreText: Resource = $r('sys.string.ohos_toolbar_more');

  @Computed
  get menus(): MenuController[] {
    this.menuContent = [];
    this.toolBarList.forEach((value: ToolBarV2Item, index: number) => {
      if (index >= TOOLBAR_MAX_LENGTH - 1) {
        this.menuContent.push({
          value: this.toolBarList[index].content.text,
          action: () => {
            let callback: ToolBarV2ItemAction | undefined = this.toolBarList[index].action;
            if (callback) {
              callback(index);
            }
          },
          enabled: this.toolBarList[index].state !== ToolBarV2ItemState.DISABLE,
        });
      }
    })
    return this.menuContent;
  }

  @Monitor('activatedIndex')
  onActivateIndexChange(monitor: IMonitor) {
    this.localActivatedIndex = monitor.value<number>('activatedIndex')?.now ?? -1;
  }

  @Monitor('toolBarList')
  onToolBarListChange(monitor: IMonitor): void {
    if (this.isAdvancedMode) {
      this.rebuildAdvState();
    }
  }

  @Computed
  get mainAxisConfig(): LengthMetrics | undefined {
    return this.advancedToolBarModifier?.mainAxisLengthValue;
  }

  @Computed
  get crossAxisConfig(): LengthMetrics | undefined {
    return this.advancedToolBarModifier?.crossAxisLengthValue;
  }

  private attachAdvModifier(modifier?: AdvancedToolBarV2Modifier): void {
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

  private prepareAxisConfigChange(): boolean {
    const hadOverflowMenu = this.advOverflowMenuShowItem !== undefined;
    if (hadOverflowMenu) {
      this.advOverflowMenuShowItem = undefined;
    }
    return hadOverflowMenu;
  }

  private syncAxisConfigChange(source: AdvancedToolBarV2Modifier): void {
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

  // 用主布局弹簧 animateTo 包裹轴长写值与同步；若其间产生了退场项，结束后另起独立的 300ms 淡出动画
  private runAxisConfigAnimated(action: () => void): boolean {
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

  @Monitor('advancedToolBarModifier')
  onAdvancedToolBarModifierChange(): void {
    this.attachAdvModifier(this.advancedToolBarModifier);
  }

  @Monitor('mainAxisConfig')
  onMainAxisConfigChange(): void {
    const current = this.advancedToolBarModifier?.mainAxisLengthValue;
    if (current === this.lastSyncedMainAxis) {
      return;
    }
    this.lastSyncedMainAxis = current;
    this.bridge?.onAxisConfigChange?.();
  }

  @Monitor('crossAxisConfig')
  onCrossAxisConfigChange(): void {
    const current = this.advancedToolBarModifier?.crossAxisLengthValue;
    if (current === this.lastSyncedCrossAxis) {
      return;
    }
    this.lastSyncedCrossAxis = current;
    this.bridge?.onAxisConfigChange?.();
  }

  @Computed
  get leadingResizeMode(): ToolBarV2ResizeMode {
    return ToolBarParamUtils.normalizeAdvAreaResizeMode(
      this.advancedToolBarModifier?.resizeConfigsValue?.leading);
  }

  @Computed
  get mainResizeMode(): ToolBarV2ResizeMode {
    return ToolBarParamUtils.normalizeAdvAreaResizeMode(
      this.advancedToolBarModifier?.resizeConfigsValue?.main);
  }

  @Computed
  get trailingResizeMode(): ToolBarV2ResizeMode {
    return ToolBarParamUtils.normalizeAdvAreaResizeMode(
      this.advancedToolBarModifier?.resizeConfigsValue?.trailing);
  }

  @Monitor('leadingResizeMode')
  onLeadingResizeModeChange(monitor: IMonitor): void {
    this.onAdvAreaResizeModeChange(ToolBarV2ItemPlacement.LEADING,
      monitor.value<ToolBarV2ResizeMode>()?.now ?? ToolBarV2ResizeMode.NONE);
  }

  @Monitor('mainResizeMode')
  onMainResizeModeChange(monitor: IMonitor): void {
    this.onAdvAreaResizeModeChange(ToolBarV2ItemPlacement.MAIN,
      monitor.value<ToolBarV2ResizeMode>()?.now ?? ToolBarV2ResizeMode.NONE);
  }

  @Monitor('trailingResizeMode')
  onTrailingResizeModeChange(monitor: IMonitor): void {
    this.onAdvAreaResizeModeChange(ToolBarV2ItemPlacement.TRAILING,
      monitor.value<ToolBarV2ResizeMode>()?.now ?? ToolBarV2ResizeMode.NONE);
  }

  aboutToAppear(): void {
    this.layoutDirectionRtl = i18n.isRTL(i18n.System.getSystemLocale());
    this.getUIContext()
      .getHostContext()?.getApplicationContext()?.onSystemConfigurationUpdated(this.sysConfigUpdatedCallback);

    this.localActivatedIndex = this.activatedIndex ?? -1;
    this.isAdvancedMode = this.advancedToolBarModifier !== undefined;
    this.lastSyncedMainAxis = this.advancedToolBarModifier?.mainAxisLengthValue;
    this.lastSyncedCrossAxis = this.advancedToolBarModifier?.crossAxisLengthValue;
    this.attachAdvModifier(this.advancedToolBarModifier);
    // 父容器重建本组件时，首帧渲染早于 onSizeChange：先用上一实例的收纳结果兜住，
    // 否则会出现一帧“被收纳的 item 全被放出来”的闪烁
    this.seedAdvVisibilityFromCache();
    // 注册 modifier accessor 到 bridge，供容器侧间接读写 modifier 内部 @Trace 字段
    // （d.ts 不暴露这些字段，跨 SO 时容器无法直接访问）
    if (this.bridge && this.advancedToolBarModifier) {
      this.bridge.setDirection = (dir: number) => {
        if (this.bridge?.directionValue !== dir as Axis) {
          if (this.bridge) {
            this.bridge.directionValue = dir as Axis;
          }
          this.advAreaResizePlacement = undefined;
          this.advAreaResizeLimitedByToolbar = false;
        }
      };
      this.bridge.getEffectiveMainAxisVp = (percentRef?: number): number => {
        return this.getAdvMainAxisBudget(percentRef);
      }
      this.bridge.getEffectiveCrossAxisVp = (percentRef?: number): number => {
        return this.getEffectiveToolBarCross(percentRef);
      }
      this.bridge.setConstraintMaxSize = (maxWidth?: number, maxHeight?: number) => {
        const widthLimit = maxWidth !== undefined && maxWidth >= 0 ? maxWidth : undefined;
        const heightLimit = maxHeight !== undefined && maxHeight >= 0 ? maxHeight : undefined;
        if (this.constraintMaxWidth !== widthLimit) {
          this.constraintMaxWidth = widthLimit;
        }
        if (this.constraintMaxHeight !== heightLimit) {
          this.constraintMaxHeight = heightLimit;
        }
      };
      this.bridge.setAdvAreaAlign = (placement: ToolBarV2ItemPlacement) => {
        if (this.advAreaOverallAlign !== placement) {
          this.advAreaOverallAlign = placement;
        }
      }
      this.bridge.updateComputedAdvAreaRects = (mainRef?: number, crossRef?: number) => {
        this.updateComputedAdvAreaRects(mainRef, crossRef);
      }
      this.bridge.setGroupFade = (active: boolean) => {
        this.setAdvGroupFade(active);
      }
      this.bridge.isResizing = (): boolean => {
        return this.advAreaResizePlacement !== undefined;
      }
      this.bridge.stopResize = (): void => {
        this.abortResizeSession();
      }
      this.bridge.closeOverflowMenu = (): void => {
        this.closeAdvOverflowMenu();
      }
      // 通知容器 accessor 已就绪，补做 aboutToAppear 中跳过的 direction 同步
      this.bridge.onAccessorReady?.();
    }
    try {
      this.isFollowSystem = this.getUIContext()?.isFollowingSystemFontScale();
      this.maxFontSizeScale = this.getUIContext()?.getMaxFontScale();
    } catch (err) {
      let code: number = (err as BusinessError)?.code;
      let message: string = (err as BusinessError)?.message;
      hilog.error(0x3900, 'Ace', `Faild to toolBarV2 getMaxFontScale, code: ${code}, message: ${message}`);
    }
    if (this.isAdvancedMode) {
      this.rebuildAdvState(false);
      this.decideAdvEffectComponent();
    }
  }

  onWillApplyTheme(theme: Theme): void {
    this.theme.iconPrimaryColor = theme.colors.iconPrimary;
    this.theme.iconActivePrimaryColor = theme.colors.iconEmphasize;
    this.theme.iconOnPrimaryColor = theme.colors.iconOnPrimary;
    this.theme.fontPrimaryColor = theme.colors.fontPrimary;
    this.theme.fontActivatedPrimaryColor = theme.colors.fontEmphasize;
    this.theme.fontSecondaryColor = theme.colors.fontSecondary;
  }

  @Builder
  MoreTabBuilder(index: number): void {
    Button({ type: ButtonType.Normal, stateEffect: false }) {
      Column() {
        SymbolGlyph(PUBLIC_MORE)
          .fontSize(IMAGE_SIZE)
          .fontColor([this.theme.iconPrimaryColor])
          .draggable(false)
          .margin({ bottom: $r('sys.float.padding_level1') })
        Text(this.moreText)
          .fontColor(this.theme.fontPrimaryColor)
          .fontSize($r('sys.float.ohos_id_text_size_caption'))
          .fontWeight(FontWeight.Medium)
          .maxLines(1)
          .textOverflow({ overflow: TextOverflow.Ellipsis })
          .textAlign(TextAlign.Center)
          .focusable(true)
          .focusOnTouch(true)
      }
      .width('100%')
      .height('100%')
      .justifyContent(FlexAlign.Center)
      .padding({
        start: LengthMetrics.resource($r('sys.float.padding_level2')),
        end: LengthMetrics.resource($r('sys.float.padding_level2')),
      })
      .borderRadius($r('sys.float.ohos_id_corner_radius_clicked'))
    }
    .accessibilityGroup(true)
    .focusable(true)
    .focusOnTouch(true)
    .focusBox({
      margin: LengthMetrics.vp(FOCUS_BOX_MARGIN),
      strokeWidth: LengthMetrics.vp(FOCUS_BOX_BORDER_WIDTH),
      strokeColor: ColorMetrics.resourceColor($r('sys.color.ohos_id_color_focused_outline'))
    })
    .width('100%')
    .height('100%')
    .bindMenu(this.menuContent, { placement: Placement.TopRight, offset: { x: -12, y: -10 } })
    .borderRadius($r('sys.float.ohos_id_corner_radius_clicked'))
    .backgroundColor(this.toolBarList[index].backgroundColor)
    .onHover((isHover: boolean) => {
      if (isHover) {
        this.toolBarList[index].backgroundColor = $r('sys.color.ohos_id_color_hover');
      } else {
        this.toolBarList[index].backgroundColor = Color.Transparent;
      }
    })
    .stateStyles({
      pressed: {
        .backgroundColor((!this.toolBarModifier?.stateEffectValue) ?
          this.toolBarList[index].backgroundColor : $r('sys.color.ohos_id_color_click_effect'))
      }
    })
    .gestureModifier(this.getItemGestureModifier(this.moreItem, index))
  }

  @Builder
  TabBuilder(index: number): void {
    Button({ type: ButtonType.Normal, stateEffect: false }) {
      Column() {
        if (this.toolBarList[index]?.symbol) {
          SymbolGlyph()
            .fontSize(IMAGE_SIZE)
            .symbolEffect(new SymbolEffect(), false)
            .attributeModifier(this.getToolBarSymbolModifier(index))
            .margin({ bottom: $r('sys.float.padding_level1') })
        } else if (Util.isSymbolResource(this.toolBarList[index]?.image?.src)) {
          SymbolGlyph(this.toolBarList[index]?.image?.src as Resource)
            .fontSize(IMAGE_SIZE)
            .fontColor([this.getIconColor(index)])
            .margin({ bottom: $r('sys.float.padding_level1') })
        } else {
          Image(this.toolBarList[index]?.image?.src)
            .width(IMAGE_SIZE)
            .height(IMAGE_SIZE)
            .fillColor(this.getIconColor(index))
            .margin({ bottom: $r('sys.float.padding_level1') })
            .objectFit(ImageFit.Contain)
            .draggable(false)
        }
        Text(this.toolBarList[index]?.content.text)
          .fontColor(this.getTextColor(index))
          .fontSize($r('sys.float.ohos_id_text_size_caption'))
          .maxFontSize($r('sys.float.ohos_id_text_size_caption'))
          .minFontSize(9)
          .fontWeight(FontWeight.Medium)
          .maxLines(1)
          .textOverflow({ overflow: TextOverflow.Ellipsis })
          .textAlign(TextAlign.Center)
          .focusable(!(this.toolBarList[index]?.state === ToolBarV2ItemState.DISABLE))
          .focusOnTouch(!(this.toolBarList[index]?.state === ToolBarV2ItemState.DISABLE))
      }
      .justifyContent(FlexAlign.Center)
      .width('100%')
      .height('100%')
      .borderRadius($r('sys.float.ohos_id_corner_radius_clicked'))
      .padding({
        start: LengthMetrics.resource($r('sys.float.padding_level2')),
        end: LengthMetrics.resource($r('sys.float.padding_level2')),
      })
    }
    .accessibilityGroup(true)
    .accessibilityText(this.toolBarList[index]?.accessibilityText as Resource ??
      this.toolBarList[index]?.content?.text as Resource)
    .accessibilityDescription(this.toolBarList[index]?.accessibilityDescription as string ?? '')
    .accessibilityLevel(this.toolBarList[index]?.accessibilityLevel ?? 'auto')
    .enabled(this.toolBarList[index]?.state !== ToolBarV2ItemState.DISABLE)
    .width('100%')
    .height('100%')
    .borderRadius($r('sys.float.ohos_id_corner_radius_clicked'))
    .focusable(!(this.toolBarList[index]?.state === ToolBarV2ItemState.DISABLE))
    .focusOnTouch(!(this.toolBarList[index]?.state === ToolBarV2ItemState.DISABLE))
    .focusBox({
      margin: LengthMetrics.vp(FOCUS_BOX_MARGIN),
      strokeWidth: LengthMetrics.vp(FOCUS_BOX_BORDER_WIDTH),
      strokeColor: ColorMetrics.resourceColor($r('sys.color.ohos_id_color_focused_outline'))
    })
    .backgroundColor(this.toolBarList[index].backgroundColor)
    .onHover((isHover: boolean) => {
      if (isHover && this.toolBarList[index]?.state !== ToolBarV2ItemState.DISABLE) {
        this.toolBarList[index].backgroundColor = $r('sys.color.ohos_id_color_hover');
      } else {
        this.toolBarList[index].backgroundColor = Color.Transparent;
      }
    })
    .stateStyles({
      pressed: {
        .backgroundColor((this.toolBarList[index]?.state === ToolBarV2ItemState.DISABLE) ||
          (!this.toolBarModifier?.stateEffectValue) ?
          this.toolBarList[index].backgroundColor : $r('sys.color.ohos_id_color_click_effect'))
      }
    })
    .onClick(() => {
      this.clickEventAction(index);
    })
    .gestureModifier(this.getItemGestureModifier(this.toolBarList[index], index))
  }

  @Builder
  itemCardDialogBuilder(item: ToolBarV2Item, index: number): void {
    if (item.content && item.content.text) {
      Column() {
        if (item.symbol) {
          SymbolGlyph()
            .attributeModifier(this.getToolBarSymbolModifier(index))
            .symbolEffect(new SymbolEffect(), false)
            .fontColor([$r('sys.color.icon_primary')])
            .fontSize(DIALOG_IMAGE_SIZE)
            .margin({
              top: $r('sys.float.padding_level24'),
              bottom: $r('sys.float.padding_level8'),
            })
        } else if (Util.isSymbolResource(item.image?.src)) {
          SymbolGlyph(item.image?.src as Resource)
            .fontColor([$r('sys.color.icon_primary')])
            .fontSize(DIALOG_IMAGE_SIZE)
            .margin({
              top: $r('sys.float.padding_level24'),
              bottom: $r('sys.float.padding_level8'),
            })
        } else {
          Image(item.image?.src)
            .width(DIALOG_IMAGE_SIZE)
            .height(DIALOG_IMAGE_SIZE)
            .margin({
              top: $r('sys.float.padding_level24'),
              bottom: $r('sys.float.padding_level8'),
            })
            .fillColor($r('sys.color.icon_primary'))
        }
        Column() {
          Text(item.content.text)
            .fontSize(TEXT_TOOLBAR_DIALOG)
            .textOverflow({ overflow: TextOverflow.Ellipsis })
            .maxLines(this.itemCardTextMaxLine)
            .width('100%')
            .textAlign(TextAlign.Center)
            .fontColor($r('sys.color.font_primary'))
        }
        .width('100%')
        .padding({
          left: $r('sys.float.padding_level4'),
          right: $r('sys.float.padding_level4'),
          bottom: $r('sys.float.padding_level12'),
        })
      }
      .constraintSize({ minHeight: this.fontSize === MAX_FONT_SIZE ? MAX_DIALOG : MIN_DIALOG })
    } else {
      Column() {
        if (item.symbol) {
          SymbolGlyph()
            .attributeModifier(this.getToolBarSymbolModifier(index))
            .symbolEffect(new SymbolEffect(), false)
            .fontColor([$r('sys.color.icon_primary')])
            .fontSize(DIALOG_IMAGE_SIZE)
        } else if (Util.isSymbolResource(item.image?.src)) {
          SymbolGlyph(item.image?.src as Resource)
            .fontColor([$r('sys.color.icon_primary')])
            .fontSize(DIALOG_IMAGE_SIZE)
        } else {
          Image(item.image?.src)
            .width(DIALOG_IMAGE_SIZE)
            .height(DIALOG_IMAGE_SIZE)
            .fillColor($r('sys.color.icon_primary'))
        }
      }
      .constraintSize({ minHeight: this.fontSize === MAX_FONT_SIZE ? MAX_DIALOG : MIN_DIALOG })
      .justifyContent(FlexAlign.Center)
    }
  }

  onMeasureSize(selfLayoutInfo: GeometryInfo, children: Measurable[], constraint: ConstraintSizeOptions): SizeResult {
    this.fontSize = this.getFontSizeScale();
    let sizeResult: SizeResult = { height: 0, width: 0 };
    children.forEach((child) => {
      let childMeasureResult: MeasureResult = child.measure(constraint);
      sizeResult.width = childMeasureResult.width;
      sizeResult.height = childMeasureResult.height;
    });
    return sizeResult;
  }

  private isVertical(): boolean {
    return this.getEffectiveDirection() === Axis.Vertical;
  }

  private getMainAnimScaleX(): number {
    return this.isVertical() ? 1 : (this.bridge?.animScaleX ?? 1);
  }

  private getMainAnimScaleY(): number {
    return this.isVertical() ? (this.bridge?.animScaleY ?? 1) : 1;
  }

  private getRootAnimScaleX(): number {
    return this.isVertical() ? (this.bridge?.animScaleX ?? 1) : 1;
  }

  private getRootAnimScaleY(): number {
    return this.isVertical() ? 1 : (this.bridge?.animScaleY ?? 1);
  }

  private setAdvGroupFade(active: boolean): void {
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
    animateTo({
      duration: 300,
      curve: curves.trailOptimizedInterpolatingSpring(0, 1, 128, 18, TRAIL_OPTIMIZATION)
    }, () => {
      this.advGroupFadeProgress = active ? 0 : 1;
    });
    animateTo({ curve: curves.trailOptimizedInterpolatingSpring(0, 1, 224, 22, TRAIL_OPTIMIZATION) }, () => {
      this.advBuoyItemFadeProgress = active ? 0 : 1;
    });
  }

  // 折叠态（控制负 margin、scale 0 与禁交互）：覆盖 entering + exiting，退场从首帧即开始收拢占位
  private isAdvItemCollapsed(item: AdvancedToolBarV2Item): boolean {
    if (this.isBuoyMode()) {
      return false;
    }
    return this.advEnteringMarginItems.has(item) || this.advExitingItems.has(item);
  }

  private isAdvEntryCollapsed(entry: AdvancedToolBarV2Entry): boolean {
    if (this.isBuoyMode()) {
      return false;
    }
    return this.advEnteringMarginEntries.has(entry) || this.advExitingEntries.has(entry);
  }

  // 透明态（opacity 置 0）：覆盖 entering + exitingFaded，退场项的透明度由 startAdvExitingFade 独立驱动淡出
  private isAdvItemOpacityCollapsed(item: AdvancedToolBarV2Item): boolean {
    if (this.isBuoyMode()) {
      return false;
    }
    return this.advEnteringMarginItems.has(item) || this.advExitingFadedItems.has(item);
  }

  private isAdvEntryOpacityCollapsed(entry: AdvancedToolBarV2Entry): boolean {
    if (this.isBuoyMode()) {
      return false;
    }
    return this.advEnteringMarginEntries.has(entry) || this.advExitingFadedEntries.has(entry);
  }

  private getAdvItemOpacity(item: AdvancedToolBarV2Item): number {
    if (this.isAdvItemOpacityCollapsed(item)) {
      return 0;
    }
    if (this.isBuoyFadingItem(item)) {
      return this.advBuoyItemFadeProgress;
    }
    return this.getEffectiveItemState(item) === ToolBarV2ItemState.DISABLE ? 0.4 : 1;
  }

  private getAdvItemScale(item: AdvancedToolBarV2Item): ScaleOptions {
    if (this.isAdvItemCollapsed(item)) {
      return { x: 0, y: 0 };
    }
    return {
      x: this.isBuoyFadingItem(item) ? 0.8 + 0.2 * this.advBuoyItemFadeProgress : 1,
      y: this.isBuoyFadingItem(item) ? 0.8 + 0.2 * this.advBuoyItemFadeProgress : 1
    };
  }

  private getAdvGroupOpacity(group: ToolBarV2ItemGroup): number {
    if (this.isAdvEntryOpacityCollapsed(group)) {
      return 0;
    }
    return this.isBuoyMode() && !this.isBuoyGroup(group) ? this.advGroupFadeProgress : 1;
  }

  private getAdvSingleOpacity(item: AdvancedToolBarV2Item): number {
    if (this.isAdvEntryOpacityCollapsed(item)) {
      return 0;
    }
    return this.isBuoyMode() ? (this.isBuoySingleItem(item) ? 1 : this.advGroupFadeProgress) : 1;
  }

  @Builder
  renderAdvItemContent(item: AdvancedToolBarV2Item) {
    Column() {
      if (item.icon) {
        if (item.icon instanceof ToolBarV2SymbolGlyph) {
          SymbolGlyph()
            .fontSize(IMAGE_SIZE)
            .symbolEffect(new SymbolEffect(), false)
            .attributeModifier(item.isActivated() ? item.icon.activated ?? item.icon.normal : item.icon.normal)
            .fontColor([this.getEffectiveItemIconColor(item)])
            .margin({
              bottom: (item.content && item.isShowText !== false) ? LengthMetrics.vp(ICON_TEXT_MARGIN) :
                LengthMetrics.vp(0)
            });
        } else if (Util.isSymbolResource((item.icon as ToolBarV2ItemImage).src)) {
          SymbolGlyph((item.icon as ToolBarV2ItemImage).src as Resource)
            .fontSize(IMAGE_SIZE)
            .fontColor([this.getEffectiveItemIconColor(item)])
            .margin({
              bottom: (item.content && item.isShowText !== false) ? LengthMetrics.vp(ICON_TEXT_MARGIN) :
                LengthMetrics.vp(0)
            });
        } else {
          Image((item.icon as ToolBarV2ItemImage).src)
            .width(IMAGE_SIZE)
            .height(IMAGE_SIZE)
            .fillColor(this.getEffectiveItemIconColor(item))
            .objectFit(ImageFit.Contain)
            .draggable(false)
            .margin({
              bottom: (item.content && item.isShowText !== false) ? LengthMetrics.vp(ICON_TEXT_MARGIN) :
                LengthMetrics.vp(0)
            });
        }
        if (item.content && item.isShowText !== false) {
          Text(item.content.text)
            .fontColor(this.getEffectiveItemTextColor(item))
            .fontSize(this.getEffectiveItemFontSize())
            .fontWeight(FontWeight.Regular)
            .maxLines(1)
            .textOverflow({ overflow: TextOverflow.Ellipsis })
            .textAlign(TextAlign.Center);
        }
      } else if (item.content) {
        Text(item.content.text)
          .fontColor(this.getEffectiveItemTextColor(item))
          .fontSize(this.getEffectiveItemFontSize())
          .fontWeight(FontWeight.Regular)
          .maxLines(1)
          .textOverflow({ overflow: TextOverflow.Ellipsis })
          .textAlign(TextAlign.Center);
      }
    }
    .justifyContent(FlexAlign.Center)
    .alignItems(HorizontalAlign.Center)
  }

  // group 有值时按组内间距/折叠负边距算，未传则按独立项处理
  @Builder
  renderAdvItem(item: AdvancedToolBarV2Item, group?: ToolBarV2ItemGroup): void {
    if (this.setItemContentBuilder(item) && this.itemContentBuilder) {
      Stack() {
        this.itemContentBuilder();
      } //不需要配置stateStyles，可以由开发者在自定义的内容中配置实现
      .width(this.getEffectiveItemWidth(item).value)
      .height(this.getEffectiveItemHeight(item).value)
      .borderRadius(this.getEffectiveItemBorderRadius(true))
      .backgroundColor(this.getEffectiveItemDisplayBg(item))
      .onHover((isHover: boolean) => {
        if (this.isBuoyMode() && isHover) {
          return;
        }
        this.setItemHovered(item, isHover);
      })
      .onClick(() => {
        if (this.isBuoyRepresentativeItem(item)) {
          this.bridge?.onBuoyTap?.();
          return;
        }
        if (this.getEffectiveItemState(item) === ToolBarV2ItemState.DISABLE) {
          return;
        }
        this.advClickEventAction(item);
      })
      .accessibilityGroup(true)
      .accessibilityText(this.getAdvAccessibilityText(item))
      .accessibilityDescription(this.getAdvAccessibilityDescription(item))
      .accessibilityLevel(this.getAdvAccessibilityLevel(item))
      .enabled(!this.isAdvItemCollapsed(item) &&
        (this.isBuoyMode() || this.getEffectiveItemState(item) !== ToolBarV2ItemState.DISABLE))
      .hitTestBehavior(this.isAdvItemCollapsed(item) ? HitTestMode.None : HitTestMode.Default)
      .opacity(this.getAdvItemOpacity(item))
      .scale(this.getAdvItemScale(item))
      .margin(this.getAdvChildSpaceMargin(item, group))
      .id(item.id)
    } else {
      Button({ type: ButtonType.Normal, stateEffect: false }) {
        Stack() {
          this.renderAdvItemContent(item);
        }
        .width(this.getEffectiveItemWidth(item).value)
        .height(this.getEffectiveItemHeight(item).value)
        .padding({
          start: LengthMetrics.vp(ITEM_PADDING),
          end: LengthMetrics.vp(ITEM_PADDING),
        })
        .borderRadius(this.getEffectiveItemBorderRadius(true, item))
        .backgroundColor(this.getEffectiveItemInnerDisplayBg(item))
      }
      .width(this.getEffectiveItemWidth(item).value)
      .height(this.getEffectiveItemHeight(item).value)
      .hoverEffect(HoverEffect.None)
      .borderRadius(this.getEffectiveItemBorderRadius(false, item))
      .backgroundColor(this.getEffectiveItemDisplayBg(item))
      .onHover((isHover: boolean) => {
        if (this.isBuoyMode() && isHover) {
          return;
        }
        this.setItemHovered(item, isHover);
      })
      .stateStyles({
        pressed: {
          .backgroundColor(this.getEffectiveItemPressedBg(item))
        }
      })
      .onClick(() => {
        if (this.isBuoyRepresentativeItem(item)) {
          this.bridge?.onBuoyTap?.();
          return;
        }
        if (this.getEffectiveItemState(item) === ToolBarV2ItemState.DISABLE) {
          return;
        }
        this.advClickEventAction(item);
      })
      .accessibilityGroup(true)
      .accessibilityText(this.getAdvAccessibilityText(item))
      .accessibilityDescription(this.getAdvAccessibilityDescription(item))
      .accessibilityLevel(this.getAdvAccessibilityLevel(item))
      .enabled(!this.isAdvItemCollapsed(item) &&
        (this.isBuoyMode() || this.getEffectiveItemState(item) !== ToolBarV2ItemState.DISABLE))
      .hitTestBehavior(this.isAdvItemCollapsed(item) ? HitTestMode.None : HitTestMode.Default)
      .opacity(this.getAdvItemOpacity(item))
      .scale(this.getAdvItemScale(item))
      .padding(0)
      .margin(this.getAdvChildSpaceMargin(item, group))
      .id(item.id)
    }
  }

  private getAdvEntryWidthHeight(entry: AdvancedToolBarV2Entry, isW: boolean): Length {
    if (this.isBuoyMode()) {
      return this.getBuoySizeVp();
    }
    if (this.isVertical() === isW) {
      return this.toLengthString(this.getEffectiveCrossAxisLength());
    } else {
      return this.getAdvAreaResizeEntryMainLength(entry) ?? 'auto';
    }
  }

  @Builder
  renderAdvItemGroup(group: ToolBarV2ItemGroup): void {
    DynamicLayout(this.isVertical() ?
      new ColumnLayoutAlgorithm({
        justifyContent: this.isBuoyGroup(group) ? FlexAlign.Center : FlexAlign.Start,
        alignItems: HorizontalAlign.Center
      }) :
      new RowLayoutAlgorithm({
        justifyContent: this.isBuoyGroup(group) ? FlexAlign.Center : FlexAlign.Start,
        alignItems: VerticalAlign.Center
      })) { //承载背景板样式
      DynamicLayout(this.isVertical() ?
        new ColumnLayoutAlgorithm({
          alignItems: HorizontalAlign.Center
        }) :
        new RowLayoutAlgorithm({
          alignItems: VerticalAlign.Center
        })) { //承载内容图标；组内间距改由子项/分隔线 margin 承担，便于子项折叠为 0 宽时同步收起空隙
        ForEach(group.items, (item: AdvancedToolBarV2Item, index: number) => {
          // 退场中的子项继续挂载，播完 300ms 缩放淡出后再卸载
          if (this.shouldMountAdvItem(item)) {
            if (this.isAdvOverflowTriggerActive(item)) {
              this.renderOverflowButtonItem(item, group);
            } else {
              this.renderAdvItem(item, group);
            }
            if (this.shouldRenderAdvSeparator(group, index)) {
              Divider()
                .width(this.isVertical() ? GROUP_DIVIDER_LENGTH : undefined)
                .height(this.isVertical() ? undefined : GROUP_DIVIDER_LENGTH)
                .vertical(!this.isVertical())
                .color($r('sys.color.comp_divider'))
                .margin(this.getAdvGroupSeparatorMargin(group, index))
                .transition(advItemTransition())
            }
          }
        }, (item: AdvancedToolBarV2Item, index: number) => this.getGroupItemKey(item, index))

        if (this.isBuoyGroup(group) && this.buoyContext.hasCustomBuoyContent()) { //放在最后，避免影响其他项的布局
          Stack() {
            this.buoyIconContent()
          }
          .width(this.getBuoySizeVp())
          .height(this.getBuoySizeVp())
        }
      }
      .id(`adv_group_content`)
      .offset({
        x: this.isVertical() ? 0 : this.getBuoyGroupContentOffset(group),
        y: this.isVertical() ? this.getBuoyGroupContentOffset(group) : 0
      })
      .width(this.getAdvEntryWidthHeight(group, true))
      .height(this.getAdvEntryWidthHeight(group, false))
    }
    .id(`adv_group_bg`)
    .width(this.getAdvEntryWidthHeight(group, true))
    .height(this.getAdvEntryWidthHeight(group, false))
    .backgroundColor(this.getEffectiveGroupBg(group))
    .backgroundBlurStyle(this.getEffectiveBackgroundBlurStyle())
    .borderRadius(this.isBuoyMode() ? this.getBuoySizeVp() / 2 : this.getEffectiveGroupBorderRadius(group))
    .borderWidth(this.getAdvAreaResizeEntryBorderWidth(group))
    .borderColor(this.getEffectiveGroupBorderColor(group))
    .systemMaterial(this.resolveGroupMaterial())
    .padding(this.isBuoyMode() ? 0 : this.getAdvAreaResizeEntryPadding(group))
    .margin(this.getAdvEntryMargin(group))
    .opacity(this.getAdvGroupOpacity(group))
    .hitTestBehavior(
      this.isAdvEntryCollapsed(group) || (this.isBuoyMode() && !this.isBuoyGroup(group)) ? HitTestMode.None :
        HitTestMode.Default)
    .enabled(!this.isAdvEntryCollapsed(group) && !(this.isBuoyMode() && !this.isBuoyGroup(group)))
    .visibility(
      this.isBuoyMode() && !this.isBuoyGroup(group) && this.advGroupFadeProgress <= 0.01 ? Visibility.Hidden :
        Visibility.Visible)
    .zIndex(this.isBuoyGroup(group) ? 2 : 0)
    .clip(true)
    .offset({
      x: this.isVertical() ? 0 : this.getBuoyEntryOffset(group, group.placement),
      y: this.isVertical() ? this.getBuoyEntryOffset(group, group.placement) : 0
    })
    .scale({
      x: this.isAdvEntryCollapsed(group) ? 0 : (this.isBuoyGroup(group) && this.bridge?.buoyDragging === true ?
        ToolBarBuoyUtils.getBuoyDragScale(this.getBuoySizeVp()) : this.getMainAnimScaleX()),
      y: this.isAdvEntryCollapsed(group) ? 0 : (this.isBuoyGroup(group) && this.bridge?.buoyDragging === true ?
        ToolBarBuoyUtils.getBuoyDragScale(this.getBuoySizeVp()) : this.getMainAnimScaleY())
    })
    .onTouch((event: TouchEvent) => {
      if (event.type === TouchType.Down) {
        this.buoyContext.updateOnTouchEntry(group);
      }
    })
  }

  @Builder
  renderAdvSingleItem(item: AdvancedToolBarV2Item): void {
    DynamicLayout(this.isVertical() ?
      new ColumnLayoutAlgorithm({ alignItems: HorizontalAlign.Center }) :
      new RowLayoutAlgorithm({ alignItems: VerticalAlign.Center })) { //承载单独的项的背景板
      DynamicLayout(this.isVertical() ? //承载的内容，大部分情况下里面只有一个图标，而悬浮球自定义图标时，会作为在右侧的隐藏图标；间距改由子项 margin 承担
        new ColumnLayoutAlgorithm({ alignItems: HorizontalAlign.Center }) :
        new RowLayoutAlgorithm({ alignItems: VerticalAlign.Center })) {

        if (this.isAdvOverflowTriggerActive(item as AdvancedToolBarV2Item)) {
          this.renderOverflowButtonItem(item as AdvancedToolBarV2Item);
        } else if (this.shouldRenderAdvItem(item) || this.advExitingEntries.has(item)) {
          // 独立项退场期间保持渲染内部内容，随外层容器一起缩放淡出
          this.renderAdvItem(item);
        }

        if (this.isBuoySingleItem(item) && this.buoyContext.hasCustomBuoyContent()) { //悬浮球自定义图标
          Stack() {
            this.buoyIconContent()
          }
          .width(this.getBuoySizeVp())
          .height(this.getBuoySizeVp())
        }
      }
      .offset({
        x: this.isVertical() ? 0 : this.getBuoySingleItemContentOffset(item),
        y: this.isVertical() ? this.getBuoySingleItemContentOffset(item) : 0
      })
      .width(this.getAdvEntryWidthHeight(item, true))
      .height(this.getAdvEntryWidthHeight(item, false))
    }
    .id(`adv_single`)
    .width(this.getAdvEntryWidthHeight(item, true))
    .height(this.getAdvEntryWidthHeight(item, false))
    .backgroundColor(this.getDefaultItemBg())
    .backgroundBlurStyle(this.getEffectiveBackgroundBlurStyle())
    .borderRadius(this.isBuoyMode() ? this.getBuoySizeVp() / 2 : this.getEffectiveBorderRadius())
    .borderWidth(this.getAdvAreaResizeEntryBorderWidth(item))
    .borderColor(this.getEffectiveBorderColor())
    .systemMaterial(this.resolveItemMaterial())
    .padding(this.isBuoyMode() ? 0 : this.getAdvAreaResizeEntryPadding(item))
    .margin(this.getAdvEntryMargin(item))
    .opacity(this.getAdvSingleOpacity(item))
    .hitTestBehavior(
      this.isAdvEntryCollapsed(item) || (this.isBuoyMode() && !this.isBuoySingleItem(item)) ? HitTestMode.None :
        HitTestMode.Default)
    .enabled(!this.isAdvEntryCollapsed(item) && !(this.isBuoyMode() && !this.isBuoySingleItem(item)))
    .visibility(this.isBuoyMode() && !this.isBuoySingleItem(item) && this.advGroupFadeProgress <= 0.01 ?
      Visibility.Hidden : Visibility.Visible)
    .zIndex(this.isBuoySingleItem(item) ? 2 : 0)
    .clip(true)
    .offset({
      x: this.isVertical() ? 0 : this.getBuoyEntryOffset(item, item.placement),
      y: this.isVertical() ? this.getBuoyEntryOffset(item, item.placement) : 0
    })
    .scale({
      x: this.isAdvEntryCollapsed(item) ? 0 : (this.isBuoySingleItem(item) && this.bridge?.buoyDragging === true ?
        ToolBarBuoyUtils.getBuoyDragScale(this.getBuoySizeVp()) : this.getMainAnimScaleX()),
      y: this.isAdvEntryCollapsed(item) ? 0 : (this.isBuoySingleItem(item) && this.bridge?.buoyDragging === true ?
        ToolBarBuoyUtils.getBuoyDragScale(this.getBuoySizeVp()) : this.getMainAnimScaleY())
    })
    .onTouch((event: TouchEvent) => {
      if (event.type === TouchType.Down && !this.isBuoyMode()) {
        this.buoyContext.updateOnTouchEntry(item);
      }
    })
  }

  // group 有值时按组内间距/折叠负边距算，未传则按独立项处理
  @Builder
  renderOverflowButtonItem(item: AdvancedToolBarV2Item, group?: ToolBarV2ItemGroup): void {
    Button({ type: ButtonType.Normal, stateEffect: false }) {
      Column() {
        if (item.icon instanceof ToolBarV2SymbolGlyph) {
          SymbolGlyph()
            .fontSize(IMAGE_SIZE)
            .symbolEffect(new SymbolEffect(), false)
            .attributeModifier(item.isActivated() ? item.icon.activated ?? item.icon.normal : item.icon.normal)
            .fontColor([this.getEffectiveItemIconColor(item)])
        } else if (item.icon !== undefined && Util.isSymbolResource((item.icon as ToolBarV2ItemImage).src)) {
          SymbolGlyph((item.icon as ToolBarV2ItemImage).src as Resource)
            .fontSize(IMAGE_SIZE)
            .fontColor([this.getEffectiveItemIconColor(item)])
        } else if (item.icon !== undefined) {
          Image((item.icon as ToolBarV2ItemImage).src)
            .width(IMAGE_SIZE)
            .height(IMAGE_SIZE)
            .fillColor(this.getEffectiveItemIconColor(item))
            .objectFit(ImageFit.Contain)
            .draggable(false)
        } else {
          SymbolGlyph($r('sys.symbol.dot_grid_2x2'))
            .fontSize(IMAGE_SIZE)
            .fontColor([this.getEffectiveItemIconColor(item)])
        }
      }
      .justifyContent(FlexAlign.Center)
      .alignItems(HorizontalAlign.Center)
      .width(this.getEffectiveItemWidth(item).value)
      .height(this.getEffectiveItemHeight(item).value)
      .padding({
        start: LengthMetrics.vp(ITEM_PADDING),
        end: LengthMetrics.vp(ITEM_PADDING),
      })
      .borderRadius(this.getEffectiveItemBorderRadius(true, item))
      .backgroundColor(this.getEffectiveItemInnerDisplayBg(item))
    }
    .width(this.getEffectiveItemWidth(item).value)
    .height(this.getEffectiveItemHeight(item).value)
    .hoverEffect(HoverEffect.None)
    .borderRadius(this.getEffectiveItemBorderRadius(false, item))
    .backgroundColor(this.getEffectiveItemDisplayBg(item))
    .onHover((isHover: boolean) => {
      if (this.isBuoyMode() && isHover) {
        return;
      }
      this.setItemHovered(item, isHover);
    })
    .stateStyles({
      pressed: {
        .backgroundColor(this.getEffectiveItemPressedBg(item))
      }
    })
    .bindMenu(this.advOverflowMenuShowItem === item, this.overflowMenuBuilder, {
      placement: this.isVertical() ? Placement.Right : Placement.Bottom,
      scrollBar: BarState.Off,
      onWillDisappear: () => {
        this.closeAdvOverflowMenu();
      }
    })
    .onClick(() => {
      if (this.isBuoyRepresentativeItem(item)) {
        this.bridge?.onBuoyTap?.();
        return;
      }
      this.advOverflowMenuOpen = true;
      this.advOverflowMenuShowItem = item;
    })
    .accessibilityGroup(true)
    .accessibilityText(this.getAdvAccessibilityText(item))
    .accessibilityDescription(this.getAdvAccessibilityDescription(item))
    .accessibilityLevel(this.getAdvAccessibilityLevel(item))
    .enabled(!this.isAdvItemCollapsed(item) &&
      (this.isBuoyMode() || this.getEffectiveItemState(item) !== ToolBarV2ItemState.DISABLE))
    .hitTestBehavior(this.isAdvItemCollapsed(item) ? HitTestMode.None : HitTestMode.Default)
    .opacity(this.getAdvItemOpacity(item))
    .scale(this.getAdvItemScale(item))
    .padding(0)
    .margin(this.getAdvChildSpaceMargin(item, group))
    .onDisAppear(() => {
      // 兜底清零：改宽时 prepareAxisConfigChange 先清 showItem 而暂留 open=true 跳过退场，按钮卸载时在此复位
      if (this.advOverflowMenuShowItem === undefined) {
        this.advOverflowMenuOpen = false;
      }
    })
    .id(item.id)
  }

  @Builder
  renderAdvEntry(item: AdvancedToolBarV2Entry): void {
    // 退场中的组/项保留挂载，播完 300ms 缩放淡出后由 finishAdvExiting 卸载
    if (this.isToolBarItemGroup(item)) {
      if (this.isBuoyGroup(item as ToolBarV2ItemGroup) ||
        this.hasVisibleGroupChild(item as ToolBarV2ItemGroup) ||
        this.hasExitingGroupChild(item as ToolBarV2ItemGroup) ||
        this.advExitingEntries.has(item) ||
        this.shouldRenderAdvAreaResizeEntry(item as ToolBarV2ItemGroup)) { //改宽中，已经一个项都不显示了，但是还剩一点点
        this.renderAdvItemGroup(item as ToolBarV2ItemGroup);
      }
    } else if (this.isAdvOverflowTriggerActive(item as AdvancedToolBarV2Item)) {
      // 走 shouldRenderAdvItem 保留空间不足隐藏溢出按钮的判定，同时允许原本可见的溢出按钮播完退场
      if (this.shouldRenderAdvItem(item as AdvancedToolBarV2Item) || this.advExitingEntries.has(item)) {
        this.renderAdvSingleItem(item as AdvancedToolBarV2Item);
      }
    } else if (this.shouldRenderAdvItem(item as AdvancedToolBarV2Item) ||
      this.advExitingEntries.has(item) ||
      this.shouldRenderAdvAreaResizeEntry(item as AdvancedToolBarV2Item)) {
      this.renderAdvSingleItem(item as AdvancedToolBarV2Item);
    }
  }

  @Builder
  overflowMenuBuilder(): void {
    Menu() {
      this.renderAdvOverflowMenuItems();
    }
    .font(this.getOverflowMenuFont())
    .fontColor(this.getOverflowMenuFontColor())
    .radius(this.getOverflowMenuRadius())
    .padding({
      start: LengthMetrics.vp(OVERFLOW_MENU_PADDING_HORIZONTAL),
      end: LengthMetrics.vp(OVERFLOW_MENU_PADDING_HORIZONTAL),
      top: LengthMetrics.vp(OVERFLOW_MENU_PADDING_VERTICAL),
      bottom: LengthMetrics.vp(OVERFLOW_MENU_PADDING_VERTICAL),
    })
    .menuItemDivider(this.getOverflowMenuItemDivider())
    .menuItemGroupDivider(this.getOverflowMenuGroupDivider())
  }

  @Builder
  renderAdvOverflowMenuItem(item: AdvancedToolBarV2Item): void {
    MenuItem({
      content: this.getOverflowMenuItemLabel(item),
      startIcon: this.getOverflowMenuItemIcon(item),
    })
      .height(OVERFLOW_MENU_ITEM_HEIGHT)
      .enabled(this.isBuoyMode() || this.getEffectiveItemState(item) !== ToolBarV2ItemState.DISABLE)
      .onClick(() => {
        if (this.isBuoyRepresentativeItem(item)) {
          this.bridge?.onBuoyTap?.();
          return;
        }
        if (this.getEffectiveItemState(item) === ToolBarV2ItemState.DISABLE) {
          return;
        }
        item.action && item.action(this.computeFlatIndex(item));
      })
  }

  @Builder
  renderAdvOverflowMenuItems(): void {
    if (this.hasAdvOverflowGroups()) {
      ForEach(this.getAdvOverflowMenuGroups(), (group: AdvOverflowMenuGroup) => {
        MenuItemGroup() {
          ForEach(group.items, (item: AdvancedToolBarV2Item) => {
            this.renderAdvOverflowMenuItem(item);
          }, (item: AdvancedToolBarV2Item) => this.getOverflowMenuItemKey(item))
        }
      }, (group: AdvOverflowMenuGroup) =>
      `toolbar_menu_group_${group.key}_${this.advVisibilityRevision}`)
    } else {
      ForEach(this.getAdvOverflowMenuFlatItems(), (item: AdvancedToolBarV2Item) => {
        this.renderAdvOverflowMenuItem(item);
      }, (item: AdvancedToolBarV2Item) => this.getOverflowMenuItemKey(item))
    }
  }

  @Builder
  renderAdvTitle(): void {
    if (this.hasAdvTitle()) {
      Column() {
        if (this.hasAdvSubtitle()) {
          Column() {
            Text(this.advTitleConfigs?.content)
              .fontSize(this.getEffectiveTitleFontSize())
              .fontColor(this.getAdvTitleFontColor())
              .fontWeight(this.getEffectiveTitleFontWeight())
              .maxLines(1)
              .textOverflow({ overflow: TextOverflow.Ellipsis })
              .wordBreak(WordBreak.BREAK_ALL)
              .constraintSize(this.getAdvTitleConstraintSize())
            Text(this.advTitleConfigs?.subTitleContent)
              .fontSize(this.getEffectiveSubtitleFontSize())
              .fontColor(this.getAdvSubtitleFontColor())
              .fontWeight(this.getEffectiveSubtitleFontWeight())
              .maxLines(1)
              .textOverflow({ overflow: TextOverflow.Ellipsis })
              .wordBreak(WordBreak.BREAK_ALL)
              .constraintSize(this.getAdvSubtitleConstraintSize())
              .margin({ top: $r('sys.float.padding_level1') })
          }
          .alignItems(HorizontalAlign.Start)
        } else {
          Text(this.advTitleConfigs?.content)
            .fontSize(this.getEffectiveTitleFontSize())
            .fontColor(this.getAdvTitleFontColor())
            .fontWeight(this.getEffectiveTitleFontWeight())
            .maxLines(1)
            .textOverflow({ overflow: TextOverflow.Ellipsis })
            .wordBreak(WordBreak.BREAK_ALL)
            .constraintSize(this.getAdvTitleConstraintSize())
        }
      }
      .id(`adv_title`)
      .justifyContent(FlexAlign.Center)
      .alignItems(HorizontalAlign.Center)
      .width(this.isBuoyMode() ? 0 : undefined)
      .height(this.isBuoyMode() ? 0 : undefined)
      .blur(this.advTitleBlur)
      .opacity(this.isBuoyMode() ? 0 : this.advTitleOpacity)
      .padding({
        start: LengthMetrics.vp(ITEM_PADDING),
        end: LengthMetrics.vp(ITEM_PADDING),
        top: LengthMetrics.vp(ITEM_PADDING),
        bottom: LengthMetrics.vp(ITEM_PADDING),
      })
      .flexShrink(0)
      .margin(this.getAdvTitleSpaceMargin())
      .scale({ x: this.getMainAnimScaleX(), y: this.getMainAnimScaleY() })
    }
  }

  private getAdvAreaWidthHeight(placement: ToolBarV2ItemPlacement, isW: boolean): Length | undefined {
    if (this.isBuoyMode()) {
      return this.getBuoySizeVp();
    }
    if (this.isVertical() === isW) {
      return this.toLengthString(this.getEffectiveCrossAxisLength());
    } else {
      return this.getAdvAreaContentLength(placement);
    }
  }

  @Builder
  renderAdvAreaContent(placement: ToolBarV2ItemPlacement): void {
    DynamicLayout(this.isVertical() ?
      new ColumnLayoutAlgorithm({
        justifyContent: this.isBuoyMode() ? FlexAlign.Center : this.getAdvAreaInnerJustifyContent(placement),
        alignItems: HorizontalAlign.Center
      }) :
      new RowLayoutAlgorithm({
        justifyContent: this.isBuoyMode() ? FlexAlign.Center : this.getAdvAreaInnerJustifyContent(placement),
        alignItems: VerticalAlign.Center
      })) {
      if (this.getAdvTitleInsertIndex(placement) === 0) {
        this.renderAdvTitle();
      }
      ForEach(this.getItemsByPlacement(placement),
        (entry: AdvancedToolBarV2Entry, index: number) => {
          // 标题只在“插入位 > 0”时才放进 ForEach 的生成器：同一个生成器里同时产出
          // 标题和 item 是两棵子树，一旦生成器不重跑，标题就可能整棵丢掉；
          // 插入位为 0（声明在最前，绝大多数场景）时改为在 ForEach 之前直接渲染。
          if (this.getAdvTitleInsertIndex(placement) > 0 &&
            this.getAdvTitleInsertIndex(placement) === index) {
            this.renderAdvTitle();
          }
          this.renderAdvEntry(entry);
        }, (entry: AdvancedToolBarV2Entry, index: number) =>
        // key 里带上“该项当前是否可见”：可见性一变 key 才变，
        // 既保证 ForEach 重建、shouldRenderAdvItem 重新求值，
        // 又不会因为收纳集合变化把整条工具栏全部重挂（那会整条闪一下）
        // 条目实例变化时 key 整体变化，子节点以新实例重建
        `toolbar_${placement}_${this.getEntryKey(entry, index)}_` +
          `${this.getAdvItemVisibleKey(entry)}_${this.getAdvTitleInsertIndex(placement)}_` +
          `${this.advEntriesRevision}`)
      // 插入位落在末尾：只有区域非空时才在这里补渲染（区域为空时上面已经渲染过）
      if (this.getItemsByPlacement(placement).length > 0 &&
        this.getAdvTitleInsertIndex(placement) >= this.getItemsByPlacement(placement).length) {
        this.renderAdvTitle();
      }
    }
    .width(this.getAdvAreaWidthHeight(placement, true))
    .height(this.getAdvAreaWidthHeight(placement, false))
  }

  @Builder
  renderAdvArea(placement: ToolBarV2ItemPlacement): void {
    DynamicLayout(this.isVertical() ?
      new ColumnLayoutAlgorithm({
        justifyContent: this.isBuoyMode() ? FlexAlign.Center : this.getAdvZoneJustifyContent(placement),
        alignItems: HorizontalAlign.Center
      }) :
      new RowLayoutAlgorithm({
        justifyContent: this.isBuoyMode() ? FlexAlign.Center : this.getAdvZoneJustifyContent(placement),
        alignItems: VerticalAlign.Center
      })) {
      Stack() { // 用于承载区域内容与弹性伸缩改宽抓手
        if (this.shouldUseEffectComponent()) {
          EffectComponent() {
            this.renderAdvAreaContent(placement)
          }
          .systemMaterial(this.getECMaterial())
        } else {
          this.renderAdvAreaContent(placement)
        }

        if (this.shouldRenderAdvAreaResizeHandle(placement)) {
          this.renderAdvAreaResizeHandle(placement, true)
        }

        if (this.shouldRenderAdvAreaResizeHandle(placement)) {
          this.renderAdvAreaResizeHandle(placement, false)
        }
      }
      .id(`adv_area_${placement}`)
      .width(this.getAdvAreaWidthHeight(placement, true))
      .height(this.getAdvAreaWidthHeight(placement, false))
      .margin(this.isBuoyMode() ? 0 : this.getAdvZoneMargin(placement))
      .hitTestBehavior(HitTestMode.Default)
      .onAreaChange((_oldValue: Area, newValue: Area) => {
        if (this.bridge) {
          let rx = Number(newValue.position.x) || 0;
          let ry = Number(newValue.position.y) || 0;
          let rw = Number(newValue.width) || 0;
          let rh = Number(newValue.height) || 0;
          this.bridge.setAreaRect(placement, rx, ry, rw, rh);
          this.syncResizeHandleRectsForAdvArea(placement, rx, ry, rw, rh);
        }
      })
      .gesture(
        GestureGroup(GestureMode.Exclusive,
          PanGesture({ fingers: 1, distance: 5 })
            .onActionStart(() => {
              this.bridge?.onDragStart?.();
            })
            .onActionUpdate((event: GestureEvent) => {
              this.bridge?.onDragUpdate?.(event.offsetX, event.offsetY);
            })
            .onActionEnd((event: GestureEvent) => {
              this.bridge?.onDragEnd?.(event.offsetX, event.offsetY);
            })
            .onActionCancel(() => {
              this.bridge?.onDragCancel?.();
            })
        )
      )
    }
    .width('100%')
    .height('100%')
    .hitTestBehavior(HitTestMode.Transparent)
    .zIndex(this.isBuoyZone(placement) ? 2 : 0)
  }

  private getAdvAreaResizeHandleOffset(placement: ToolBarV2ItemPlacement, isStart: boolean): Position {
    const hidden = new Set(this.advHiddenItems);
    const areaWidth = this.isBuoyMode() ? this.getBuoySizeVp() :
      this.getAdvAreaEffectiveMainSize(placement, hidden, this.advTitleRenderWidth);
    const offset = isStart ? -areaWidth / 2 : areaWidth / 2;
    return {
      x: this.isVertical() ? 0 : offset,
      y: this.isVertical() ? offset : 0
    }
  }

  @Builder
  renderAdvAreaResizeHandle(placement: ToolBarV2ItemPlacement, isStart: boolean): void {
    Stack() {
      if (this.isBorderRadiusHalfCrossAxis(placement, isStart)) {
        Path()
          .width(this.isVertical() ? this.getEffectiveToolBarCross() : GROUP_RESIZE_HANDLE_SIZE)
          .height(this.isVertical() ? GROUP_RESIZE_HANDLE_SIZE : this.getEffectiveToolBarCross())
          .commands(this.getAdvAreaResizeHandleArcCommands(placement, isStart))
          .stroke(this.getAdvAreaResizeHandleColor(placement, isStart))
          .strokeWidth(ADV_AREA_RESIZE_HANDLE_STROKE)
          .strokeLineCap(LineCapStyle.Round)
          .fill(Color.Transparent)
      } else {
        Column()
          .width(this.isVertical() ? ADV_AREA_RESIZE_HANDLE_BAR_LENGTH : ADV_AREA_RESIZE_HANDLE_STROKE)
          .height(this.isVertical() ? ADV_AREA_RESIZE_HANDLE_STROKE : ADV_AREA_RESIZE_HANDLE_BAR_LENGTH)
          .backgroundColor(this.getAdvAreaResizeHandleColor(placement, isStart))
          .borderRadius(ADV_AREA_RESIZE_HANDLE_STROKE / 2)
          .offset({
            x: this.isVertical() ? 0 :
              (isStart ? -1 : 1) * (ADV_AREA_RESIZE_HANDLE_GAP + ADV_AREA_RESIZE_HANDLE_STROKE / 2),
            y: this.isVertical() ?
              (isStart ? -1 : 1) * (ADV_AREA_RESIZE_HANDLE_GAP + ADV_AREA_RESIZE_HANDLE_STROKE / 2) : 0
          })
      }
    }
    .id(`adv_resizeHandle_${placement}_${isStart ? 0 : 1}`)
    .offset(this.getAdvAreaResizeHandleOffset(placement, isStart))
    .width(this.isVertical() ? '100%' : GROUP_RESIZE_HANDLE_SIZE)
    .height(this.isVertical() ? GROUP_RESIZE_HANDLE_SIZE : '100%')
    .backgroundColor(Color.Transparent)
    .opacity(
      this.isBuoyMode() ? this.advGroupFadeProgress : (this.isAdvAreaResizeHandleVisible(placement, isStart) ? 1 : 0))
    .enabled(!this.isBuoyMode() && this.isAdvAreaResizeHandleVisible(placement, isStart))
    .visibility(
      this.isBuoyMode() && this.advGroupFadeProgress <= 0.01 || !this.isAdvAreaResizeHandleVisible(placement, isStart) ?
        Visibility.Hidden : Visibility.Visible)
    .gesture(
      PanGesture({ fingers: 1, distance: 1 })
        .onActionStart(() => {
          this.startAdvAreaResize(placement, isStart);
        })
        .onActionUpdate((event: GestureEvent) => {
          this.updateAdvAreaResize(placement, isStart, event.offsetX, event.offsetY);
        })
        .onActionEnd(() => {
          this.endAdvAreaResize();
        })
        .onActionCancel(() => {
          this.endAdvAreaResize();
        })
    )
  }

  private getAdvAreaResizeHandleColor(placement: ToolBarV2ItemPlacement, isStart: boolean): ResourceColor {
    return this.advAreaResizePlacement === placement && this.advAreaResizeIsStart === isStart ?
      $r('sys.color.interactive_pressed') : $r('sys.color.comp_background_secondary');
  }

  private getAdvGroupForItem(placement: ToolBarV2ItemPlacement,
    item: AdvancedToolBarV2Item): ToolBarV2ItemGroup | undefined {
    const entries = this.getItemsByPlacement(placement);
    for (let i = 0; i < entries.length; i++) {
      if (this.isToolBarItemGroup(entries[i])) {
        const group = entries[i] as ToolBarV2ItemGroup;
        if (group.items.includes(item)) {
          return group;
        }
      }
    }
    return undefined;
  }

  private abortResizeSession() {
    this.endAdvAreaResize();
  }

  private getAdvAreaResizeTargetEntry(placement: ToolBarV2ItemPlacement): AdvancedToolBarV2Entry | undefined {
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

  private getAdvAreaResizeEntryRawWidth(entry: AdvancedToolBarV2Entry): number | undefined {
    if (this.advAreaResizePlacement === undefined) {
      return undefined;
    }
    const placement = ToolBarParamUtils.getEffectivePlacement((entry as ToolBarV2ItemGroup).placement);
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

  private getAdvAreaResizeEntryMainSize(entry: AdvancedToolBarV2Entry): number | undefined {
    const raw = this.getAdvAreaResizeEntryRawWidth(entry);
    if (raw === undefined) {
      return undefined;
    }
    const hidden = new Set(this.advHiddenItems);
    const isEmpty = this.computeAdvEntryUnitWidth(entry, hidden) <= ADV_FIT_EPSILON;
    if (isEmpty) {
      if (raw <= -Util.lengthMetricsToVp(this.getEffectiveSpacing()) + ADV_FIT_EPSILON) {
        return undefined; // B 相耗尽：零脚印卸载
      }
      return Math.max(0, raw); // A 相 = raw（1:1）；B 相 = 0 宽挂载
    }
    const clamped = Math.max(0, raw);
    return clamped > ADV_FIT_EPSILON ? clamped : undefined;
  }

  private getAdvAreaResizeEntryMainLength(entry: AdvancedToolBarV2Entry): Length | undefined {
    const target = this.getAdvAreaResizeEntryMainSize(entry);
    return target === undefined ? undefined : `${target}vp`;
  }

  private computeAdvEntryUnitWidth(entry: AdvancedToolBarV2Entry, hidden: Set<AdvancedToolBarV2Item>): number {
    if (this.isToolBarItemGroup(entry)) {
      return this.computeAdvGroupUnitWidth(entry as ToolBarV2ItemGroup, hidden);
    }
    return hidden.has(entry as AdvancedToolBarV2Item) ? 0 :
      this.computeAdvSingleUnitWidth(entry as AdvancedToolBarV2Item);
  }

  private getAdvAreaResizeEntryPadding(entry: AdvancedToolBarV2Entry): Padding {
    const padding: Padding = this.isToolBarItemGroup(entry) ?
      this.getEffectiveGroupPadding(entry as ToolBarV2ItemGroup) : this.getEffectivePadding();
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
    const result: Padding = {};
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

  private getAdvAreaResizeEntryBorderWidth(entry: AdvancedToolBarV2Entry): Length {
    const raw: LengthMetrics | undefined = this.isToolBarItemGroup(entry) ?
      (entry as ToolBarV2ItemGroup).style?.borderWidth :
      this.advancedToolBarModifier?.styleConfigsValue?.borderWidth;
    const base: Length = this.isToolBarItemGroup(entry) ?
      this.getEffectiveGroupBorderWidth(entry as ToolBarV2ItemGroup) : this.getEffectiveBorderWidth();
    const target = this.getAdvAreaResizeEntryMainSize(entry);
    if (raw === undefined || target === undefined) {
      return base;
    }
    const baseVp = Util.lengthMetricsToVp(raw);
    if (!Number.isFinite(baseVp) || baseVp <= 0) {
      return base;
    }
    const scaled = Math.min(baseVp, target / 2); // 两侧边框不重叠的上限
    return scaled > ADV_FIT_EPSILON ? `${scaled}vp` : 0;
  }

  private makeMainAxisSpaceMargin(mainAxisEndVp: number): LocalizedMargin {
    return {
      start: LengthMetrics.vp(0),
      end: this.isVertical() ? LengthMetrics.vp(0) : LengthMetrics.vp(mainAxisEndVp),
      top: LengthMetrics.vp(0),
      bottom: this.isVertical() ? LengthMetrics.vp(mainAxisEndVp) : LengthMetrics.vp(0),
    };
  }

  // 主轴两端各加 -mainSizeVp/2 负 margin，抵消自身主轴占位到 0 并保持中心对称缩放
  private makeCollapsedMainAxisMargin(mainSizeVp: number): LocalizedMargin {
    const half = -Math.max(0, mainSizeVp) / 2;
    return {
      start: this.isVertical() ? LengthMetrics.vp(0) : LengthMetrics.vp(half),
      end: this.isVertical() ? LengthMetrics.vp(0) : LengthMetrics.vp(half),
      top: this.isVertical() ? LengthMetrics.vp(half) : LengthMetrics.vp(0),
      bottom: this.isVertical() ? LengthMetrics.vp(half) : LengthMetrics.vp(0),
    };
  }

  private shouldMountAdvItem(item: AdvancedToolBarV2Item): boolean {
    return this.shouldRenderAdvItem(item) || this.advExitingItems.has(item);
  }

  private hasExitingGroupChild(group: ToolBarV2ItemGroup): boolean {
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

  private hasNextAdvGroupChildAt(group: ToolBarV2ItemGroup, index: number): boolean {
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

  // 组内子项在此处理折叠负 margin 与组内间距；独立项的折叠负 margin 由外层 getAdvEntryMargin 统一处理
  private getAdvChildSpaceMargin(item: AdvancedToolBarV2Item, group?: ToolBarV2ItemGroup): LocalizedMargin {
    if (group !== undefined) {
      if (this.isAdvItemCollapsed(item)) {
        return this.makeCollapsedMainAxisMargin(this.getAdvItemMainSize(item));
      }
      const index = group.items.indexOf(item);
      return this.makeMainAxisSpaceMargin(
        this.hasNextAdvGroupChildAt(group, index) ? this.getEffectiveGroupSpace(group) : 0);
    }
    const hasBuoyTrailing = this.isBuoySingleItem(item) && this.buoyContext.hasCustomBuoyContent();
    return this.makeMainAxisSpaceMargin(
      hasBuoyTrailing ? Util.lengthMetricsToVp(this.getEffectiveSpacing()) : 0);
  }

  private getAdvGroupSeparatorMargin(group: ToolBarV2ItemGroup, index: number): LocalizedMargin {
    if (index >= 0 && index < group.items.length && this.isAdvItemCollapsed(group.items[index])) {
      return this.makeMainAxisSpaceMargin(0);
    }
    return this.makeMainAxisSpaceMargin(
      this.hasNextAdvGroupChildAt(group, index) ? this.getEffectiveGroupSpace(group) : 0);
  }

  // 供间距计算判断后继是否真实渲染：独立溢出项需走 shouldRenderAdvItem，避免空间不足隐藏时多留空隙
  private isAdvEntryRendered(entry: AdvancedToolBarV2Entry): boolean {
    if (this.isToolBarItemGroup(entry)) {
      const group = entry as ToolBarV2ItemGroup;
      return this.isBuoyGroup(group) ||
        this.hasVisibleGroupChild(group) ||
        this.shouldRenderAdvAreaResizeEntry(group);
    }
    const item = entry as AdvancedToolBarV2Item;
    if (this.isAdvOverflowTriggerActive(item)) {
      return this.shouldRenderAdvItem(item);
    }
    return this.shouldRenderAdvItem(item) || this.shouldRenderAdvAreaResizeEntry(item);
  }

  private hasNextAdvAreaChild(entry: AdvancedToolBarV2Entry): boolean {
    const placement = ToolBarParamUtils.getEffectivePlacement((entry as ToolBarV2ItemGroup).placement);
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

  private getAdvTitleSpaceMargin(): LocalizedMargin {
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

  private getAdvAreaResizeMarginCompensator(entry: AdvancedToolBarV2Entry): number {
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

  // 区域级条目 margin：折叠态抵消外框占宽（组内子项已各自抵消，组仅抵消自身 padding；独立项抵消完整单格宽），常态为后继间距减去弹性改宽负补偿
  private getAdvEntryMargin(entry: AdvancedToolBarV2Entry): LocalizedMargin {
    if (this.isBuoyMode()) {
      return this.makeMainAxisSpaceMargin(0);
    }
    if (this.isAdvEntryCollapsed(entry)) {
      const mainSize = this.isToolBarItemGroup(entry) ?
        this.getAdvGroupWrapperPadding(entry as ToolBarV2ItemGroup) :
        this.computeAdvSingleUnitWidth(entry as AdvancedToolBarV2Item);
      return this.makeCollapsedMainAxisMargin(mainSize);
    }
    const spacing = this.hasNextAdvAreaChild(entry) ? Util.lengthMetricsToVp(this.getEffectiveSpacing()) : 0;
    const compensator = this.getAdvAreaResizeMarginCompensator(entry);
    return this.makeMainAxisSpaceMargin(spacing - compensator);
  }

  private collectVisibleOverflowItems(hasOverflow: boolean): Set<AdvancedToolBarV2Item> {
    const visible: Set<AdvancedToolBarV2Item> = new Set();
    if (!hasOverflow) {
      return visible;
    }
    for (let i = 0; i < this.advEntries.length; i++) {
      const entry = this.advEntries[i];
      if (this.isToolBarItemGroup(entry)) {
        const group = entry as ToolBarV2ItemGroup;
        for (let j = 0; j < group.items.length; j++) {
          const child = group.items[j];
          if (this.isAdvOverflowTriggerActive(child) && this.shouldRenderAdvOverflowButtonItem(child)) {
            visible.add(child);
          }
        }
      } else {
        const item = entry as AdvancedToolBarV2Item;
        if (this.isAdvOverflowTriggerActive(item) && this.shouldRenderAdvOverflowButtonItem(item)) {
          visible.add(item);
        }
      }
    }
    return visible;
  }

  private isAdvItemRenderedWithHidden(item: AdvancedToolBarV2Item, hiddenSet: Set<AdvancedToolBarV2Item>,
    overflowVisible: Set<AdvancedToolBarV2Item>): boolean {
    if (this.isAdvOverflowTriggerActive(item)) {
      return overflowVisible.has(item);
    }
    return !hiddenSet.has(item);
  }

  private isAdvEntryRenderedWithHidden(entry: AdvancedToolBarV2Entry, hiddenSet: Set<AdvancedToolBarV2Item>,
    overflowVisible: Set<AdvancedToolBarV2Item>): boolean {
    if (this.isToolBarItemGroup(entry)) {
      const group = entry as ToolBarV2ItemGroup;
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
    const item = entry as AdvancedToolBarV2Item;
    if (this.isAdvOverflowTriggerActive(item)) {
      return overflowVisible.has(item);
    }
    return !hiddenSet.has(item) || this.shouldRenderAdvAreaResizeEntry(item);
  }

  private clearAdvExiting(): void {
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

  // 独立于 400ms 布局弹簧，用 300ms EaseOut 驱动退场项透明度归零，onFinish 校验版本号后统一卸载
  private startAdvExitingFade(uiContext: UIContext): void {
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

  private finishAdvExiting(token: number): void {
    if (token !== this.advExitingToken) {
      return;
    }
    this.clearAdvExiting();
  }

  private clearAdvEnteringMargins(): void {
    this.advEnteringMarginToken++;
    if (this.advEnteringMarginItems.size > 0) {
      this.advEnteringMarginItems = new Set();
    }
    if (this.advEnteringMarginEntries.size > 0) {
      this.advEnteringMarginEntries = new Set();
    }
    this.clearAdvExiting();
  }

  private updateAdvEnteringMargins(previousHidden: AdvancedToolBarV2Item[],
    nextHidden: AdvancedToolBarV2Item[], animate: boolean): boolean {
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
        this.isAdvOverflowTriggerActive(entry as AdvancedToolBarV2Item);

      if (isEntryRendered) {
        // 正在退场的条目重新变可见时直接撤出退场集合（回弹恢复），不再按新入场折叠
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
        // 尚未展开的待入场条目若再次隐藏，直接取消入场不进入退场；溢出菜单打开期间跳过溢出按钮退场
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
        const group = entry as ToolBarV2ItemGroup;
        for (let j = 0; j < group.items.length; j++) {
          const child = group.items[j];
          const wasChildRendered = this.isAdvItemRenderedWithHidden(child, prevHiddenSet, prevOverflowVisible);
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

  // 连挂两帧 postFrameCallback 确保新节点以折叠态完成至少一帧提交后再展开，并配 32ms 延迟回调兜底防卡死在隐藏态
  private scheduleAdvEnteringMarginRelease(): void {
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
    const doRelease = (): void => {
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

  private releaseAllAdvEnteringMargins(): void {
    if (this.advEnteringMarginItems.size === 0 && this.advEnteringMarginEntries.size === 0) {
      return;
    }
    const release = (): void => {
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

  private shouldRenderAdvAreaResizeEntry(entry: AdvancedToolBarV2Entry): boolean {
    return this.getAdvAreaResizeEntryMainLength(entry) !== undefined;
  }

  private isAdvAreaResizeHandleEdgeTitle(placement: ToolBarV2ItemPlacement, isStart: boolean): boolean {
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

  private getAdvAreaResizeHandleEdgeEntry(placement: ToolBarV2ItemPlacement,
    isStart: boolean): AdvancedToolBarV2Entry | undefined {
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

  private getAdvAreaResizeHandleEdgeRadius(placement: ToolBarV2ItemPlacement, isStart: boolean): number {
    const groupLength = this.getEffectiveToolBarCross();
    const maxRadius = Math.max(0, groupLength / 2);
    const entry = this.getAdvAreaResizeHandleEdgeEntry(placement, isStart);
    const group = entry !== undefined && this.isToolBarItemGroup(entry) ?
      entry as ToolBarV2ItemGroup : undefined;
    const raw = group?.style?.borderRadius ?? this.advancedToolBarModifier?.styleConfigsValue?.borderRadius;
    if (raw !== undefined) {
      const radius = Util.lengthMetricsToVp(raw);
      if (radius >= 0) {
        return Math.min(radius, maxRadius);
      }
    }
    return maxRadius;
  }

  private getAdvAreaResizeHandleArcCommands(placement: ToolBarV2ItemPlacement, isStart: boolean): string {
    const px = (value: number): number => this.getUIContext().vp2px(value);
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
    const toPoint = (main: number, cross: number): string => {
      const mainCoordinate = px(GROUP_RESIZE_HANDLE_SIZE / 2 + direction * main);
      const crossCoordinate = px(groupLength / 2 + cross);
      return this.isVertical() ? `${crossCoordinate} ${mainCoordinate}` : `${mainCoordinate} ${crossCoordinate}`;
    };
    return `M ${toPoint(endpointMain, startCross)} ` +
      `A ${px(arcRadius)} ${px(arcRadius)} 0 0 ${sweep} ${toPoint(endpointMain, endCross)}`;
  }

  private getAdvToolBarContentWidthHeigth(isW: boolean): Length {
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

  private getAdvContentAxisClamp(isW: boolean): Length | undefined {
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

  @Builder
  advToolBarContent(): void {
    Stack() {
      this.renderAdvArea(ToolBarV2ItemPlacement.LEADING)
      this.renderAdvArea(ToolBarV2ItemPlacement.TRAILING)
      this.renderAdvArea(ToolBarV2ItemPlacement.MAIN)
    }
    .id(`adv_content`)
    .width(this.getAdvToolBarContentWidthHeigth(true))
    .height(this.getAdvToolBarContentWidthHeigth(false))
    .hitTestBehavior(HitTestMode.Transparent)
    .onSizeChange((_oldValue: SizeOptions, newValue: SizeOptions) => {
      this.onAdvContentMainAxisSizeChange(newValue);
    })
    .constraintSize({
      maxWidth: this.getAdvContentAxisClamp(true),
      maxHeight: this.getAdvContentAxisClamp(false),
    })
  }

  private updateComputedAdvAreaRects(mainRef?: number, crossRef?: number): void {
    const placements: ToolBarV2ItemPlacement[] = [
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
          this.syncResizeHandleRectsForAdvArea(zone[0], 0, zone[1], crossSize, zone[2])
        } else {
          this.bridge.setAreaRect(zone[0], zone[1], 0, zone[2], crossSize);
          this.syncResizeHandleRectsForAdvArea(zone[0], zone[1], 0, zone[2], crossSize)
        }
      }
    }
  }

  private getComputedAdvZones(metrics: AdvZoneMetrics,
    mainSize: number): Array<[ToolBarV2ItemPlacement, number, number]> {
    const sizes: number[] = [metrics.leading, metrics.main, metrics.trailing];
    const placements: ToolBarV2ItemPlacement[] = [
      ToolBarV2ItemPlacement.LEADING, ToolBarV2ItemPlacement.MAIN, ToolBarV2ItemPlacement.TRAILING
    ];
    const starts: number[] = [0, 0, 0];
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
    const result: Array<[ToolBarV2ItemPlacement, number, number]> = [];
    for (let i = 0; i < placements.length; i++) {
      const size = Math.max(0, Math.min(sizes[i], mainSize));
      const start = Math.max(0, Math.min(mainSize - size, starts[i]));
      result.push([placements[i], start, size]);
    }
    return result;
  }

  private getAdvAccessibilityText(item: AdvancedToolBarV2Item): string | undefined {
    if (this.isBuoyRepresentativeItem(item)) {
      return '展开工具栏';
    }
    return item.accessibilityText as ESObject as string ?? item.content?.text as ESObject as string;
  }

  private getAdvAccessibilityDescription(item: AdvancedToolBarV2Item): string | undefined {
    if (this.isBuoyRepresentativeItem(item)) {
      return '展开工具栏';
    }
    return item.accessibilityDescription as ESObject as string ?? '';
  }

  private getAdvAccessibilityLevel(item: AdvancedToolBarV2Item): string {
    if (this.isBuoyRepresentativeItem(item)) {
      return 'auto';
    }
    return item.accessibilityLevel ?? 'auto';
  }

  private getFontSizeScale(): number {
    let context = this.getUIContext();
    let fontScaleSystem = (context.getHostContext() as common.UIAbilityContext)?.config?.fontSizeScale ?? 1;
    if (!this.isFollowSystem) {
      return 1;
    } else {
      return Math.min(fontScaleSystem, this.maxFontSizeScale);
    }
  }

  private isItemActivating(index: number): boolean {
    return this.localActivatedIndex === index && (this.toolBarList[index]?.state === ToolBarV2ItemState.ACTIVATE);
  }

  private getToolBarSymbolModifier(index: number): SymbolGlyphModifier | undefined {
    if (this.isItemActivating(index)) {
      return this.toolBarList[index]?.symbol?.activated;
    }
    return this.toolBarList[index]?.symbol?.normal;
  }

  private getIconColor(index: number): ResourceColor {
    if (this.isItemActivating(index)) {
      return this.toolBarList[index]?.image?.activatedColor?.color ?? this.theme.iconActivePrimaryColor;
    }
    return this.toolBarList[index]?.image?.color?.color ?? this.theme.iconPrimaryColor;
  }

  private getTextColor(index: number): ResourceColor {
    if (this.isItemActivating(index)) {
      return this.toolBarList[index]?.content.activatedColor?.color ?? this.theme.fontActivatedPrimaryColor;
    }
    return this.toolBarList[index]?.content.color?.color ?? this.theme.fontPrimaryColor;
  }

  private toLengthString(value?: LengthMetrics): string {
    if (value === undefined) {
      return '';
    }
    const length: number = value.value;
    let lengthString: string = '';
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

  private clickEventAction(index: number): void {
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

  private getItemGestureModifier(item: ToolBarV2Item, index: number): ButtonGestureModifier | undefined {
    if (!item?.icon) {
      return undefined;
    }
    let buttonGestureModifier: ButtonGestureModifier = new ButtonGestureModifier();
    buttonGestureModifier.gestureCallBack = (event: UIGestureEvent) => {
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
                    let context = this.getUIContext().getHostContext() as common.UIAbilityContext;
                    let mainWindowStage = context.windowStage.getMainWindowSync();
                    let properties: window.WindowProperties = mainWindowStage.getWindowProperties();
                    if (px2vp(properties.windowRect.height) > SCREEN_WIDTH_BREAK_POINT) {
                      this.itemCardTextMaxLine = VERTICAL_SCREEN_TEXT_MAX_LINES;
                    } else {
                      this.itemCardTextMaxLine = HORIZONTAL_SCREEN_TEXT_MAX_LINES;
                    }
                  } catch (err) {
                    let code: number = (err as BusinessError)?.code;
                    let message: string = (err as BusinessError)?.message;
                    hilog.error(0x3900, 'Ace',
                      `ToolBarV2 get window height failed, code: ${code}, message: ${message}`);
                  }
                },
                maskColor: Color.Transparent,
                isModal: true,
                backgroundBlurStyle: BlurStyle.COMPONENT_ULTRA_THICK,
                backgroundColor: Color.Transparent,
                shadow: ShadowStyle.OUTER_DEFAULT_LG,
                cornerRadius: $r('sys.float.corner_radius_level10'),
                width: this.fontSize === MAX_FONT_SIZE ? MAX_DIALOG : MIN_DIALOG
              }).then((dialogId: number) => {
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
            })
        )
        return;
      }
      event.clearGestures();
    }
    return buttonGestureModifier;
  }

  private isToolBarItemGroup(item: AdvancedToolBarV2Entry): boolean {
    return item instanceof ToolBarV2ItemGroup;
  }

  private castToolBarV2ItemAsAdvanced(item: ToolBarV2Item): AdvancedToolBarV2Item {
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

  private buildAdvEntries(): void {
    this.clearAdvEnteringMargins();
    this.advPrevOverflowVisible.clear();
    for (let k = 0; k < this.advEntries.length; k++) {
      const oldEntry = this.advEntries[k];
      if (this.isToolBarItemGroup(oldEntry)) {
        const group = oldEntry as ToolBarV2ItemGroup;
        for (let j = 0; j < group.items.length; j++) {
          group.items[j].onStructureChange = undefined;
        }
      } else if (oldEntry instanceof AdvancedToolBarV2Item) {
        oldEntry.onStructureChange = undefined;
      }
    }

    const list = this.toolBarList;
    const previousEntries: Array<AdvancedToolBarV2Item | ToolBarV2ItemGroup> = this.advEntries;
    this.advItemOriginalIndex = new Map();
    const entries: Array<AdvancedToolBarV2Entry> = [];
    const groupMap: Map<string, ToolBarV2ItemGroup> = new Map();
    this.advTitleConfigs = undefined;
    let overflowItem: AdvancedToolBarV2Item | undefined = undefined;

    for (let i = 0; i < list.length; i++) {
      const item = this.castToolBarV2ItemAsAdvanced(list[i]);

      this.advItemOriginalIndex.set(item, i);

      if (item.titleConfigs) { // advTitleConfigs为undefined时才处理，保证只有第一个生效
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

    // 条目实例变了（列表被整体替换、增删）才让 ForEach 子节点重建：被复用的子节点内部闭包
    // 捕获的是旧实例，无法重绑，用旧实例判断可见性会把本该收纳的 item 判成可见。
    // 同一批实例的原地变更（如运行时改 displayPriority）不重建，避免闪烁。
    if (!this.isSameAdvEntries(previousEntries, entries)) {
      this.advEntriesRevision++;
    }

    for (let k = 0; k < entries.length; k++) {
      const entry = entries[k];
      if (this.isToolBarItemGroup(entry)) {
        const group = entry as ToolBarV2ItemGroup;
        for (let j = 0; j < group.items.length; j++) {
          group.items[j].onStructureChange = () => this.rebuildAdvState();
        }
      } else if (entry instanceof AdvancedToolBarV2Item) {
        entry.onStructureChange = () => this.rebuildAdvState();
      }
    }

    if (this.advWrappedItems.size > 0) {
      const alive: Set<ToolBarV2Item> = new Set();
      for (let i = 0; i < list.length; i++) {
        if (!(list[i] instanceof AdvancedToolBarV2Item)) {
          alive.add(list[i]);
        }
      }
      const stale: ToolBarV2Item[] = [];
      this.advWrappedItems.forEach((_v: AdvancedToolBarV2Item, k: ToolBarV2Item) => {
        if (!alive.has(k)) {
          stale.push(k);
        }
      });
      for (let i = 0; i < stale.length; i++) {
        this.advWrappedItems.delete(stale[i]);
      }
    }
  }

  // 新旧条目是否为同一批实例；组按其叶子实例逐项比较
  private isSameAdvEntries(previous: Array<AdvancedToolBarV2Item | ToolBarV2ItemGroup>,
    next: Array<AdvancedToolBarV2Item | ToolBarV2ItemGroup>): boolean {
    if (previous.length !== next.length) {
      return false;
    }
    for (let i: number = 0; i < next.length; i++) {
      const a: AdvancedToolBarV2Item | ToolBarV2ItemGroup = previous[i];
      const b: AdvancedToolBarV2Item | ToolBarV2ItemGroup = next[i];
      if (this.isToolBarItemGroup(a) || this.isToolBarItemGroup(b)) {
        if (!this.isToolBarItemGroup(a) || !this.isToolBarItemGroup(b)) {
          return false;
        }
        const groupA: ToolBarV2ItemGroup = a as ToolBarV2ItemGroup;
        const groupB: ToolBarV2ItemGroup = b as ToolBarV2ItemGroup;
        if (groupA.items.length !== groupB.items.length) {
          return false;
        }
        for (let j: number = 0; j < groupB.items.length; j++) {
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

  aboutToDisappear(): void {
    this.clearAdvEnteringMargins();
    this.cancelAdvTitleShowTimer();
    this.cancelAdvTitleHideTimer();
    this.attachAdvModifier(undefined);
    this.getUIContext()
      .getHostContext()?.getApplicationContext()?.offSystemConfigurationUpdated(this.sysConfigUpdatedCallback);
  }

  private cancelAdvTitleShowTimer(): void {
    if (this.advTitleShowTimer >= 0) {
      clearTimeout(this.advTitleShowTimer);
      this.advTitleShowTimer = -1;
    }
  }

  private cancelAdvTitleHideTimer(): void {
    if (this.advTitleHideTimer >= 0) {
      clearTimeout(this.advTitleHideTimer);
      this.advTitleHideTimer = -1;
    }
  }

  private getAdvExplicitColor(color: ColorMetrics | undefined): ResourceColor | undefined {
    if (color === undefined || color === null) {
      return undefined;
    }
    if (typeof color.autoRefresh === 'function') {
      color.autoRefresh(true);
    }
    return color as ESObject as ResourceColor;
  }

  // 跨 SO / js 调用方可能传进非字符串：先判类型，避免 raw.trim() 抛异常把整棵子树打断
  private getAdvItemGroupId(item: AdvancedToolBarV2Item): string | undefined {
    const raw: Object | undefined = item.groupID;
    if (typeof raw !== 'string') {
      return undefined;
    }
    const trimmed = raw.trim();
    return trimmed === '' ? undefined : trimmed;
  }

  private getAdvOverflowMenuFlatItems(): AdvancedToolBarV2Item[] {
    const groups = this.getAdvOverflowMenuGroups();
    const result: AdvancedToolBarV2Item[] = [];
    for (let i = 0; i < groups.length; i++) {
      for (let j = 0; j < groups[i].items.length; j++) {
        result.push(groups[i].items[j]);
      }
    }
    return result;
  }

  private getAdvOverflowMenuGroups(): Array<AdvOverflowMenuGroup> {
    const items = this.getAdvOverflowMenuItems();
    const groups: Array<AdvOverflowMenuGroup> = [];
    const groupIndex: Map<string, number> = new Map();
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
    // 菜单分组跟随工具栏分组的从左到右顺序：按组内最早声明的成员排序，
    // 组内保持优先级降序（同优先级按声明序升序）
    groups.sort((a: AdvOverflowMenuGroup, b: AdvOverflowMenuGroup) => {
      return this.getGroupFirstDeclarationIndex(a) - this.getGroupFirstDeclarationIndex(b);
    });
    return groups;
  }

  private getAdvSubtitleDefaultColor(themed: ResourceColor): ResourceColor {
    const resource: ResourceColor = $r('sys.color.font_secondary');
    return resource !== undefined ? resource : themed;
  }

  private getAdvSubtitleFontColor(): ResourceColor {
    const themed: ResourceColor = this.theme.fontSecondaryColor;
    return this.getAdvExplicitColor(this.advTitleConfigs?.subTitleStyle?.fontColor) ??
      this.getAdvSubtitleDefaultColor(themed);
  }

  private getAdvTitleContentKey(content: ResourceStr | undefined): string {
    if (content === undefined || content === null) {
      return '';
    }
    if (typeof content === 'string') {
      return `s:${content}`;
    }
    const resource = content as Resource;
    return `r:${resource.id ?? ''}_${resource.type ?? ''}`;
  }

  private getAdvTitleDefaultColor(themed: ResourceColor): ResourceColor {
    const resource: ResourceColor = $r('sys.color.font_primary');
    return resource !== undefined ? resource : themed;
  }

  private getAdvTitleFontColor(): ResourceColor {
    // 读一次 theme 只为建立依赖：颜色模式变化时本节点才会重新求值（与 item 颜色同一机制）。
    // 返回值不能用它——主题回调给的是“当前模式的实色”，切过去不会变；默认色必须用系统颜色资源。
    const themed: ResourceColor = this.theme.fontPrimaryColor;
    return this.getAdvExplicitColor(this.advTitleConfigs?.style?.fontColor) ??
      this.getAdvTitleDefaultColor(themed);
  }

  // 标题按声明顺序插入所属 zone：返回插入位，-1 表示不插进 zone（跟随分组或不是本 zone）
  private getAdvTitleInsertIndex(placement: ToolBarV2ItemPlacement): number {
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

  // menuItemDivider 与 menuItemGroupDivider 共用同一套默认值，避免组内/组间分隔线线宽、
  // 缩进与颜色不一致（Menu 的 item 内容左右已内缩 4vp，缩进交给 Menu padding 承担）
  private getDefaultOverflowDivider(): DividerStyleOptions {
    return {
      strokeWidth: LengthMetrics.vp(0.5),
      startMargin: LengthMetrics.vp(0),
      endMargin: LengthMetrics.vp(0),
      color: $r('sys.color.comp_divider'),
    };
  }

  private getEntryDeclIndex(entry: AdvancedToolBarV2Entry): number {
    if (this.isToolBarItemGroup(entry)) {
      const group = entry as ToolBarV2ItemGroup;
      return group.items.length > 0 ? this.computeFlatIndex(group.items[0]) : Number.MAX_SAFE_INTEGER;
    }
    return this.computeFlatIndex(entry as AdvancedToolBarV2Item);
  }

  private getGroupFirstDeclarationIndex(group: AdvOverflowMenuGroup): number {
    let first = Number.MAX_SAFE_INTEGER;
    for (let i = 0; i < group.items.length; i++) {
      const index = this.computeFlatIndex(group.items[i]);
      if (index >= 0 && index < first) {
        first = index;
      }
    }
    return first;
  }

  private hasAdvOverflowGroups(): boolean {
    if (!this.isValidDivider(this.getOverflowMenuStyle()?.menuItemGroupDivider)) {
      return false;
    }
    for (let i = 0; i < this.advHiddenItems.length; i++) {
      const item = this.advHiddenItems[i];
      // builder 项不会进入溢出菜单，这里与 getAdvOverflowMenuItems 保持一致地跳过
      if (item.builder !== undefined) {
        continue;
      }
      if (this.getAdvItemGroupId(item) !== undefined) {
        return true;
      }
    }
    return false;
  }

  private hasAdvSubtitleContent(): boolean {
    const content = this.advTitleConfigs?.subTitleContent;
    if (content === undefined || content === null) {
      return false;
    }
    if (typeof content === 'string') {
      // 空串与纯空白都视为无副标题，不为副标题创建节点
      return content.trim() !== '';
    }
    const resolved = this.resolveAdvTextResource(content);
    if (resolved === undefined) {
      // 解析失败时不建副标题节点（与标题一致）
      return false;
    }
    return resolved.trim() !== '';
  }

  private hasAdvTitleContent(): boolean {
    const content = this.advTitleConfigs?.content;
    if (content === undefined || content === null) {
      return false;
    }
    if (typeof content === 'string') {
      return content !== '';
    }
    const resolved = this.resolveAdvTextResource(content);
    if (resolved === undefined) {
      // 解析失败的 Resource 不建标题节点：内容无法确认时宁可不上节点，也不留一个空标题
      return false;
    }
    return resolved !== '';
  }

  onAdvTitleVisibleChange(): void {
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

  private playAdvTitleVisibilityTransition(visible: boolean): void {
    const version = ++this.advTitleTransitionVersion;
    if (this.isVertical() || this.advTitleConfigs === undefined) {
      this.advTitleGone = !visible;
      this.advTitleBlur = 0;
      this.advTitleOpacity = 1;
      return;
    }
    if (visible) {
      // 出现：500ms 线性，模糊 12vp -> 0、不透明度 0 -> 1。
      // 隐藏结束时标题节点已经被摘掉，所以这里先把起始态渲染一帧，下一帧再启动动画；
      // 同一帧里“设起始态 + animateTo 到终态”，新节点头一帧就是终态，过渡会被吃掉。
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
    // 消失：300ms 线性，模糊 0 -> 12vp、不透明度 1 -> 0。
    // 和出现对称：下一帧再启动动画，两个方向的挂起定时器都要先取消。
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

  // Resource 内容只有在能同步解析时才判断空串；解析失败（非字符串资源、资源不存在、
  // 没有 resourceManager 的环境）时保持原行为，按“有内容”处理
  private resolveAdvTextResource(content: ResourceStr | undefined): string | undefined {
    if (content === undefined || content === null || typeof content === 'string') {
      return undefined;
    }
    const resource = content as Resource;
    const resourceId = resource.id;
    if (resourceId === undefined || resourceId === null) {
      hilog.error(0x3900, 'Ace', 'ToolBarV2 title content resource has no id, skip rendering the title');
      return undefined;
    }
    try {
      const resolved: string = getContext().resourceManager.getStringSync(resource.id);
      return resolved;
    } catch (err) {
      let code: number = (err as BusinessError)?.code;
      let message: string = (err as BusinessError)?.message;
      hilog.error(0x3900, 'Ace',
        `ToolBarV2 resolve title content resource failed, id: ${resourceId}, code: ${code}, message: ${message}`);
      return undefined;
    }
  }

  // 列表重建必须在一个动画作用域内一次性提交。
  // animateTo 在执行闭包前会先同步刷新挂起的 UI：如果在此之前已经改过 advEntries，
  // 并把“按 key 迁移中”的 advHiddenItems 写回（迁移失败时是空集合），ForEach 会先按这个
  // 中间态把本该收纳的 item 建成可见节点，computeAdvVisibility 提交后再在同一个动画
  // 作用域里把它们删掉。toolBarList 元素数量不变时，这些同帧“先建后删”的节点删不掉，
  // 成为溢出边框的孤儿节点；此时 advHiddenItems 已经正确，后续任何重算都修不回来，
  // 只有拖动滑杆让 key 再次变化才会被 ForEach 认领后删除。
  // 因此：整段重建放进同一个 animateTo 闭包（闭包前的刷新发生在任何状态修改之前），
  // 可见性提交改为同步执行，保证一帧只按最终状态渲染一次。
  private rebuildAdvState(animate: boolean = true): void {
    const rebuild = (): void => {
      if (this.advTitleConfigs !== undefined) {
        this.advTitleConfigs.onChange = undefined;
      }
      this.advTitleDeclItem = undefined;
      this.advTitleDeclIndex = -1;
      this.advTitleRenderWidth = 0;
      // 标题 placement/内容/样式变化后，区域组成会变，渲染用的区域宽度缓存必须失效，
      // 否则会拿旧 placement 的 leading/trailing 宽度定位 MAIN，出现 MAIN 与标题重叠。
      this.advRenderMetricsCache = undefined;
      this.advRenderMetricsKey = '';
      this.advMainFlowOffset = 0;
      this.advMainClamped = false;
      this.buoyContext.advEntries = this.advEntries;
      // 这里不直接清空 advHiddenItems：宽度骤变时重建可能先于测量完成发生，
      // 清空会让界面出现一帧“全部 item 放出、互相挤在一起”的闪烁。
      // 但列表重建会换新实例，旧的引用失效，必须按 key 迁移到新实例后再重算。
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

  private getAdvTitleSignature(): string {
    const configs = this.advTitleConfigs;
    if (configs === undefined) {
      return '';
    }
    const content = configs.content;
    let contentKey = '';
    if (typeof content === 'string') {
      contentKey = content;
    } else if (content !== undefined && content !== null) {
      const resource = content as Resource;
      contentKey = `${resource.id}_${resource.type ?? ''}`;
    }
    const subtitle = configs.subTitleContent;
    let subtitleKey = '';
    if (typeof subtitle === 'string') {
      subtitleKey = subtitle;
    } else if (subtitle !== undefined && subtitle !== null) {
      const subtitleResource = subtitle as Resource;
      subtitleKey = `${subtitleResource.id}_${subtitleResource.type ?? ''}`;
    }
    const style = configs.style;
    const fontSize = style?.fontSize;
    const subtitleStyle = configs.subTitleStyle;
    const subtitleFontSize = subtitleStyle?.fontSize;
    // minLength 只是标题区域的最小宽度，不影响文本自然宽度；不能进签名，
    // 否则切 minLength 会清零自然宽度、退回 budget*0.5 的兜底宽度，标题区域突变。
    return `${contentKey}|${fontSize?.value ?? ''}_${fontSize?.unit ?? ''}|` +
      `${style?.fontWeight ?? ''}|${subtitleKey}|` +
      `${subtitleFontSize?.value ?? ''}_${subtitleFontSize?.unit ?? ''}|${subtitleStyle?.fontWeight ?? ''}`;
  }

  private computeFlatIndex(target: AdvancedToolBarV2Item): number {
    return this.advItemOriginalIndex.get(target) ?? -1;
  }

  private setItemContentBuilder(item: AdvancedToolBarV2Item): boolean {
    this.itemContentBuilder = item.builder;
    return this.itemContentBuilder ? true : false;
  }

  private getEffectiveDirection(): Axis {
    return this.bridge?.directionValue ?? this.advancedToolBarModifier?.directionValue ?? Axis.Horizontal;
  }

  private getEffectiveSpacing(): LengthMetrics {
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

  private getEffectiveMainAxisLength(): LengthMetrics {
    return this.advancedToolBarModifier?.mainAxisLengthValue ?? LengthMetrics.percent(1);
  }

  // 主轴预算：固定长度时直接使用配置值，不依赖 onSizeChange 是否首帧回调；百分比时等待实测
  private getAdvMainAxisBudget(percentRef?: number): number {
    const configured: LengthMetrics = this.getEffectiveMainAxisLength();
    if (configured.unit !== LengthUnit.PERCENT) {
      return Math.max(0, Util.lengthMetricsToVp(configured));
    }
    if (percentRef !== undefined) {
      return Math.max(0, Util.lengthMetricsToVp(configured, percentRef));
    }
    return Math.max(0, this.advMainAxisSize);
  }

  private getConstrainedAdvMainAxisLength(percentRef?: number): number {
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

  private getEffectiveCrossAxisLength(): LengthMetrics {
    return this.advancedToolBarModifier?.crossAxisLengthValue ?? LengthMetrics.vp(DEFAULT_TOOLBAR_HEIGHT);
  }

  private getEffectiveToolBarCross(percentRef?: number): number {
    const cross = this.getEffectiveCrossAxisLength();
    return cross ? Util.lengthMetricsToVp(cross, percentRef) : DEFAULT_TOOLBAR_HEIGHT;
  }

  private getHalfCrossAxis(): string {
    const cross = this.getEffectiveCrossAxisLength();
    const halfValue = (cross ? Util.lengthMetricsToVp(cross) : DEFAULT_TOOLBAR_HEIGHT) / 2;
    return `${halfValue}vp`;
  }

  private getEffectiveBorderRadius(): Length {
    const style = this.advancedToolBarModifier?.styleConfigsValue;
    if (style?.borderRadius) {
      return this.toLengthString(style.borderRadius);
    }
    return this.getHalfCrossAxis();
  }

  private isBorderRadiusHalfCrossAxis(placement: ToolBarV2ItemPlacement, isStart: boolean): boolean {
    const cross = this.getEffectiveToolBarCross();
    if (cross <= 0 || this.isAdvAreaResizeHandleEdgeTitle(placement, isStart)) {
      return false;
    }
    const radius = this.getAdvAreaResizeHandleEdgeRadius(placement, isStart);
    return radius >= cross / 2 - 0.5;
  }

  private getEffectiveBorderWidth(): Length {
    const style = this.advancedToolBarModifier?.styleConfigsValue;
    if (style?.borderWidth) {
      return this.toLengthString(style.borderWidth);
    }
    return 0;
  }

  private getEffectiveBorderColor(): ResourceColor {
    const style = this.advancedToolBarModifier?.styleConfigsValue;
    if (style?.borderColor) {
      return style.borderColor.color;
    }
    return Color.Transparent;
  }

  private getEffectiveGroupBorderRadius(group?: ToolBarV2ItemGroup): Length {
    if (group?.style?.borderRadius) {
      return this.toLengthString(group.style.borderRadius);
    }
    const style = this.advancedToolBarModifier?.styleConfigsValue;
    if (style?.borderRadius) {
      return this.toLengthString(style.borderRadius);
    }
    return this.getHalfCrossAxis();
  }

  private getEffectiveGroupBorderWidth(group?: ToolBarV2ItemGroup): Length {
    if (group?.style?.borderWidth) {
      return this.toLengthString(group.style.borderWidth);
    }
    const style = this.advancedToolBarModifier?.styleConfigsValue;
    if (style?.borderWidth) {
      return this.toLengthString(style.borderWidth);
    }
    return 0;
  }

  private getEffectiveGroupBorderColor(group?: ToolBarV2ItemGroup): ResourceColor {
    if (group?.style?.borderColor) {
      return group.style.borderColor.color;
    }
    const style = this.advancedToolBarModifier?.styleConfigsValue;
    if (style?.borderColor) {
      return style.borderColor.color;
    }
    return Color.Transparent;
  }

  private getEffectiveGroupBg(group?: ToolBarV2ItemGroup): ResourceColor {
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
    return $r('sys.color.comp_background_primary');
  }

  private getEffectiveBackgroundBlurStyle(): BlurStyle {
    if (this.getEffectiveSystemBackgroundMaterial()) {
      return BlurStyle.NONE;
    }
    return this.advancedToolBarModifier?.styleConfigsValue?.backgroundBlurStyle ?? BlurStyle.NONE;
  }

  private getEffectiveSystemBackgroundMaterial(): uiMaterial.Material | undefined {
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

  private resolveItemMaterial(): uiMaterial.Material | undefined {
    return this.shouldUseEffectComponent() ? this.getECSubMaterial() : this.getEffectiveSystemBackgroundMaterial();
  }

  private resolveGroupMaterial(): uiMaterial.Material | undefined {
    return this.shouldUseEffectComponent() ? this.getECSubMaterial() : this.getEffectiveSystemBackgroundMaterial();
  }

  private shouldUseEffectComponent(): boolean {
    if (this.advEffectComponentDecided) {
      return this.advEffectComponentEnabled;
    }
    return enableEffectComponent(this.getEffectiveSystemBackgroundMaterial());
  }

  private decideAdvEffectComponent(): void {
    if (this.advEffectComponentDecided) {
      return;
    }
    this.advEffectComponentDecided = true;
    // advEntries 的每个条目即一个分组单元：带 groupID 的按 groupID 聚合成组，
    // 无 groupID 的子项各自独立成组，均参与计数
    let groupCount: number = this.advEntries.length;
    this.advEffectComponentEnabled =
      groupCount > 1 && enableEffectComponent(this.getEffectiveSystemBackgroundMaterial());
  }

  private getECMaterial(): uiMaterial.Material | undefined {
    return createECMaterial(this.getEffectiveSystemBackgroundMaterial());
  }

  private getECSubMaterial(): uiMaterial.Material | undefined {
    return createSubECMaterial(this.getEffectiveSystemBackgroundMaterial());
  }

  private getEffectiveItemHoverBg(item: AdvancedToolBarV2Item): ResourceColor {
    return $r('sys.color.ohos_id_color_hover');
  }

  private getEffectiveItemIconColor(item: AdvancedToolBarV2Item): ResourceColor {
    if (item.isActivated()) {
      const useOnPrimary = this.isItemOnlyIcon(item) && this.hasActivatedBg(item);
      const defaultColor = useOnPrimary ? this.theme.iconOnPrimaryColor : this.theme.iconActivePrimaryColor;
      const icon = item.icon;
      if (icon instanceof ToolBarV2SymbolGlyph) {
        return defaultColor;
      }
      return (icon as ToolBarV2ItemImage)?.activatedColor?.color ??
        (icon as ToolBarV2ItemImage)?.color?.color ??
        defaultColor;
    }
    const icon = item.icon;
    if (icon instanceof ToolBarV2SymbolGlyph) {
      return this.theme.iconPrimaryColor;
    }
    return (icon as ToolBarV2ItemImage)?.color?.color ?? this.theme.iconPrimaryColor;
  }

  private getEffectiveItemTextColor(item: AdvancedToolBarV2Item): ResourceColor {
    if (item.isActivated()) {
      return item.content?.activatedColor?.color ?? this.theme.fontActivatedPrimaryColor;
    }
    return item.content?.color?.color ?? this.theme.fontSecondaryColor;
  }

  private getEffectiveItemFontSize(): Resource | number {
    const raw = this.advancedToolBarModifier?.styleConfigsValue?.fontSize;
    if (raw) {
      return raw.value;
    }
    return $r('sys.float.ohos_id_text_size_caption');
  }

  private getEffectiveTitleFontSize(): number {
    const raw = this.advTitleConfigs?.style?.fontSize;
    if (raw) {
      return Util.lengthMetricsToVp(raw);
    }
    return DEFAULT_TITLE_FONT_SIZE;
  }

  private getEffectiveTitleFontWeight(): FontWeight {
    return this.advTitleConfigs?.style?.fontWeight ?? DEFAULT_TITLE_FONT_WEIGHT;
  }

  private getEffectiveSubtitleFontSize(): number {
    const raw = this.advTitleConfigs?.subTitleStyle?.fontSize;
    if (raw) {
      return Util.lengthMetricsToVp(raw);
    }
    return DEFAULT_SUBTITLE_FONT_SIZE;
  }

  private getEffectiveSubtitleFontWeight(): FontWeight {
    return this.advTitleConfigs?.subTitleStyle?.fontWeight ?? DEFAULT_SUBTITLE_FONT_WEIGHT;
  }

  private getEffectiveTitleMinLength(): number {
    const raw = this.advTitleConfigs?.style?.minLength;
    if (raw) {
      return Util.lengthMetricsToVp(raw);
    }
    return DEFAULT_TITLE_MIN_LENGTH;
  }

  private getEffectiveStyleStateEffect(): boolean {
    return this.advancedToolBarModifier?.styleConfigsValue?.stateEffect ?? DEFAULT_STYLE_STATE_EFFECT;
  }

  private getEffectiveGroupPadding(group: ToolBarV2ItemGroup | undefined): Padding {
    const p = group?.style?.padding;
    const sp = this.advancedToolBarModifier?.styleConfigsValue?.padding;
    const mainStart = p?.mainAxisStart ? Util.lengthMetricsToVp(p.mainAxisStart)
      : (sp?.mainAxisStart ? Util.lengthMetricsToVp(sp.mainAxisStart) : GROUP_MAIN_AXIS_PADDING);
    const mainEnd = p?.mainAxisEnd ? Util.lengthMetricsToVp(p.mainAxisEnd)
      : (sp?.mainAxisEnd ? Util.lengthMetricsToVp(sp.mainAxisEnd) : GROUP_MAIN_AXIS_PADDING);
    const result: Padding = {};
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

  private getEffectiveItemPressedBg(item: AdvancedToolBarV2Item): ResourceColor {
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
    return $r('sys.color.ohos_id_color_click_effect');
  }

  private getGroupStateEffectByItem(item: AdvancedToolBarV2Item): boolean | undefined {
    for (let i = 0; i < this.advEntries.length; i++) {
      const entry = this.advEntries[i];
      if (this.isToolBarItemGroup(entry)) {
        const group = entry as ToolBarV2ItemGroup;
        for (let j = 0; j < group.items.length; j++) {
          if (group.items[j] === item) {
            return group.style?.stateEffect;
          }
        }
      }
    }
    return undefined;
  }

  private hasActivatedBg(item: AdvancedToolBarV2Item): boolean {
    if (!item.activatedBackgroundColor) {
      return false;
    }
    const c = item.activatedBackgroundColor;
    return c.alpha !== 0 || c.red !== 0 || c.green !== 0 || c.blue !== 0;
  }

  private getDefaultItemBg(): ResourceColor {
    if (this.getEffectiveSystemBackgroundMaterial()) {
      return Color.Transparent;
    }
    const style = this.advancedToolBarModifier?.styleConfigsValue;
    if (style?.backgroundColor) {
      return style.backgroundColor.color;
    }
    return $r('sys.color.comp_background_primary');
  }

  private getEffectiveItemActivatedBg(item: AdvancedToolBarV2Item): ResourceColor {
    if (item.isActivated() && this.isItemOnlyIcon(item) && this.hasActivatedBg(item)) {
      return item.activatedBackgroundColor!.color;
    }
    return Color.Transparent;
  }

  private getEffectiveItemState(item: AdvancedToolBarV2Item): ToolBarV2ItemState {
    const s = item.state;
    if (s === ToolBarV2ItemState.ENABLE || s === ToolBarV2ItemState.DISABLE || s === ToolBarV2ItemState.ACTIVATE) {
      return s;
    }
    return ToolBarV2ItemState.ENABLE;
  }

  private advClickEventAction(item: AdvancedToolBarV2Item): void {
    if (this.getEffectiveItemState(item) === ToolBarV2ItemState.DISABLE) {
      return;
    }
    const flatIndex = this.computeFlatIndex(item);
    item.action && item.action(flatIndex);
  }

  private getEffectiveItemDisplayBg(item: AdvancedToolBarV2Item): ResourceColor {
    if (this.getEffectiveItemState(item) === ToolBarV2ItemState.DISABLE) {
      return Color.Transparent;
    }
    if (this.advHoveredItems.has(item)) {
      return this.getEffectiveItemHoverBg(item);
    }
    return Color.Transparent;
  }

  private getEffectiveItemInnerDisplayBg(item: AdvancedToolBarV2Item): ResourceColor {
    return this.getEffectiveItemActivatedBg(item);
  }

  private setItemHovered(item: AdvancedToolBarV2Item, isHover: boolean): void {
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

  private getEffectivePadding(): Padding {
    const p = this.advancedToolBarModifier?.styleConfigsValue?.padding;
    const mainStart = p?.mainAxisStart ? Util.lengthMetricsToVp(p.mainAxisStart) : DEFAULT_MAIN_AXIS_PADDING;
    const mainEnd = p?.mainAxisEnd ? Util.lengthMetricsToVp(p.mainAxisEnd) : DEFAULT_MAIN_AXIS_PADDING;
    const result: Padding = {};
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

  private isItemWithIconAndText(item?: AdvancedToolBarV2Item): boolean {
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

  private clampMainAxis(raw: number, item?: AdvancedToolBarV2Item): number {
    if (this.isItemWithIconAndText(item)) {
      return Math.max(DEFAULT_ITEM_MAIN_AXIS, Math.min(MAX_ITEM_MAIN_AXIS, raw));
    }
    return raw;
  }

  private clampCrossAxis(raw: number): number {
    const max = Util.lengthMetricsToVp(this.getEffectiveCrossAxisLength());
    return Math.min(max, Math.max(0, raw));
  }

  private getEffectiveItemWidth(item?: AdvancedToolBarV2Item): LengthMetrics {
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

  private isItemOnlyIcon(item?: AdvancedToolBarV2Item): boolean {
    return !!item?.icon && (!item.content || !item.content.text || item.isShowText === false);
  }

  private getEffectiveItemHeight(item?: AdvancedToolBarV2Item): LengthMetrics {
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

  private getItemsByPlacement(placement: ToolBarV2ItemPlacement): Array<AdvancedToolBarV2Entry> {
    const result: Array<AdvancedToolBarV2Entry> = [];
    for (let i = 0; i < this.advEntries.length; i++) {
      const entry = this.advEntries[i];
      const entryPlacement = ToolBarParamUtils.getEffectivePlacement((entry as ToolBarV2ItemGroup).placement);
      if (entryPlacement === placement) {
        result.push(entry);
      }
    }
    return result;
  }

  private getEntryKey(item: AdvancedToolBarV2Entry, index: number): string {
    if (this.isToolBarItemGroup(item)) {
      const group = item as ToolBarV2ItemGroup;
      return `group_${index}_${group.items.length}`;
    }
    const advItem = item as AdvancedToolBarV2Item;
    return `item_${index}_${advItem.id ?? ''}`;
  }

  private getGroupItemKey(item: AdvancedToolBarV2Item, index: number): string {
    return item.id ?? `group_item_${index}`;
  }

  // 只有下限：负数/非有限值/非数字按默认优先级处理；大于 0 的任意有限值都有效，
  // 数值越大越晚被收纳。没有上限，也就不存在“设到某个值就永久显示”的约定：
  // 想让某一项尽量常驻，请给它一个足够大的值。
  private normalizeDisplayPriority(item: AdvancedToolBarV2Item): number {
    const raw: number | undefined | null = item.displayPriority;
    if (raw === undefined || raw === null) {
      return DISPLAY_PRIORITY_DEFAULT;
    }
    if (typeof raw !== 'number' || !Number.isFinite(raw) || raw < DISPLAY_PRIORITY_MIN) {
      return DISPLAY_PRIORITY_DEFAULT;
    }
    return raw;
  }

  private collectAdvPriorityEntries(): Array<AdvPriorityEntry> {
    const entries: Array<AdvPriorityEntry> = [];
    for (let i = 0; i < this.toolBarList.length; i++) {
      const item = this.castToolBarV2ItemAsAdvanced(this.toolBarList[i]);
      // 自定义 builder 项与普通项一样参与 displayPriority 收纳（空间不足时可被折叠隐藏）
      if (item.titleConfigs !== undefined || item.isShowOverflowMenu === true) {
        continue;
      }
      entries.push({ item: item, index: i, priority: this.normalizeDisplayPriority(item) });
    }
    return entries;
  }

  private getAdvFoldOrder(entries: Array<AdvPriorityEntry>): Array<AdvPriorityEntry> {
    const forcedHidden: Array<AdvPriorityEntry> = [];
    const foldables: Array<AdvPriorityEntry> = [];
    for (let i = 0; i < entries.length; i++) {
      if (entries[i].priority <= DISPLAY_PRIORITY_MIN) {
        forcedHidden.push(entries[i]);
      } else {
        foldables.push(entries[i]);
      }
    }
    foldables.sort((a: AdvPriorityEntry, b: AdvPriorityEntry) => {
      if (a.priority !== b.priority) {
        return a.priority - b.priority;
      }
      // 同优先级：后声明先收
      return b.index - a.index;
    });
    return forcedHidden.concat(foldables);
  }

  private isAdvOverflowTrigger(item: AdvancedToolBarV2Item): boolean {
    return item.isShowOverflowMenu === true;
  }

  private isAdvOverflowTriggerActive(item: AdvancedToolBarV2Item): boolean {
    // 竖向同样会收纳 item，溢出按钮需要保留并弹出菜单（Placement.Right）
    return this.isAdvOverflowTrigger(item);
  }

  // builder 项没有菜单表现形式（无文本/图标/action），列不进溢出菜单；
  // 只有至少一个普通项被收纳时，溢出按钮才有可展示的内容。
  private isAdvOverflowNeeded(hidden: Set<AdvancedToolBarV2Item>): boolean {
    for (const item of hidden) {
      if (item.builder === undefined) {
        return true;
      }
    }
    return false;
  }

  private hasAdvOverflowItems(): boolean {
    // 该函数在渲染路径上被频繁调用，直接在数组上判断，避免每次新建 Set
    for (let i = 0; i < this.advHiddenItems.length; i++) {
      if (this.advHiddenItems[i].builder === undefined) {
        return true;
      }
    }
    return false;
  }

  // item 实例被重建（例如外部重建列表）后，advHiddenItems 里存的是旧实例的引用，
  // 用引用比较会让所有 item 都被判成“可见”，于是全部放出来互相重叠。
  // 这里按 key（id 优先，其次文本）把收纳集合迁移到新实例上。
  private remapAdvHiddenItems(previous: AdvancedToolBarV2Item[]): AdvancedToolBarV2Item[] {
    if (previous.length === 0) {
      return [];
    }
    const keys: string[] = [];
    for (let i = 0; i < previous.length; i++) {
      const key = this.getAdvItemCacheKey(previous[i]);
      if (key !== '') {
        keys.push(key);
      }
    }
    if (keys.length === 0) {
      return [];
    }
    const remapped: AdvancedToolBarV2Item[] = [];
    for (let i = 0; i < this.advEntries.length; i++) {
      const entry = this.advEntries[i];
      if (this.isToolBarItemGroup(entry)) {
        const group = entry as ToolBarV2ItemGroup;
        for (let j = 0; j < group.items.length; j++) {
          const child = group.items[j];
          const key = this.getAdvItemCacheKey(child);
          if (key !== '' && keys.includes(key)) {
            remapped.push(child);
          }
        }
      } else {
        const item = entry as AdvancedToolBarV2Item;
        const key = this.getAdvItemCacheKey(item);
        if (key !== '' && keys.includes(key)) {
          remapped.push(item);
        }
      }
    }
    return remapped;
  }

  private isAdvEntryVisible(entry: AdvancedToolBarV2Entry): boolean {
    if (this.shouldRenderAdvAreaResizeEntry(entry)) {
      return true;
    }
    if (this.isToolBarItemGroup(entry)) {
      return this.hasVisibleGroupChild(entry as ToolBarV2ItemGroup);
    }
    return this.shouldRenderAdvItem(entry as AdvancedToolBarV2Item);
  }

  // 只暴露“可见/不可见”这一位，避免把整个 advHiddenItems 塞进 key 造成全量重建
  // 退场期间维持可见位为 '1'，防止 ForEach 因 key 变 '0' 提前销毁正在播退场动画的节点
  private getAdvItemVisibleKey(entry: AdvancedToolBarV2Entry): string {
    const exiting = this.advExitingEntries.has(entry) ||
      (this.isToolBarItemGroup(entry) && this.hasExitingGroupChild(entry as ToolBarV2ItemGroup));
    return (this.isAdvEntryVisible(entry) || exiting) ? '1' : '0';
  }

  private isAdvEntryInBuoyLayout(entry: AdvancedToolBarV2Entry): boolean {
    if (this.isToolBarItemGroup(entry)) {
      const group = entry as ToolBarV2ItemGroup;
      return this.isBuoyGroup(group) || this.hasVisibleGroupChild(group);
    }
    return this.shouldRenderAdvItem(entry as AdvancedToolBarV2Item);
  }

  private shouldRenderAdvItem(item: AdvancedToolBarV2Item): boolean {
    // 溢出按钮只在收纳集合非空时显示
    if (this.isAdvOverflowTriggerActive(item) &&
      (!this.hasAdvOverflowItems() || !this.shouldRenderAdvOverflowButtonItem(item))) {
      return false;
    }
    // 幽灵层负责离场视觉，真身到点即从布局摘除
    return !this.isAdvItemHidden(item);
  }

  private shouldRenderAdvOverflowButtonItem(item: AdvancedToolBarV2Item): boolean {
    const budget = this.getConstrainedAdvMainAxisLength();
    if (budget <= 0) {
      return true;
    }
    let triggerZone = ToolBarParamUtils.getEffectivePlacement(item.placement);
    for (let i = 0; i < this.advEntries.length; i++) {
      const entry = this.advEntries[i];
      if (this.isToolBarItemGroup(entry) && (entry as ToolBarV2ItemGroup).items.includes(item)) {
        triggerZone = ToolBarParamUtils.getEffectivePlacement((entry as ToolBarV2ItemGroup).placement);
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

  private isAdvItemHidden(item: AdvancedToolBarV2Item): boolean {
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

  private shouldRenderAdvSeparator(group: ToolBarV2ItemGroup, index: number,
    hidden?: Set<AdvancedToolBarV2Item>): boolean {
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

  private hasVisibleGroupChild(group: ToolBarV2ItemGroup): boolean {
    for (let i = 0; i < group.items.length; i++) {
      if (this.shouldRenderAdvItem(group.items[i])) {
        return true;
      }
    }
    return false;
  }

  private hasAdvTitle(): boolean {
    return !this.isVertical() && this.advTitleConfigs !== undefined &&
      this.hasAdvTitleContent() && !this.advTitleGone &&
      (this.bridge?.isTopVertical ?? true);
  }

  private hasAdvSubtitle(): boolean {
    // 只看内容，不看可见性；可见性由 hasAdvTitle 统一控制
    return this.hasAdvSubtitleContent();
  }

  private getEffectiveTitlePlacement(): ToolBarV2ItemPlacement {
    return ToolBarParamUtils.getEffectivePlacement(this.advTitleConfigs?.placement, ToolBarV2ItemPlacement.LEADING);
  }

  private getAdvTitleMaxWidth(): number | undefined {
    if (this.advTitleRenderWidth <= 0) {
      return undefined;
    }
    return this.advTitleRenderWidth;
  }

  private getAdvTitleConstraintSize(): ConstraintSizeOptions {
    const size: ConstraintSizeOptions = { minWidth: this.getEffectiveTitleMinLength() };
    const maxWidth = this.getAdvTitleMaxWidth();
    if (maxWidth !== undefined) {
      size.maxWidth = maxWidth;
    }
    return size;
  }

  private getAdvSubtitleConstraintSize(): ConstraintSizeOptions {
    const size: ConstraintSizeOptions = {};
    const maxWidth = this.getAdvTitleMaxWidth();
    if (maxWidth !== undefined) {
      size.maxWidth = maxWidth;
    }
    return size;
  }

  private measureAdvTitleNaturalWidth(): number { //不依赖onSizeChange，而是提前计算标题的自然宽度，避免onSizeChange不触发的弊端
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
        // measureTextSize 返回单位为 px，需转 vp 与 advTitleNaturalWidth 口径一致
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

  private getAdvItemMainSize(item: AdvancedToolBarV2Item): number {
    return Util.lengthMetricsToVp(
      this.isVertical() ? this.getEffectiveItemHeight(item) : this.getEffectiveItemWidth(item));
  }

  private getAdvItemWrapperPadding(): number {
    const padding = this.getEffectivePadding();
    if (this.isVertical()) {
      return this.paddingEdgeVp(padding.top) +
        this.paddingEdgeVp(padding.bottom);
    }
    return this.paddingEdgeVp(padding.left) + this.paddingEdgeVp(padding.right);
  }

  private getAdvGroupWrapperPadding(group: ToolBarV2ItemGroup): number {
    const padding = this.getEffectiveGroupPadding(group);
    if (this.isVertical()) {
      return this.paddingEdgeVp(padding.top) + this.paddingEdgeVp(padding.bottom);
    }
    return this.paddingEdgeVp(padding.left) + this.paddingEdgeVp(padding.right);
  }

  private computeAdvSingleUnitWidth(item: AdvancedToolBarV2Item): number {
    return this.getAdvItemMainSize(item) + this.getAdvItemWrapperPadding();
  }

  private computeAdvGroupUnitWidth(group: ToolBarV2ItemGroup, hidden: Set<AdvancedToolBarV2Item>): number {
    return this.computeAdvGroupNaturalWidth(group, hidden);
  }

  private computeAdvGroupNaturalWidth(group: ToolBarV2ItemGroup, hidden: Set<AdvancedToolBarV2Item>): number {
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
      // 渲染时带 isShowSeparator 的 item 后面会多一个 Divider 子节点
      if (this.shouldRenderAdvSeparator(group, i, hidden)) {
        separatorCount++;
      }
    }
    if (childCount === 0) {
      return 0;
    }
    const space = this.getEffectiveGroupSpace(group);
    // 分隔线占位 = 主轴厚度 + 它与相邻节点之间的一个 space
    width += separatorCount * (GROUP_DIVIDER_THICKNESS + space);
    width += space * (childCount - 1);
    width += this.getAdvGroupWrapperPadding(group);
    const border = group.style?.borderWidth ?? this.advancedToolBarModifier?.styleConfigsValue?.borderWidth;
    if (border !== undefined) {
      width += Math.max(0, Util.lengthMetricsToVp(border)) * 2;
    }
    return width;
  }

  private sumAdvUnitWidth(units: Array<number>, spacing: number): number {
    if (units.length === 0) {
      return 0;
    }
    let total = 0;
    for (let i = 0; i < units.length; i++) {
      total += units[i];
    }
    return total + spacing * (units.length - 1);
  }

  private computeAdvZoneWidths(hidden: Set<AdvancedToolBarV2Item>, titleTextWidth: number): AdvZoneMetrics {
    const spacing = Util.lengthMetricsToVp(this.getEffectiveSpacing());
    const titlePlacement = this.getEffectiveTitlePlacement();
    const overflowVisible = this.isAdvOverflowNeeded(hidden);
    const leadingUnits: Array<number> = [];
    const mainUnits: Array<number> = [];
    const trailingUnits: Array<number> = [];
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
      const placement = ToolBarParamUtils.getEffectivePlacement((entry as ToolBarV2ItemGroup).placement);
      let unitWidth = 0;
      if (this.isToolBarItemGroup(entry)) {
        unitWidth = this.computeAdvGroupUnitWidth(entry as ToolBarV2ItemGroup, hidden);
      } else {
        const item = entry as AdvancedToolBarV2Item;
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
    const leadingApplied = this.applyAdvAreaManualWidth(ToolBarV2ItemPlacement.LEADING,
      leadingContent, hidden, titleTextWidth);
    const mainApplied = this.applyAdvAreaManualWidth(ToolBarV2ItemPlacement.MAIN,
      mainContent, hidden, titleTextWidth);
    const trailingApplied = this.applyAdvAreaManualWidth(ToolBarV2ItemPlacement.TRAILING,
      trailingContent, hidden, titleTextWidth);
    const metrics: AdvZoneMetrics = {
      leading: leadingApplied > 0 ? leadingApplied : 0,
      main: mainApplied > 0 ? mainApplied : 0,
      trailing: trailingApplied > 0 ? trailingApplied : 0,
      titleTextWidth: titleTextWidth,
    };
    return metrics;
  }

  private applyAdvAreaManualWidth(placement: ToolBarV2ItemPlacement, naturalWidth: number,
    hidden: Set<AdvancedToolBarV2Item>, titleTextWidth: number): number {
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

  private computeAdvGapCount(metrics: AdvZoneMetrics): number {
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

  private computeAdvIsFeasible(metrics: AdvZoneMetrics, budget: number): boolean {
    const total = metrics.leading + metrics.main + metrics.trailing +
      this.computeAdvGapCount(metrics) * DEFAULT_ZONE_GAP;
    return total <= budget + ADV_FIT_EPSILON;
  }

  private computeAdvMainOffset(metrics: AdvZoneMetrics, budget: number): number {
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
      // 两侧最小间隔无法同时满足：保持头部最小间隔，剩余交给收纳流程
      return Math.max(0, lower);
    }
    return Math.min(Math.max(centered, lower), upper);
  }

  private isAdvMainOffsetClamped(metrics: AdvZoneMetrics, budget: number, offset: number): boolean {
    if (metrics.main <= 0) {
      return false;
    }
    return Math.abs(offset - (budget - metrics.main) / 2) > ADV_FIT_EPSILON;
  }

  private isAdvHiddenItemsEqual(a: AdvancedToolBarV2Item[], b: AdvancedToolBarV2Item[]): boolean {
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

  private advSeedApplied: boolean = false;

  // item 的跨实例标识：优先 id，其次字符串内容
  private getAdvItemCacheKey(item: AdvancedToolBarV2Item): string {
    if (item.id !== undefined && item.id !== null) {
      return `id:${item.id}`;
    }
    const text: ResourceStr | undefined = item.content?.text;
    if (typeof text === 'string') {
      return `t:${text}`;
    }
    return '';
  }

  // 工具栏指纹：条目数量 + 首尾条目，用来区分同一页面的多个 ToolBarV2
  private getAdvCacheFingerprint(): string {
    if (this.toolBarList.length === 0) {
      return '';
    }
    const first = this.castToolBarV2ItemAsAdvanced(this.toolBarList[0]);
    const last = this.castToolBarV2ItemAsAdvanced(this.toolBarList[this.toolBarList.length - 1]);
    return `${this.toolBarList.length}|${this.getAdvItemCacheKey(first)}|${this.getAdvItemCacheKey(last)}`;
  }

  // 新实例首帧：沿用上一实例的收纳结果，避免“全部放出”的一帧
  private seedAdvVisibilityFromCache(): void {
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
      // 这个预算不是实测值，不能拿它当“稳定”依据去放出 item
      this.advBudgetSeeded = true;
    }
    // 用历史并集预置：同一个工具栏会在宽/窄两个状态间来回切，
    // 只沿用“上一次”的话，反向切换时会少藏几个、露出本该收起的 item。
    const seedKeys = cached.everHiddenKeys.length > 0 ? cached.everHiddenKeys : cached.hiddenKeys;
    if (seedKeys.length === 0) {
      return;
    }
    const seeded: AdvancedToolBarV2Item[] = [];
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

  // 每次提交后回写缓存，供下一次重建时预置
  private storeAdvVisibilityCache(hiddenItems: AdvancedToolBarV2Item[], budget: number): void {
    const fp = this.getAdvCacheFingerprint();
    if (fp === '') {
      return;
    }
    const keys: string[] = [];
    for (let i = 0; i < hiddenItems.length; i++) {
      const key = this.getAdvItemCacheKey(hiddenItems[i]);
      if (key !== '') {
        keys.push(key);
      }
    }
    const previous = advVisibilityCache.get(fp);
    const ever: string[] = previous === undefined ? [] : previous.everHiddenKeys.slice();
    for (let i = 0; i < keys.length; i++) {
      if (!ever.includes(keys[i])) {
        ever.push(keys[i]);
      }
    }
    advVisibilityCache.set(fp, { hiddenKeys: keys, everHiddenKeys: ever, budget: budget });
  }

  private advRecomputeScheduled: boolean = false;
  private advRecomputeRetry: number = 0;
  // 上一次收纳计算使用的预算：两次计算拿到同一个预算，才认为尺寸已稳定
  private advStableBudget: number = -1;
  // 预算是否来自“首帧预置”而非真实测量：来自预置时禁止放出 item
  private advBudgetSeeded: boolean = false;

  private scheduleAdvVisibilityRecompute(): void {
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

  private applyAdvVisibilityState(hiddenItems: AdvancedToolBarV2Item[], titleWidth: number,
    mainOffset: number, mainClamped: boolean, animateVisible: boolean = true,
    allowTransition: boolean = true): void {
    // 宽度变化或收纳集合变化会引起重新布局（item 位移、区域宽高变化）。
    // 统一用 stiffness 228 / damping 22 的弹簧收敛；拖拽区域宽度时必须跟手，
    // 所以拖拽期间不加动效，直接落位。
    const animate = animateVisible && this.advAreaResizePlacement === undefined;
    const commit = (): void => {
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

  private commitAdvVisibility(ordered: Array<AdvPriorityEntry>, hidden: Set<AdvancedToolBarV2Item>,
    metrics: AdvZoneMetrics, titleWidth: number, budget: number, animateVisible: boolean = true,
    forceFresh: boolean = false): void {
    const finalHidden: AdvancedToolBarV2Item[] = [];
    for (let i = 0; i < ordered.length; i++) {
      if (hidden.has(ordered[i].item)) {
        finalHidden.push(ordered[i].item);
      }
    }
    const mainOffset = this.computeAdvMainOffset(metrics, budget);
    const mainClamped = this.isAdvMainOffsetClamped(metrics, budget, mainOffset);

    // 尺寸刚跳变的那一帧（比如隐藏返回按钮导致标题栏变宽），新算出来的结果可能“不用收”，
    // 直接应用就会出现一帧“被隐藏的 item 全被放出来”。
    // 因此：收起立刻生效；放出推迟到尺寸稳定（连续两次计算预算一致）之后。
    // 预置预算不能算“稳定”：否则新实例会用上一次的宽度提前放出 item
    const budgetStable = !forceFresh && !this.advBudgetSeeded && this.advStableBudget === budget;
    const wasStable = this.advStableBudget >= 0;
    this.advStableBudget = budget;

    let effectiveHidden: AdvancedToolBarV2Item[] = finalHidden;
    if (!budgetStable && !forceFresh) {
      const previous = this.advHiddenItems;
      for (let i = 0; i < previous.length; i++) {
        if (!effectiveHidden.includes(previous[i])) {
          effectiveHidden = effectiveHidden.concat([previous[i]]);
        }
      }
      // 尺寸还在变，下一帧再算一次，稳定后才真正放出
      if (wasStable) {
        this.scheduleAdvVisibilityRecompute();
      }
    }

    // 首次预算稳定前禁止进/退场过渡动画（避免初始化首帧闪烁），modifier 主动改轴长时放行
    const allowTransition = this.advInitialSettled || this.advAxisConfigAnimating;
    this.applyAdvVisibilityState(effectiveHidden, titleWidth, mainOffset, mainClamped,
      animateVisible, allowTransition);
    if (budgetStable) {
      this.advInitialSettled = true;
    }
    this.storeAdvVisibilityCache(effectiveHidden, budget);
  }

  private setAdvAreaManualSize(placement: ToolBarV2ItemPlacement, size: number): void {
    const next: Map<ToolBarV2ItemPlacement, number> = new Map(this.advAreaManualMainSizes);
    next.set(placement, size);
    this.advAreaManualMainSizes = next;
  }

  private getAdvTitleNaturalWidth(): number {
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

  private getAdvAreaItems(placement: ToolBarV2ItemPlacement): AdvancedToolBarV2Item[] {
    const result: AdvancedToolBarV2Item[] = [];
    const entries = this.getItemsByPlacement(placement);
    for (let i = 0; i < entries.length; i++) {
      const entry = entries[i];
      if (this.isToolBarItemGroup(entry)) {
        const group = entry as ToolBarV2ItemGroup;
        for (let j = 0; j < group.items.length; j++) {
          result.push(group.items[j]);
        }
      } else {
        result.push(entry as AdvancedToolBarV2Item);
      }
    }
    return result;
  }

  private computeAdvAreaNaturalWidth(placement: ToolBarV2ItemPlacement, hidden: Set<AdvancedToolBarV2Item>,
    titleTextWidth: number, includeTitle: boolean = true): number {
    const units: number[] = [];
    if (includeTitle && this.hasAdvTitle() && this.getEffectiveTitlePlacement() === placement) {
      units.push(titleTextWidth + 2 * ITEM_PADDING);
    }
    const entries = this.getItemsByPlacement(placement);
    const overflowVisible = this.isAdvOverflowNeeded(hidden);
    for (let i = 0; i < entries.length; i++) {
      const entry = entries[i];
      let unitWidth = 0;
      if (this.isToolBarItemGroup(entry)) {
        unitWidth = this.computeAdvGroupUnitWidth(entry as ToolBarV2ItemGroup, hidden);
      } else {
        const item = entry as AdvancedToolBarV2Item;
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

  private isAdvAreaResizable(placement: ToolBarV2ItemPlacement): boolean {
    const visibleWidth = this.computeAdvAreaNaturalWidth(placement, new Set(this.advHiddenItems),
      this.advTitleRenderWidth);
    if (visibleWidth <= 0) {
      return false;
    }
    const bounds = this.getAdvAreaResizeBounds(placement);
    return bounds[1] - bounds[0] > ADV_FIT_EPSILON;
  }

  private getAdvAreaResizeMode(placement: ToolBarV2ItemPlacement): ToolBarV2ResizeMode {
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

  private onAdvAreaResizeModeChange(placement: ToolBarV2ItemPlacement, mode: ToolBarV2ResizeMode): void {
    if (mode === ToolBarV2ResizeMode.NONE) {
      this.clearAdvAreaManualSize(placement);
    }
    this.advBudgetSeeded = false;
    this.computeAdvVisibility();
    this.bridge?.onGroupResizeEnd?.();
  }

  private clearAdvAreaManualSize(placement: ToolBarV2ItemPlacement): void {
    if (this.advAreaManualMainSizes.has(placement)) {
      const next: Map<ToolBarV2ItemPlacement, number> = new Map(this.advAreaManualMainSizes);
      next.delete(placement);
      this.advAreaManualMainSizes = next;
    }

    // 该区域正在拖拽改宽时切到 NONE，需要终止本次 resize 会话：
    // 清除当前区域标记后，后续 onActionUpdate/onActionEnd 不再写入手动宽度；
    // 同时重置“被工具栏预算限制”的临时标记，避免结束时沿用旧状态继续收纳。
    if (this.advAreaResizePlacement === placement) {
      this.advAreaResizePlacement = undefined;
      this.advAreaResizeLimitedByToolbar = false;
    }
  }

  private isAdvAreaLayoutRtl(): boolean {
    return !this.isVertical() && this.layoutDirectionRtl;
  }

  private shouldRenderAdvAreaResizeHandle(placement: ToolBarV2ItemPlacement): boolean {
    const mode = this.getAdvAreaResizeMode(placement);
    if (mode === ToolBarV2ResizeMode.NONE) {
      return false;
    }
    if (!this.isAdvAreaResizable(placement)) {
      return false;
    }
    return true;
  }

  private isAdvAreaResizeHandleVisible(placement: ToolBarV2ItemPlacement, rawIsStart: boolean): boolean {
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

  private syncResizeHandleRectsForAdvArea(placement: ToolBarV2ItemPlacement,
    x: number, y: number, w: number, h: number): void {
    const vertical = this.isVertical();
    const size = GROUP_RESIZE_HANDLE_SIZE;
    const sides: boolean[] = [true, false];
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

  private getAdvAreaContentLength(placement: ToolBarV2ItemPlacement): Length | undefined {
    if (!this.hasAdvAreaResizeManualSize(placement)) {
      return undefined;
    }
    const hidden = new Set(this.advHiddenItems);
    const width = this.getAdvAreaEffectiveMainSize(placement, hidden, this.advTitleRenderWidth);
    return `${width}vp`;
  }

  private getAdvAreaEffectiveMainSize(placement: ToolBarV2ItemPlacement, hidden: Set<AdvancedToolBarV2Item>,
    titleTextWidth: number): number {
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

  private getAdvAreaInnerJustifyContent(placement: ToolBarV2ItemPlacement): FlexAlign {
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

  private getAdvAreaFoldableEntries(placement: ToolBarV2ItemPlacement): AdvPriorityEntry[] {
    const entries: AdvPriorityEntry[] = [];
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
    entries.sort((a: AdvPriorityEntry, b: AdvPriorityEntry) => {
      if (a.priority !== b.priority) {
        return a.priority - b.priority;
      }
      return b.index - a.index;
    });
    return entries;
  }

  private countAdvAreaFixedItems(placement: ToolBarV2ItemPlacement): number {
    let count = 0;
    const items = this.getAdvAreaItems(placement);
    for (let i = 0; i < items.length; i++) {
      const item = items[i];
      // 不再有"达到某个优先级就恒显示"的项；自定义 builder 项同样参与收纳，
      // 只有溢出触发按钮恒占位
      if (item.isShowOverflowMenu === true) {
        count++;
      }
    }
    if (this.hasAdvTitle() && this.getEffectiveTitlePlacement() === placement) {
      count++;
    }
    return count;
  }

  private getAdvOtherZoneHidden(placement: ToolBarV2ItemPlacement): Set<AdvancedToolBarV2Item> {
    const own = new Set(this.getAdvAreaItems(placement));
    const result = new Set<AdvancedToolBarV2Item>();
    for (let i = 0; i < this.advHiddenItems.length; i++) {
      const item = this.advHiddenItems[i]
      if (!own.has(item) || this.normalizeDisplayPriority(item) <= DISPLAY_PRIORITY_MIN) {
        result.add(item);
      }
    }
    return result;
  }

  private getAdvAreaResizeBounds(placement: ToolBarV2ItemPlacement): [number, number] {
    // bounds 不依赖 advAreaManualMainSizes，拖拽改宽期间缓存持续有效；
    // 仅 entries 结构/全局收纳集合/标题/全局样式/方向/浮球态变化时失效。
    // 返回值为缓存引用，调用方只读、不得修改。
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

  private getAdvAreaResizeBoundsKey(): string {
    const style = this.advancedToolBarModifier?.styleConfigsValue;
    const itemSize = style?.itemSize;
    return `${this.advEntriesRevision}_${this.advVisibilityRevision}_` +
      `${Math.round(this.getAdvTitleNaturalWidth())}_${Math.round(this.getEffectiveTitleMinLength())}_` +
      `${this.hasAdvTitle() ? this.getEffectiveTitlePlacement() : -1}_` +
      `${Math.round(itemSize?.width ?? 0)}_${Math.round(itemSize?.height ?? 0)}_` +
      `${Math.round(Util.lengthMetricsToVp(this.getEffectiveSpacing()))}_` +
      `${this.isVertical() ? 1 : 0}_${this.isBuoyMode() ? 1 : 0}`;
  }

  private computeAdvAreaResizeBounds(placement: ToolBarV2ItemPlacement): [number, number] {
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
    const hidden: Set<AdvancedToolBarV2Item> = new Set(otherHidden);
    for (let i = 0; i < maxHide; i++) {
      hidden.add(foldables[i].item);
    }
    const minSize = this.computeAdvAreaNaturalWidth(placement, hidden, minTitle);
    return [Math.min(minSize, maxSize), maxSize];
  }

  private hasAdvAreaResizeManualSize(placement: ToolBarV2ItemPlacement): boolean {
    return this.advAreaManualMainSizes.get(placement) !== undefined;
  }

  private getEffectiveManualSize(placement: ToolBarV2ItemPlacement): number | undefined {
    const manual = this.advAreaManualMainSizes.get(placement);
    if (manual === undefined) {
      return undefined;
    }
    const bounds = this.getAdvAreaResizeBounds(placement);
    return Math.min(Math.max(manual, bounds[0]), bounds[1]);
  }

  private getAdvAreaManualTitleWidth(hidden: Set<AdvancedToolBarV2Item>): number {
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

  private foldAdvAreaItemsByManualWidth(hidden: Set<AdvancedToolBarV2Item>, manualTitleWidth: number): void {
    const placements: ToolBarV2ItemPlacement[] = [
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

  private getAdvAreaResizeMaxSize(placement: ToolBarV2ItemPlacement): number {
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

  private startAdvAreaResize(placement: ToolBarV2ItemPlacement, isStart: boolean): void {
    this.advAreaResizePlacement = placement;
    this.advAreaResizeIsStart = isStart;
    const hidden = new Set(this.advHiddenItems);
    this.advAreaResizeStartSize = this.getEffectiveManualSize(placement) ??
      this.computeAdvAreaNaturalWidth(placement, hidden, this.advTitleRenderWidth);
    this.advAreaResizeLimitedByToolbar = false;
  }

  private updateAdvAreaResize(placement: ToolBarV2ItemPlacement, isStart: boolean,
    offsetX: number, offsetY: number): void {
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

  private endAdvAreaResize(): void {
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

  private snapAdvAreaWidthOnResizeEnd(placement: ToolBarV2ItemPlacement): void {
    const manual = this.getEffectiveManualSize(placement);
    if (manual === undefined) {
      return;
    }
    const bounds = this.getAdvAreaResizeBounds(placement);
    const maxSize = this.getAdvAreaResizeMaxSize(placement);
    const hidden = new Set(this.advHiddenItems);
    const foldables = this.getAdvAreaFoldableEntries(placement);
    const currentWidth = this.computeAdvAreaNaturalWidth(placement, hidden, this.advTitleRenderWidth);
    let smallerWidth: number | undefined = undefined;
    let largerWidth: number | undefined = undefined;
    let smallerItem: AdvancedToolBarV2Item | undefined = undefined;
    let largerItem: AdvancedToolBarV2Item | undefined = undefined;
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
    const natural = this.computeAdvAreaNaturalWidth(placement, new Set(this.advHiddenItems),
      this.advTitleRenderWidth);
    this.setAdvAreaManualSize(placement, Math.min(Math.max(natural, bounds[0]), maxSize));
  }

  private isItemInResizingZone(item: AdvancedToolBarV2Item): boolean {
    const resizePlacement = this.advAreaResizePlacement;
    if (resizePlacement === undefined) {
      return false;
    }
    return this.getAdvAreaItems(resizePlacement).includes(item);
  }

  private computeAdvOtherWidthExcludingTitle(hidden: Set<AdvancedToolBarV2Item>): number {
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

  private computeAdvVisibility(budgetOverride?: number, animateVisible: boolean = true,
    forceFresh: boolean = false): void {
    if (!forceFresh && this.advIsComputingVisibility) {
      // 测量中先跳过，但不能就这么丢掉：补一次下一帧的重算，
      // 否则会停在“全部放出”的中间态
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
      const hidden: Set<AdvancedToolBarV2Item> = new Set();
      for (let i = 0; i < ordered.length; i++) {
        if (ordered[i].priority <= DISPLAY_PRIORITY_MIN) { //优先级<=0强制隐藏
          hidden.add(ordered[i].item);
        }
      }
      const manualTitleWidth = this.getAdvAreaManualTitleWidth(hidden);
      this.foldAdvAreaItemsByManualWidth(hidden, manualTitleWidth);
      let titleTextWidth = 0;
      let metrics = this.computeAdvZoneWidths(hidden, 0);
      if (this.hasAdvTitle()) {
        // 标题优先：先把标题压到剩余空间，只有标题到 minLength 还放不下时才收纳 item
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

  private getAdvRenderMainAxisLength(): number {
    const cap = this.isVertical() ? this.constraintMaxHeight : this.constraintMaxWidth;
    if (this.bridge !== undefined && cap !== undefined) {
      return cap;
    }
    return this.getConstrainedAdvMainAxisLength();
  }

  private getAdvZoneJustifyContent(placement: ToolBarV2ItemPlacement): FlexAlign {
    if (this.advAreaOverallAlign === ToolBarV2ItemPlacement.LEADING) { //整组偏移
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

  private getAdvAreaManualFingerprint(): string {
    return `${this.formatAdvAreaManualSize(this.advAreaManualMainSizes.get(ToolBarV2ItemPlacement.LEADING))}` +
      `_${this.formatAdvAreaManualSize(this.advAreaManualMainSizes.get(ToolBarV2ItemPlacement.MAIN))}` +
      `_${this.formatAdvAreaManualSize(this.advAreaManualMainSizes.get(ToolBarV2ItemPlacement.TRAILING))}`;
  }

  private formatAdvAreaManualSize(size: number | undefined): string {
    return size === undefined ? 'x' : `${Math.round(size * 100)}`;
  }

  private getRenderMetrics(): AdvZoneMetrics {
    const key = `${this.advVisibilityRevision}_${this.advHiddenItems.length}` +
      `_${Math.round(this.advTitleRenderWidth)}_${this.advTitleGone ? 1 : 0}` +
      `_${this.getEffectiveTitlePlacement()}` +
      `_${this.getAdvAreaManualFingerprint()}`;
    if (this.advAreaResizePlacement === undefined && //拖拽改宽期间不走缓存
      this.advRenderMetricsCache !== undefined && this.advRenderMetricsKey === key) {
      return this.advRenderMetricsCache;
    }
    const metrics = this.computeAdvZoneWidths(new Set(this.advHiddenItems), this.advTitleRenderWidth);
    this.advRenderMetricsCache = metrics;
    this.advRenderMetricsKey = key;
    return metrics;
  }

  private getAdvZoneMargin(placement: ToolBarV2ItemPlacement): LocalizedPadding {
    const padding: LocalizedPadding = {
      start: LengthMetrics.vp(0), //主动配置为0，避免ace_engine后端bug，新设置的属性不清除旧的分量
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

  private getOverflowMenuStyle(): ToolBarV2OverflowMenuStyle | undefined {
    const style = this.advancedToolBarModifier?.overflowMenuStyleValue;
    if (!style || typeof style !== 'object') {
      return undefined;
    }
    return style;
  }

  private getOverflowMenuFont(): Font {
    const font = this.getOverflowMenuStyle()?.font;
    if (font && typeof font === 'object') {
      const keys: string[] = Object.keys(font);
      if (keys.length > 0) {
        return font;
      }
    }
    return { weight: FontWeight.Medium };
  }

  private getOverflowMenuFontColor(): ResourceColor {
    const colorMetrics = this.getOverflowMenuStyle()?.fontColor;
    if (!colorMetrics || typeof colorMetrics !== 'object') {
      return $r('sys.color.font_primary');
    }
    const color = (colorMetrics as ColorMetrics).color;
    if (color === undefined || color === null) {
      return $r('sys.color.font_primary');
    }
    return color;
  }

  private getOverflowMenuRadius(): Dimension | BorderRadiuses {
    const radius = this.getOverflowMenuStyle()?.radius;
    if (radius === undefined || radius === null) {
      return DEFAULT_OVERFLOW_MENU_RADIUS;
    }
    if (typeof radius === 'number') {
      return radius >= 0 ? radius as Dimension : DEFAULT_OVERFLOW_MENU_RADIUS;
    }
    if (typeof radius === 'string') {
      return radius as Dimension;
    }
    if (typeof radius === 'object') {
      return radius as BorderRadiuses;
    }
    return DEFAULT_OVERFLOW_MENU_RADIUS;
  }

  private isValidDivider(divider: DividerStyleOptions | undefined): boolean {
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

  private getOverflowMenuItemDivider(): DividerStyleOptions | undefined {
    const divider = this.getOverflowMenuStyle()?.menuItemDivider;
    if (this.isValidDivider(divider)) {
      return divider;
    }
    return this.getDefaultOverflowDivider();
  }

  private getOverflowMenuGroupDivider(): DividerStyleOptions | undefined {
    const divider = this.getOverflowMenuStyle()?.menuItemGroupDivider;
    return this.isValidDivider(divider) ? divider : undefined;
  }

  private getAdvOverflowMenuItems(): AdvancedToolBarV2Item[] {
    const result: AdvancedToolBarV2Item[] = [];
    const seen: Set<AdvancedToolBarV2Item> = new Set();
    for (let i = 0; i < this.advHiddenItems.length; i++) {
      const item = this.advHiddenItems[i];
      // builder 项渲染的是自定义内容，菜单里没有对应的文本/图标，跳过以免出现空行
      if (item.builder !== undefined) {
        continue;
      }
      if (!seen.has(item)) {
        seen.add(item);
        result.push(item);
      }
    }
    result.sort((a: AdvancedToolBarV2Item, b: AdvancedToolBarV2Item) => {
      const priorityA = this.normalizeDisplayPriority(a);
      const priorityB = this.normalizeDisplayPriority(b);
      if (priorityA !== priorityB) {
        return priorityB - priorityA;
      }
      return this.computeFlatIndex(a) - this.computeFlatIndex(b);
    });
    return result;
  }

  private getOverflowMenuItemLabel(item: AdvancedToolBarV2Item): ResourceStr {
    const text: ResourceStr | undefined = item.content?.text;
    if (text !== undefined && text !== null) {
      return text;
    }
    return '';
  }

  private getOverflowMenuItemIcon(item: AdvancedToolBarV2Item): ResourceStr | undefined {
    const icon = item.icon;
    if (!icon || icon instanceof ToolBarV2SymbolGlyph) {
      return undefined;
    }
    return (icon as ToolBarV2ItemImage).src;
  }

  private getOverflowMenuItemKey(item: AdvancedToolBarV2Item): string {
    // 菜单项用声明序号做稳定 key（id 允许重复，不能单独当 key）
    const index = this.computeFlatIndex(item);
    if (index >= 0) {
      return `overflow_item_${index}`;
    }
    return `overflow_item_${item.id ?? 'unknown'}`;
  }

  private onAdvContentMainAxisSizeChange(newValue: SizeOptions): void {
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

  private getEffectiveItemBorderRadius(inGroup: boolean, item?: AdvancedToolBarV2Item): Length {
    if (inGroup) {
      if (item && item.isActivated() && this.isItemOnlyIcon(item) && this.hasActivatedBg(item)) {
        const size =
          this.isVertical() ? this.getEffectiveItemWidth(item) : this.getEffectiveItemHeight(item);
        return `${Util.lengthMetricsToVp(size) / 2}vp`;
      }
      return 0;
    }
    const firstLayerSize = this.isVertical()
      ? this.getEffectiveItemWidth(undefined)
      : this.getEffectiveItemHeight(undefined);
    return `${Util.lengthMetricsToVp(firstLayerSize) / 2}vp`;
  }

  private paddingEdgeVp(edge: Length | undefined): number {
    if (edge === undefined || edge === null) {
      return 0;
    }
    return Number(edge);
  }

  private getEffectiveGroupSpace(group: ToolBarV2ItemGroup): number {
    const raw = group.space ? Util.lengthMetricsToVp(group.space) :
      (group.style?.space ? Util.lengthMetricsToVp(group.style.space) : DEFAULT_ITEM_SPACE);
    return Math.max(0, raw);
  }

  //=====悬浮球相关======

  private isBuoyMode(): boolean {
    return this.bridge?.buoyMinimized === true || this.bridge?.buoyDragging === true;
  }

  private isBuoySingleItem(item: AdvancedToolBarV2Item): boolean {
    return this.isBuoyMode() && this.getRepresentativeSingleItem() === item;
  }

  private isBuoyGroup(group: ToolBarV2ItemGroup): boolean {
    return this.isBuoyMode() && this.getRepresentativeGroup() === group;
  }

  private isBuoyZone(placement: ToolBarV2ItemPlacement): boolean {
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

  private isBuoyFadingItem(item: AdvancedToolBarV2Item): boolean {
    if (!this.isBuoyMode()) {
      return false;
    }
    const group = this.getRepresentativeGroup();
    if (group !== undefined) {
      return this.buoyContext.getBuoyGroupRepresentativeItem(group) !== item;
    }
    return this.getRepresentativeSingleItem() === item && this.buoyContext.hasCustomBuoyContent();
  }

  private isBuoyRepresentativeItem(item: AdvancedToolBarV2Item): boolean {
    if (!this.isBuoyMode()) {
      return false;
    }
    return this.buoyContext.getBuoyRepresentativeItem() === item;
  }

  private getRepresentativeSingleItem(): AdvancedToolBarV2Item | undefined {
    const entry = this.buoyContext.getBuoyRepresentativeEntry();
    return entry instanceof ToolBarV2ItemGroup ? undefined : entry;
  }

  private getRepresentativeGroup(): ToolBarV2ItemGroup | undefined {
    const entry = this.buoyContext.getBuoyRepresentativeEntry();
    return entry instanceof AdvancedToolBarV2Item ? undefined : entry;
  }

  private getBuoySingleItemContentOffset(item: AdvancedToolBarV2Item): number {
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

  private getBuoyGroupContentOffset(group: ToolBarV2ItemGroup): number {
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

  private getBuoyEntryOffset(entry: AdvancedToolBarV2Entry,
    placement: ToolBarV2ItemPlacement): number { //获取一个分区中的每个分组/独立项变成悬浮球需要进行的偏移量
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

  private getBuoySizeVp(): number {
    const size = this.bridge?.buoySizeVp;
    return size !== undefined && Number.isFinite(size) && size > 0 ? size : DEFAULT_BUOY_SIZE;
  }

  private getBuoyIconContentSizeVp(): number {
    const size = this.bridge?.buoyIconSize;
    if (size !== undefined) {
      const vp = Util.lengthMetricsToVp(size);
      if (Number.isFinite(vp) && vp > 0) {
        return vp;
      }
    }
    return BUOY_ICON_SIZE; //默认取工具栏图标的默认尺寸
  }

  private getBuoyIconInfo(): ToolBarV2BuoyIconInfo | undefined {
    const customModifier = this.bridge?.buoySymbolModifier;
    if (customModifier !== undefined) {
      return { kind: 'symbol', modifier: customModifier, color: $r('sys.color.icon_primary') };
    }
    const customIcon = this.bridge?.buoyIcon;
    if (customIcon !== undefined) {
      return {
        kind: Util.isSymbolResource(customIcon) ? 'symbol' : 'resource',
        resource: customIcon,
        color: $r('sys.color.icon_primary')
      };
    }
    return undefined;
  }

  private getBuoySymbolModifier(): SymbolGlyphModifier | undefined {
    const info = this.getBuoyIconInfo();
    return info !== undefined && info.kind === 'symbol' ? info.modifier : undefined;
  }

  private getBuoySymbolResource(): ResourceStr | undefined {
    const info = this.getBuoyIconInfo();
    return info !== undefined && info.kind === 'symbol' && info.modifier === undefined ? info.resource : undefined;
  }

  private getBuoyImageResource(): ResourceStr | undefined {
    const info = this.getBuoyIconInfo();
    return info !== undefined && info.kind === 'resource' ? info.resource : undefined;
  }

  private getBuoyIconColor(): ResourceColor {
    const customColor = this.bridge?.buoyIconColor;
    if (customColor !== undefined) {
      return customColor.color;
    }
    return this.getBuoyIconInfo()?.color ?? $r('sys.color.icon_primary');
  }

  private getBuoyText(): ResourceStr | undefined {
    const text = this.bridge?.buoyText;
    if (typeof text === 'string' && text.length === 0) {
      return undefined;
    }
    return text;
  }

  private getBuoyTextColor(): ResourceColor {
    const customColor = this.bridge?.buoyTextColor;
    if (customColor !== undefined) {
      return customColor.color;
    }
    return $r('sys.color.font_primary');
  }

  @Builder
  buoyIconContent(): void {
    Column() {
      if (this.bridge?.buoyHasBuilder === true && this.bridge?.buoyBuilder !== undefined) {
        BuoyCustomBuilderHost({ content: this.bridge.buoyBuilder })
      } else {
        Column({ space: BUOY_TEXT_SPACE }) {
          if (this.getBuoySymbolModifier() !== undefined) {
            SymbolGlyph()
              .fontSize(this.getBuoyIconContentSizeVp())
              .symbolEffect(new SymbolEffect(), false)
              .attributeModifier(this.getBuoySymbolModifier())
              .fontColor([this.getBuoyIconColor()])
          } else if (this.getBuoySymbolResource() !== undefined) {
            SymbolGlyph(this.getBuoySymbolResource() as Resource)
              .fontSize(this.getBuoyIconContentSizeVp())
              .fontColor([this.getBuoyIconColor()])
          } else if (this.getBuoyImageResource() !== undefined) {
            Image(this.getBuoyImageResource())
              .width(this.getBuoyIconContentSizeVp())
              .height(this.getBuoyIconContentSizeVp())
              .fillColor(this.getBuoyIconColor())
          }
          if (this.getBuoyText() !== undefined) {
            Text(this.getBuoyText() as ResourceStr)
              .fontSize(BUOY_TEXT_SIZE)
              .fontColor(this.getBuoyTextColor())
              .maxLines(1)
              .textOverflow({ overflow: TextOverflow.Ellipsis })
              .textAlign(TextAlign.Center)
              .width('100%')
          }
        }
        .justifyContent(FlexAlign.Center)
        .alignItems(HorizontalAlign.Center)
        .width('100%')
        .height('100%')
      }
    }
    .id(`adv_customBuoyContent`)
    .justifyContent(FlexAlign.Center)
    .alignItems(HorizontalAlign.Center)
    .width('100%')
    .height('100%')
    .accessibilityText('展开工具栏')
    .accessibilityGroup(true)
    .accessibilityLevel('yes')
    .gesture(
      GestureGroup(GestureMode.Exclusive,
        TapGesture({ count: 1 })
          .onAction(() => {
            this.bridge?.onBuoyTap?.();
          })
      )
    )
  }

  build() {
    if (this.isAdvancedMode) {
      Column() {
        this.advToolBarContent()
      }
      .id(`adv_root`)
      .scale({ x: this.getRootAnimScaleX(), y: this.getRootAnimScaleY() })
    } else {
      Column() {
        Divider()
          .width('100%').height(1)
          .attributeModifier(this.dividerModifier)
        Row() {
          ForEach(this.toolBarList, (item: ToolBarV2Item, index: number) => {
            if (this.toolBarList.length <= TOOLBAR_MAX_LENGTH || index < TOOLBAR_MAX_LENGTH - 1) {
              Row() {
                this.TabBuilder(index);
              }
              .height('100%')
              .flexShrink(1)
            }
          }, (item: ToolBarV2Item, index: number) => {
            return `${this.getUniqueId}__${index}}`;
          })
          if (this.toolBarList.length > TOOLBAR_MAX_LENGTH) {
            Row() {
              this.MoreTabBuilder(TOOLBAR_MAX_LENGTH - 1);
            }
            .height('100%')
            .flexShrink(1)
          }
        }
        .justifyContent(FlexAlign.Center)
        .constraintSize({
          minHeight: this.toLengthString(this.toolBarModifier?.heightValue),
          maxHeight: this.toLengthString(this.toolBarModifier?.heightValue),
        })
        .width('100%')
        .height(this.toLengthString(this.toolBarModifier?.heightValue))
        .padding({
          start: this.toolBarList.length < TOOLBAR_MAX_LENGTH ?
            this.toolBarModifier?.paddingValue : LengthMetrics.resource($r('sys.float.padding_level0')),
          end: this.toolBarList.length < TOOLBAR_MAX_LENGTH ?
            this.toolBarModifier?.paddingValue : LengthMetrics.resource($r('sys.float.padding_level0')),
        })
      }
      .attributeModifier(this.toolBarModifier)
      .scale({ x: this.getRootAnimScaleX(), y: this.getRootAnimScaleY() })
    }
  }
}
