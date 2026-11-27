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

import { LengthMetrics, ColorMetrics, LengthUnit } from '@ohos.arkui.node';
import { SymbolGlyphModifier } from '@ohos.arkui.modifier'
import {
  ToolBarV2,
  ToolBarV2Item,
  AdvancedToolBarV2Item,
  AdvancedToolBarV2Modifier,
  ToolBarV2ItemState,
  ToolBarV2ItemImage,
  ToolBarV2SymbolGlyph,
  ToolBarV2ItemPlacement
} from '@ohos.arkui.advanced.ToolBarV2'
import { curves } from '@kit.ArkUI'

//=====常量=====
//尺寸类常量
const DEFAULT_DOCK_OFFSET: number = 16;
const DEFAULT_GUTTER: number = 8;
const DEFAULT_BUOY_SIZE: number = 48;
const DEFAULT_BUOY_ICON_SIZE: number = 24;
const RESOURCE_TYPE_SYMBOL: number = 40000;

//跟手相关
const HANDEDNESS_SPRING_VELOCITY: number = 0;
const HANDEDNESS_SPRING_MASS: number = 1;
const HANDEDNESS_STIFFNESS: number = 224;
const HANDEDNESS_DAMPING: number = 25;
const HANDEDNESS_SCALE_DURATION: number = 150;
const HANDEDNESS_ITEM_X_SCALE: number = 1.15;
const HANDEDNESS_ITEM_Y_SCALE: number = 0.85;
const HANDEDNESS_NORMAL_SCALE: number = 1;

// 隐藏/显示动画常量
const DEFAULT_HIDE_OFFSET_THRESHOLD_VP: number = 56;
const HIDE_ANIM_PHASE_MS: number = 200;
const HIDE_ANIM_FINISH_DELAY_MS: number = 220;
const HIDE_ANIM_SCALE_X: number = 0.95;
const HIDE_ANIM_SCALE_Y: number = 1.05;
const HIDE_ANIM_SCALE_END: number = 0.4;
const HIDE_ANIM_SLIDE_RATIO: number = 0.25;
const HIDE_ANIM_SPRING_STIFFNESS: number = 228;
const HIDE_ANIM_SPRING_DAMPING: number = 20;
const BUOY_ANIM_SPRING_STIFFNESS: number = 128;
const BUOY_ANIM_SPRING_DAMPING: number = 18;

//=====枚举=====
export enum ToolBarState {
  FIXED = 0,
  FLOATING = 1,
  MINIMIZED = 2,
}

export enum DockArea {
  TOP = 0,
  BOTTOM = 1,
  LEFT = 2,
  RIGHT = 3,
  TOP_LEFT = 4,
  TOP_RIGHT = 5,
  BOTTOM_LEFT = 6,
  BOTTOM_RIGHT = 7,
}

export enum DockCornerMode {
  MINIMIZE = 0,
  EXPAND = 1,
}

export enum ToolBarHideMode {
  DEFAULT = 0,
  SCROLL_UP = 1,
  SCROLL_DOWN = 2,
  SCROLL_UP_WITHMINI = 3,
  SCROLL_DOWN_WITHMINI = 4
}

export enum HandednessAdaptationMode {
  NONE = 0,
  DEFAULT = 1,
}

enum DockAreaType {
  CORNER = 0,
  SIDE = 1,
  EDGE = 2
}

enum ToolBarLayoutChangeReason {
  INIT = 0,
  COMMAD = 1,
  DRAG_START = 2,
  DRAG_END = 3,
  DRAG_CANCEL = 4,
  CONTAINER_AREA_CHANGE = 5,
  ADV_AREA_CHANGE = 6,
  DOCKOFFSET_CHANGE = 7,
  GUTTER_CHANGE = 8,
}

//=====类型=====
export type ToolBarDragStateCallback = () => void;

export type ToolBarDragOffsetCallback = (x: number, y: number) => void;

export type ToolBarStateCallback = (state: ToolBarState) => void;

export type ToolBarDockCallback = (area: DockArea, direction: Axis) => void;

//=====对外接口/类=====
export class ToolBarCallbacks {
  public onDock?: ToolBarDockCallback;
  public onDragStart?: ToolBarDragStateCallback;
  public onDrag?: ToolBarDragOffsetCallback;
  public onDragEnd?: ToolBarDragStateCallback;
  public onStateChange?: ToolBarStateCallback;
}

export interface ToolBarFloatingOptions {
  draggable?: boolean;
  dockAreas?: DockArea[];
  minimizeConfigs?: ToolBarMinimizeConfigs;
  cornerMode?: DockCornerMode;
}

@ObservedV2
export class ToolBarFloatingConfigs {
  @Trace
  public draggable?: boolean;
  @Trace
  public dockAreas?: DockArea[];
  @Trace
  public minimizeConfigs?: ToolBarMinimizeConfigs;
  @Trace
  public cornerMode?: DockCornerMode;

  constructor(options?: ToolBarFloatingOptions) {
    this.draggable = options?.draggable;
    this.dockAreas = options?.dockAreas;
    this.minimizeConfigs = options?.minimizeConfigs;
    this.cornerMode = options?.cornerMode ?? DockCornerMode.MINIMIZE;
  }
}

export interface ToolBarMinimizeOptions {
  text?: ResourceStr;
  icon?: ResourceStr | SymbolGlyphModifier;
  textColor?: ColorMetrics;
  iconColor?: ColorMetrics;
  builder?: CustomBuilder;
  iconSize?: LengthMetrics;
  buoySize?: LengthMetrics;
}

@ObservedV2
export class ToolBarMinimizeConfigs {
  @Trace
  public text?: ResourceStr;
  @Trace
  public icon?: ResourceStr | SymbolGlyphModifier;
  @Trace
  public textColor?: ColorMetrics;
  @Trace
  public iconColor?: ColorMetrics;
  @Trace
  public builder?: CustomBuilder;
  @Trace
  public iconSize?: LengthMetrics;
  @Trace
  public buoySize?: LengthMetrics;

  constructor(options?: ToolBarMinimizeOptions) {
    this.text = options?.text;
    this.icon = options?.icon;
    this.textColor = options?.textColor;
    this.iconColor = options?.iconColor;
    this.builder = options?.builder;
    this.iconSize = options?.iconSize;
    this.buoySize = options?.buoySize;
  }
}

export class ToolBarController {
  private doSetDock?: (area: DockArea, direction?: Axis) => void;
  private doPin?: () => void;
  private doUnpin?: () => void;
  private doMinimize?: () => void;
  private doRestore?: () => void;
  private doGetState?: () => ToolBarState;
  private doGetDockArea?: () => DockArea;
  private doGetDirection?: () => Axis;

  setDock(area: DockArea, direction?: Axis): void {
    this.doSetDock?.(area, direction);
  }

  pin(): void {
    this.doPin?.();
  }

  unpin(): void {
    this.doUnpin?.();
  }

  minimize(): void {
    this.doMinimize?.();
  }

  restore(): void {
    this.doRestore?.();
  }

  getState(): ToolBarState {
    return this.doGetState ? this.doGetState() : ToolBarState.FLOATING;
  }

  getDockArea(): DockArea {
    return this.doGetDockArea ? this.doGetDockArea() : DockArea.BOTTOM;
  }

  getDirection(): Axis {
    return this.doGetDirection ? this.doGetDirection() : Axis.Horizontal;
  }

  __bindToToolBar(
    doSetDock?: (area: DockArea, direction?: Axis) => void,
    doPin?: () => void,
    doUnpin?: () => void,
    doMinimize?: () => void,
    doRestore?: () => void,
    doGetState?: () => ToolBarState,
    doGetDockArea?: () => DockArea,
    doGetDirection?: () => Axis
  ): void {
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
  private doGetVisibility?: () => Visibility;
  private doHide?: (slide: boolean) => void;
  private doShow?: (slide: boolean) => void;
  private doGetState?: () => ToolBarState;
  private doGetDirection?: () => Axis;

  getVisibility(): Visibility {
    return this.doGetVisibility ? this.doGetVisibility() : Visibility.Visible;
  }

  hide(): void {
    this.doHide?.(false);
  }

  show(): void {
    this.doShow?.(false);
  }

  protected hideByScroll(): void {
    this.doHide?.(true);
  }

  protected showByScroll(): void {
    this.doShow?.(true);
  }

  protected getStateValue(): ToolBarState {
    return this.doGetState ? this.doGetState() : ToolBarState.FLOATING;
  }

  protected getDirectionValue(): Axis {
    return this.doGetDirection ? this.doGetDirection() : Axis.Horizontal;
  }

  __bindToToolBar(
    doGetVisibility?: () => Visibility,
    doHide?: (slide: boolean) => void,
    doShow?: (slide: boolean) => void,
    doGetState?: () => ToolBarState,
    doGetDirection?: () => Axis
  ): void {
    this.doGetVisibility = doGetVisibility;
    this.doHide = doHide;
    this.doShow = doShow;
    this.doGetState = doGetState;
    this.doGetDirection = doGetDirection;
  }
}

@ObservedV2
export class ToolBarScrollController extends ToolBarHideController {
  @Trace
  public hideMode: ToolBarHideMode = ToolBarHideMode.DEFAULT;
  public scroller?: Scroller = undefined;
  public hideOffsetThreshold: LengthMetrics = LengthMetrics.vp(DEFAULT_HIDE_OFFSET_THRESHOLD_VP);
  public readonly onWillScroll: OnWillScrollCallback =
    (scrollOffset: number, scrollState: ScrollState, scrollSource: ScrollSource): void => {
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
  public readonly onScrollStop: VoidCallback = (): void => {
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
  public readonly onScrollEdge: OnScrollEdgeCallback = (side: Edge): void => {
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
  private offset: number = 0;

  constructor(hideMode?: ToolBarHideMode, scroller?: Scroller, hideOffsetThreshold?: LengthMetrics) {
    super();
    this.scroller = scroller;
    if (hideOffsetThreshold !== undefined) {
      this.hideOffsetThreshold = hideOffsetThreshold;
    }
    this.hideMode = hideMode ?? ToolBarHideMode.DEFAULT;
    this.offset = this.getInitialOffset();
  }

  // 切换模式时重置 offset 并强制显示，调用方无需额外调用 update
  @Monitor('hideMode')
  onHideModeChange(monitor: IMonitor): void {
    this.show();
  }

  getEffectiveHideMode(): ToolBarHideMode {
    if (this.hideMode === ToolBarHideMode.SCROLL_UP ||
      this.hideMode === ToolBarHideMode.SCROLL_DOWN ||
      this.hideMode === ToolBarHideMode.SCROLL_UP_WITHMINI ||
      this.hideMode === ToolBarHideMode.SCROLL_DOWN_WITHMINI) {
      return this.hideMode;
    }
    return ToolBarHideMode.DEFAULT;
  }

  override show(): void {
    this.offset = this.getInitialOffset();
    super.show();
  }

  private hideByScrollInternal(): void {
    super.hideByScroll();
  }

  private showScroll(resetOffset: boolean): void {
    if (resetOffset) {
      this.offset = this.getInitialOffset();
    }
    super.showByScroll();
  }

  private getHideOffsetThresholdVp(): number {
    const value = CommonUtils.lengthMetricsToVp(this.hideOffsetThreshold);
    if (!Number.isFinite(value) || value < 0) {
      return DEFAULT_HIDE_OFFSET_THRESHOLD_VP;
    }
    return value;
  }

  private isScrollUpMode(): boolean {
    const mode = this.getEffectiveHideMode();
    return mode === ToolBarHideMode.SCROLL_UP || mode === ToolBarHideMode.SCROLL_UP_WITHMINI;
  }

  private isScrollDownMode(): boolean {
    const mode = this.getEffectiveHideMode();
    return mode === ToolBarHideMode.SCROLL_DOWN || mode === ToolBarHideMode.SCROLL_DOWN_WITHMINI;
  }

  private isWithMiniMode(): boolean {
    const mode = this.getEffectiveHideMode();
    return mode === ToolBarHideMode.SCROLL_UP_WITHMINI || mode === ToolBarHideMode.SCROLL_DOWN_WITHMINI;
  }

  private isScrollSupported(): boolean {
    if (this.getDirectionValue() === Axis.Vertical) {
      return false;
    }
    const state = this.getStateValue();
    if (state === ToolBarState.MINIMIZED) {
      return this.isWithMiniMode();
    }
    return true;
  }

  private getInitialOffset(): number {
    return this.isScrollDownMode() ? this.getHideOffsetThresholdVp() : 0;
  }
}

export interface ToolBarInitialParams {
  dockArea: DockArea;
  direction?: Axis;
  state?: ToolBarState;
}

export interface ToolBarParams {
  toolBarList: AdvancedToolBarV2Item[];
  initialParams: ToolBarInitialParams;
  advancedToolBarModifier?: AdvancedToolBarV2Modifier;
  floatingConfigs?: ToolBarFloatingConfigs;
  controller?: ToolBarController;
  callbacks?: ToolBarCallbacks;
  hideController?: ToolBarHideController;
}

@ObservedV2
export class ToolBarConfigs {
  @Trace
  public toolBarList: AdvancedToolBarV2Item[];
  public initialParams: ToolBarInitialParams;
  @Trace
  public advancedToolBarModifier: AdvancedToolBarV2Modifier;
  @Trace
  public floatingConfigs?: ToolBarFloatingConfigs;
  public controller?: ToolBarController;
  @Trace
  public callbacks?: ToolBarCallbacks;
  public hideController?: ToolBarHideController;

  constructor(params: ToolBarParams) {
    this.toolBarList = params.toolBarList;
    this.initialParams = params.initialParams;
    this.advancedToolBarModifier = params.advancedToolBarModifier ?? new AdvancedToolBarV2Modifier();
    this.floatingConfigs = params.floatingConfigs;
    this.controller = params.controller;
    this.callbacks = params.callbacks;
    this.hideController = params.hideController;
  }
}

export enum ToolBarSafeAreaMode {
  NONE = 0,
  PADDING = 1,
  SAFEAREA_PADDING = 2
}

export interface ToolBarDockOffsetOptions {
  top?: LengthMetrics;
  right?: LengthMetrics;
  bottom?: LengthMetrics;
  left?: LengthMetrics;
}

export interface ToolBarSafeAreaOptions {
  top?: ToolBarSafeAreaMode;
  right?: ToolBarSafeAreaMode;
  bottom?: ToolBarSafeAreaMode;
  left?: ToolBarSafeAreaMode;
}

export interface ToolBarContainerOptions {
  dockOffset?: ToolBarDockOffsetOptions;
  gutter?: LengthMetrics;
  safeArea?: ToolBarSafeAreaOptions;
  adaptToHandedness?: HandednessAdaptationMode;
}

@ObservedV2
export class ToolBarContainerConfigs {
  @Trace
  public dockOffset?: ToolBarDockOffsetOptions;
  @Trace
  public gutter?: LengthMetrics;
  @Trace
  public safeArea?: ToolBarSafeAreaOptions;
  @Trace
  public adaptToHandedness?: HandednessAdaptationMode;
  @Trace
  public debugMode?: boolean;
  @Trace
  public debugAnimationMode?: boolean;

  constructor(options?: ToolBarContainerOptions) {
    this.dockOffset = options?.dockOffset;
    this.gutter = options?.gutter;
    this.safeArea = options?.safeArea;
    this.adaptToHandedness = options?.adaptToHandedness;
  }
}

//=====内部接口/类/工具=====
class ToolBarRect {
  readonly x: number;
  readonly y: number;
  readonly w: number;
  readonly h: number;

  contains(localX: number, localY: number): boolean {
    return this.x <= localX && localX <= this.x + this.w && this.y <= localY && localY <= this.y + this.h;
  }

  inflate(v: number): ToolBarRect {
    return new ToolBarRect(this.x - v, this.y - v, this.w + v * 2, this.h + v * 2);
  }

  intersects(other: ToolBarRect): boolean {
    return this.x < other.x + other.w && this.x + this.w > other.x &&
      this.y < other.y + other.h && this.y + this.h > other.y;
  }

  constructor(x: number, y: number, w: number, h: number) {
    this.x = x;
    this.y = y;
    this.w = w;
    this.h = h;
  }
}

class ToolBarDockOffset {
  readonly top: number;
  readonly bottom: number;
  readonly left: number;
  readonly right: number;

  constructor(top: number, bottom: number, left: number, right: number) {
    this.top = top;
    this.bottom = bottom;
    this.left = left;
    this.right = right;
  }
}

class AdvAreaRect extends ToolBarRect {
  readonly placement: ToolBarV2ItemPlacement;
  readonly label: string;
  private static readonly PLACEMENT_LABELS: Map<ToolBarV2ItemPlacement, string> = new Map([
    [ToolBarV2ItemPlacement.LEADING, 'L'],
    [ToolBarV2ItemPlacement.MAIN, 'M'],
    [ToolBarV2ItemPlacement.TRAILING, 'T'],
  ]);

  constructor(placement: ToolBarV2ItemPlacement, x: number, y: number, w: number, h: number) {
    super(x, y, w, h);

    this.placement = placement;
    this.label = AdvAreaRect.PLACEMENT_LABELS.get(placement) ?? 'X';
  }
}

class DockAreaRect extends ToolBarRect {
  readonly dockArea: DockArea;
  readonly label: string;
  static readonly DOCKAREA_LABELS: Map<DockArea, string> = new Map([
    [DockArea.TOP, 'TOP'],
    [DockArea.BOTTOM, 'BOTTOM'],
    [DockArea.LEFT, 'LEFT'],
    [DockArea.RIGHT, 'RIGHT'],
    [DockArea.TOP_LEFT, 'TL'],
    [DockArea.TOP_RIGHT, 'TR'],
    [DockArea.BOTTOM_LEFT, 'BL'],
    [DockArea.BOTTOM_RIGHT, 'BR']
  ]);

  constructor(dockArea: DockArea, x: number, y: number, w: number, h: number) {
    super(x, y, w, h);

    this.dockArea = dockArea;
    this.label = DockAreaRect.DOCKAREA_LABELS.get(dockArea) ?? 'UND';
  }
}

interface BuoyIconDescriptor {
  kind: 'symbolModifier' | 'resource';
  modifier?: SymbolGlyphModifier;
  resource?: ResourceStr;
}

interface HandednessAdaptationCallbacks {
  onChange: (hand: InteractionHand) => void;
}

class CommonUtils {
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

//=====ToolBarV2与ToolBarContainer交互的桥接层=====
@ObservedV2
class ToolBarContainerBridge {
  @Trace private leadingRect: AdvAreaRect | undefined = undefined;
  @Trace private mainRect: AdvAreaRect | undefined = undefined;
  @Trace private trailingRect: AdvAreaRect | undefined = undefined;
  @Trace public animScaleX: number = 1;
  @Trace public animScaleY: number = 1;
  @Trace public directionValue: Axis = Axis.Horizontal;
  @Trace public buoyMinimized: boolean = false;
  @Trace public buoyDragging: boolean = false;
  @Trace public buoyVisible: boolean = false;
  @Trace public buoyDraggable: boolean = true;
  @Trace public buoySizeVp: number = 48;
  @Trace public buoyIconSizeVp: number = 24;
  @Trace public buoyIcon: ResourceStr | undefined = undefined;
  @Trace public buoySymbolModifier: SymbolGlyphModifier | undefined = undefined;
  @Trace public buoyIconColor: ColorMetrics | undefined = undefined;
  @Trace public buoyText: ResourceStr | undefined = undefined;
  @Trace public buoyTextColor: ColorMetrics | undefined = undefined;
  public buoyBuilder: (() => void) | undefined = undefined;
  @Trace public buoyHasBuilder: boolean = false;
  @Trace public isFixedState: boolean = false;

  _setAreaRect(placement: number, x: number, y: number, w: number, h: number): void {
    const rect = new AdvAreaRect(placement, x, y, w, h);
    if (placement === ToolBarV2ItemPlacement.LEADING) {
      this.leadingRect = rect;
    } else if (placement === ToolBarV2ItemPlacement.TRAILING) {
      this.trailingRect = rect;
    } else {
      this.mainRect = rect;
    }
  }

  contains(localX: number, localY: number): boolean {
    return this.mainRect?.contains(localX, localY) ||
      this.leadingRect?.contains(localX, localY) ||
      this.trailingRect?.contains(localX, localY) ||
      false;
  }

  getAdvAreaRects(): AdvAreaRect[] {
    const result: AdvAreaRect[] = [];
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

  getAdvAreaBound(dir: Axis): [number, number] {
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

  public onDragStart?: () => void;
  public onDragUpdate?: (offsetX: number, offsetY: number) => void;
  public onDragEnd?: (offsetX: number, offsetY: number) => void;
  public onDragCancel?: () => void;
  public onBuoyTap?: () => void;
  public setGroupFade?: (active: boolean) => void;
  public updateAxisConfigChange?: () => void;
  public onGroupResizeEnd?: () => void;
  public setDirection?: (dir: number) => void;
  public getEffectiveMainAxisVp?: (percentRef?: number) => number;
  public getEffectiveCrossAxisVp?: (percentRef?: number) => number;
  public setConstraintMaxSize?: (maxWidth?: number, maxHeight?: number) => void;
  public setAdvAreaAlign?: (placement: ToolBarV2ItemPlacement) => void;
  public updateComputedAdvAreaRects?: (mainRef?: number, crossRef?: number) => void; //计算advAreas，并在ToolBarV2侧调用填充函数
  public onAccessorReady?: () => void;
}

@ComponentV2
struct ToolBarBridgeProvider {
  @Require @Param
  toolBarList: ToolBarV2Item[];
  @Require @Param
  advancedToolBarModifier: AdvancedToolBarV2Modifier;
  @Require @Param
  bridge: ToolBarContainerBridge;
  @Provider('__ToolBarContainerBridge')
  provideBridge: ToolBarContainerBridge = this.bridge;

  build() {
    ToolBarV2({
      toolBarList: this.toolBarList,
      advancedToolBarModifier: this.advancedToolBarModifier,
    })
  }
}

//=====热区管理=====
class DockAreaUtils {
  static readonly ALL_DOCKAREAS: DockArea[] = [
    DockArea.TOP,
    DockArea.BOTTOM,
    DockArea.LEFT,
    DockArea.RIGHT,
    DockArea.TOP_LEFT,
    DockArea.TOP_RIGHT,
    DockArea.BOTTOM_LEFT,
    DockArea.BOTTOM_RIGHT,
  ];
  private static readonly SNAP_SIDE_RATIO = 0.2;
  private static readonly SNAP_MIDDLE_LINE = 0.5;

  static getDockAreaType(area: DockArea): DockAreaType {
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
        console.error(
          'ToolBarContainer: Unexpected branch! DockAreaUtils.getDockAreaType area' + area);
        return DockAreaType.CORNER;
    }
  }

  static isCorner(area: DockArea): boolean {
    return DockAreaUtils.getDockAreaType(area) === DockAreaType.CORNER;
  }

  static getDirectionFromDockArea(area: DockArea, dir?: Axis) {
    switch (DockAreaUtils.getDockAreaType(area)) {
      case DockAreaType.SIDE:
        return Axis.Vertical;
      case DockAreaType.EDGE:
        return Axis.Horizontal;
      default:
        if (dir === undefined) {
          console.error(
            'ToolBarContainer: Unexpected branch! DockAreaUtils.getDirectionFromDockArea area:' + area + ' dir:' + dir);
          return Axis.Horizontal;
        }
        return dir;
    }
  }

  static getAdjacentEdgesForCorner(area: DockArea, isHorizontal: boolean): DockArea[] {
    if (!DockAreaUtils.isCorner(area)) {
      return [area, area];
    }
    const horizontalEdge: DockArea = (area === DockArea.TOP_LEFT || area === DockArea.TOP_RIGHT)
      ? DockArea.TOP : DockArea.BOTTOM;
    const verticalEdge: DockArea = (area === DockArea.TOP_LEFT || area === DockArea.BOTTOM_LEFT)
      ? DockArea.LEFT : DockArea.RIGHT;
    return isHorizontal
      ? [horizontalEdge, verticalEdge]
      : [verticalEdge, horizontalEdge];
  }

  static getBelongingEdgeDockArea(area: DockArea, dir: Axis): DockArea {
    return DockAreaUtils.getAdjacentEdgesForCorner(area, dir !== Axis.Vertical)[0];
  }

  static isDockAreaEnabled(area: DockArea, dockAreas: DockArea[]): boolean {
    return dockAreas.includes(area);
  }

  static isCornerNeedExtend(area: DockArea, dockAreas: DockArea[]): boolean {
    if (area === DockArea.TOP_LEFT || area === DockArea.BOTTOM_LEFT) {
      return !DockAreaUtils.isDockAreaEnabled(DockArea.LEFT, dockAreas);
    } else if (area === DockArea.TOP_RIGHT || area === DockArea.BOTTOM_RIGHT) {
      return !DockAreaUtils.isDockAreaEnabled(DockArea.RIGHT, dockAreas);
    } else {
      return false;
    }
  }

  static getDockAreaRect(area: DockArea, cw: number, ch: number, cornerExtend: boolean): DockAreaRect {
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

  static getDockAreaFromPosition(cw: number, ch: number, x: number, y: number, dockAreas: DockArea[]): DockArea {
    if (x <= cw * DockAreaUtils.SNAP_SIDE_RATIO) { //Left area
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
    } else if (x >= cw * (1.0 - DockAreaUtils.SNAP_SIDE_RATIO)) { //Right area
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
    } else { //Center area
      if (y < ch * DockAreaUtils.SNAP_MIDDLE_LINE) {
        return DockArea.TOP;
      } else {
        return DockArea.BOTTOM;
      }
    }
  }

  static getDockAreaAdvAlign(area: DockArea, dir: Axis): ToolBarV2ItemPlacement {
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

//=====位置管理=====
class ToolBarPositionUtils {
  private static getBreakpointSideDockOffset(cw: number): number { // in vp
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

  private static getBreakpointGutter(cw: number): number {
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

  static getEffectiveGutter(containerWidth: number, gutter?: LengthMetrics): number {
    if (gutter !== undefined) {
      const v = CommonUtils.lengthMetricsToVp(gutter, undefined);
      if (v >= 0) {
        return v;
      }
    }
    return ToolBarPositionUtils.getBreakpointGutter(containerWidth);
  }

  static getEffectiveDockOffset(containerWidth: number, containerHeight: number,
    dockOffset?: ToolBarDockOffsetOptions): ToolBarDockOffset {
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

  static mergeToolPadding(base: ToolBarDockOffset, dir?: Axis, occupy?: ToolBarDockOffset): ToolBarDockOffset {
    if (occupy === undefined || dir === undefined) {
      return base;
    }
    if (dir === Axis.Horizontal) {
      return new ToolBarDockOffset(base.top, base.bottom,
        base.left + Math.max(0, occupy.left), base.right + Math.max(0, occupy.right));
    } else {
      return new ToolBarDockOffset(base.top + Math.max(0, occupy.top), base.bottom + Math.max(0, occupy.bottom),
        base.left, base.right);
    }
  }

  static getContainerRectWithDockOffsetApplied(cw: number, ch: number,
    //部分原来使用该方法的需要换成getContainerRectWithPaddingApplied
    dockOffset?: ToolBarDockOffsetOptions, dir?: Axis, occupy?: ToolBarDockOffset): ToolBarRect {
    const offset0 = ToolBarPositionUtils.getEffectiveDockOffset(cw, ch, dockOffset);
    const offset = ToolBarPositionUtils.mergeToolPadding(offset0, dir, occupy)
    if (ch < 0 || cw < 0) {
      return new ToolBarRect(0, 0, 0, 0);
    }
    if (offset.left + offset.right >= cw || offset.top + offset.bottom >= ch) {
      return new ToolBarRect(cw / 2, ch / 2, 0, 0);
    }
    return new ToolBarRect(offset.left, offset.top,
      Math.max(0, cw - offset.left - offset.right),
      Math.max(0, ch - offset.top - offset.bottom));
  }

  private static getToolBarRectForDock(cw: number, ch: number, tw: number, th: number, area: DockArea): ToolBarRect {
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

  static clampToolBarRect(rect: ToolBarRect, offsetRect: ToolBarRect): ToolBarRect {
    const w = Math.min(rect.w, offsetRect.w);
    const h = Math.min(rect.h, offsetRect.h);
    const maxX = offsetRect.x + offsetRect.w - w;
    const maxY = offsetRect.y + offsetRect.h - h;
    const x = Math.max(offsetRect.x, Math.min(maxX, rect.x));
    const y = Math.max(offsetRect.y, Math.min(maxY, rect.y));
    return new ToolBarRect(x, y, w, h);
  }

  static getToolBarRectForDockExpanded(cw: number, ch: number, main: number, cross: number, area: DockArea,
    dir: Axis, dockOffset?: ToolBarDockOffsetOptions, occupy?: ToolBarDockOffset): ToolBarRect {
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

  static getToolBarRectForDockMinimized(cw: number, ch: number, buoySize: number, area: DockArea,
    dockOffset?: ToolBarDockOffsetOptions): ToolBarRect { //最小化悬浮球优先级最高，无需考虑挤占问题
    const cwSafe = Number.isFinite(cw) && cw > 0 ? cw : 0;
    const chSafe = Number.isFinite(ch) && ch > 0 ? ch : 0;
    const buoySafe = Number.isFinite(buoySize) && buoySize > 0 ? buoySize : 0;
    const rect = ToolBarPositionUtils.getToolBarRectForDock(cwSafe, chSafe, buoySafe, buoySafe, area);
    const offsetRect = ToolBarPositionUtils.getContainerRectWithDockOffsetApplied(cwSafe, chSafe, dockOffset);
    return ToolBarPositionUtils.clampToolBarRect(rect, offsetRect);
  }
}

//=====动画相关=====
class AnimateUtils {
  private static readonly ANIMATION_DURATION: number = 500;
  private static readonly SNAP_DURATION: number = 200;
  private static readonly MOVE_SPRING_DURATION: number = 300;

  static getAnimationDuration(): number {
    return AnimateUtils.ANIMATION_DURATION;
  }

  static getSnapDuration(): number {
    return AnimateUtils.SNAP_DURATION;
  }

  static getMoveSpringDuration(): number {
    return AnimateUtils.MOVE_SPRING_DURATION;
  }
}

//=====调试相关=====
@ComponentV2
struct ToolBarContainerDebugOverlay {
  @Require @Param containerWidth: number;
  @Require @Param containerHeight: number;
  @Require @Param containerConfigs: ToolBarContainerConfigs;
  @Require @Param toolbars: ToolBarConfigs[];
  @Require @Param runtimeStates: ToolBarRuntimeState[];
  @Require @Param bridges: ToolBarContainerBridge[];

  private getDockAreaDebugZoneColor(area: DockArea): Color {
    switch (DockAreaUtils.getDockAreaType(area)) {
      case DockAreaType.CORNER:
        return 0xFF44DD44;
      case DockAreaType.EDGE:
        return 0xFFFF66AA;
      case DockAreaType.SIDE:
        return 0xFF4488FF;
      default:
        console.error('ToolBarContainer: Unexpected branch! DockAreaUtils.getDockAreaDebugZoneColor area' + area);
        return 0xFF000000;
    }
  }

  private getDockAreaDebugZoneBgColor(area: DockArea): number {
    return 0x1A000000 | (this.getDockAreaDebugZoneColor(area) & 0x00FFFFFF);
  }

  private getDockAreaRectsForDebug(cw: number, ch: number, dockAreas: DockArea[]): DockAreaRect[] {
    const result: DockAreaRect[] = [];
    for (let i = 0; i < dockAreas.length; i++) {
      const area = dockAreas[i];
      result.push(DockAreaUtils.getDockAreaRect(area, cw, ch, DockAreaUtils.isCornerNeedExtend(area, dockAreas)));
    }
    return result;
  }

  private getBuoyIconSize(index: number): number {
    const size = this.toolbars[index]?.floatingConfigs?.minimizeConfigs?.buoySize;
    const crossAxis = this.bridges[index]?.getEffectiveCrossAxisVp?.() ?? DEFAULT_BUOY_SIZE;
    const fallback = crossAxis > 0 ? crossAxis : DEFAULT_BUOY_SIZE;
    const maxSize = Math.max(36, crossAxis > 0 ? crossAxis : DEFAULT_BUOY_SIZE);
    const requested = size !== undefined ? CommonUtils.lengthMetricsToVp(size) : fallback;
    const value = Number.isFinite(requested) ? requested : fallback;
    return Math.max(36, Math.min(maxSize, value));
  }

  private getDockAreas(index: number): DockArea[] {
    return this.toolbars[index].floatingConfigs?.dockAreas ?? DockAreaUtils.ALL_DOCKAREAS;
  }

  private isMinimized(index: number): boolean {
    return this.runtimeStates[index].state === ToolBarState.MINIMIZED;
  }

  private getToolBarLabel(index: number): string {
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

  private lengthMetricsToString(lm: LengthMetrics | undefined): string {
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

  private getSafeAreaModeText(mode?: ToolBarSafeAreaMode): string {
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

  private getToolBarCount(): number {
    return Math.min(this.toolbars.length, this.runtimeStates.length, this.bridges.length, getMaxToolBars());
  }

  private getToolBarContainerLabel(): string {
    const cw = this.containerWidth
    const ch = this.containerHeight
    const dockOffset =
      `T: ${this.lengthMetricsToString(this.containerConfigs.dockOffset?.top)}, ` +
        `B: ${this.lengthMetricsToString(this.containerConfigs.dockOffset?.bottom)}, ` +
        `L: ${this.lengthMetricsToString(this.containerConfigs.dockOffset?.left)}, ` +
        `R: ${this.lengthMetricsToString(this.containerConfigs.dockOffset?.right)}`;
    const safeArea =
      `T: ${this.getSafeAreaModeText(this.containerConfigs.safeArea?.top)}, ` +
        `B: ${this.getSafeAreaModeText(this.containerConfigs.safeArea?.bottom)}, ` +
        `L: ${this.getSafeAreaModeText(this.containerConfigs.safeArea?.left)}, ` +
        `R: ${this.getSafeAreaModeText(this.containerConfigs.safeArea?.right)}`;
    return `ContainerSize: ${cw}x${ch}\n` +
      `DockOffset: ${dockOffset}\n` +
      `SafeArea: ${safeArea}\n` +
      `Gutter: ${this.lengthMetricsToString(this.containerConfigs.gutter)}\n` +
      `ToolBars: ${this.getToolBarCount()}, Handedness: ${this.containerConfigs.adaptToHandedness}`;
  }

  private getAdvAreasForDebug(index: number): AdvAreaRect[] {
    return this.bridges[index]?.getAdvAreaRects() || [];
  }

  @Builder
  toolBarDebugOverlay(index: number) {
    if (this.runtimeStates[index].isDragging) {
      ForEach(this.getDockAreaRectsForDebug(this.containerWidth, this.containerHeight, this.getDockAreas(index)),
        (rect: DockAreaRect) => {
          Stack() {
            Text(rect.label)
              .fontSize(14)
              .fontWeight(FontWeight.Bold)
              .fontColor(this.getDockAreaDebugZoneColor(rect.dockArea))
          }
          .width(rect.w)
          .height(rect.h)
          .offset({ x: rect.x, y: rect.y })
          .borderWidth(2)
          .borderColor(this.getDockAreaDebugZoneColor(rect.dockArea))
          .backgroundColor(this.getDockAreaDebugZoneBgColor(rect.dockArea))
          .hitTestBehavior(HitTestMode.None)
          .zIndex(1)
        }, (rect: DockAreaRect,
          rectIndex: number) => `snapzone_${index}_${rect.dockArea}_${rect.x}_${rect.y}_${rect.w}_${rect.h}`)
    }

    if (this.runtimeStates[index].width > 0 && this.runtimeStates[index].height > 0) {
      Stack() {
        Text(this.getToolBarLabel(index))
          .fontSize(10)
          .fontWeight(FontWeight.Bold)
          .offset({ x: 0, y: -14 })
          .fontColor(0xFFFF8800)
          .hitTestBehavior(HitTestMode.Transparent)
          .zIndex(3)
          .backgroundColor(0x7FFFFFFF)
          .width(LayoutPolicy.fixAtIdealSize)
      }
      .width(this.isMinimized(index) ? this.getBuoyIconSize(index) : this.runtimeStates[index].width)
      .height(this.isMinimized(index) ? this.getBuoyIconSize(index) : this.runtimeStates[index].height)
      .offset({
        x: this.runtimeStates[index].offsetX + this.runtimeStates[index].hiddenOffsetX,
        y: this.runtimeStates[index].offsetY + this.runtimeStates[index].hiddenOffsetY
      })
      .borderWidth(2)
      .borderColor(0xFFFF8800)
      .borderStyle(BorderStyle.Dashed)
      .hitTestBehavior(HitTestMode.Transparent)
      .zIndex(3)
      .alignContent(Alignment.TopStart)
    }

    ForEach(this.getAdvAreasForDebug(index),
      (entry: AdvAreaRect, rectIndex: number) => {
        Stack() {
          Text(entry.label)
            .fontSize(10)
            .fontWeight(FontWeight.Bold)
            .fontColor(0xFF00DDDD)
        }
        .width(entry.w)
        .height(entry.h)
        .offset({
          x: this.runtimeStates[index].offsetX + entry.x,
          y: this.runtimeStates[index].offsetY + entry.y
        })
        .borderWidth(2)
        .borderColor(0xFF00DDDD)
        .backgroundColor(0x3300DDDD)
        .hitTestBehavior(HitTestMode.Transparent)
        .zIndex(3)
      }, (entry: AdvAreaRect,
        rectIndex: number) => `draggable_${index}_${entry.label}_${entry.x}_${entry.y}_${entry.w}_${entry.h}`)
  }

  //容器级别的调试布局
  build() {
    Stack() {
      ForEach(this.toolbars.slice(0, this.getToolBarCount()), (config: ToolBarConfigs, index: number) => {
        this.toolBarDebugOverlay(index)
      }, (config: ToolBarConfigs, index: number) => `debug_${index}`)

      Stack() {
        Text(this.getToolBarContainerLabel())
          .fontSize(10)
          .fontWeight(FontWeight.Bold)
          .offset({ x: 10, y: 10 })
          .fontColor(0xFFFF0088)
          .lineHeight(14)
          .textAlign(TextAlign.Start)
          .hitTestBehavior(HitTestMode.Transparent)
          .zIndex(3)
          .backgroundColor(0x7FFFFFFF)
      }
      .width('100%')
      .height('100%')
      .alignContent(Alignment.End)
    }
    .width('100%')
    .height('100%')
    .alignContent(Alignment.TopStart)
    .hitTestBehavior(HitTestMode.Transparent)
  }
}

//=====跟手相关=====
class HandednessAdaptationRecognizer {
  private lastConfirmed: InteractionHand = InteractionHand.NONE;
  private callbacks: HandednessAdaptationCallbacks;

  constructor(callbacks: HandednessAdaptationCallbacks) {
    this.callbacks = callbacks;
  }

  getCurrentHand(): InteractionHand {
    return this.lastConfirmed;
  }

  updateFromTouch(touches?: TouchObject[]): boolean {
    if (touches === undefined || touches.length < 1) {
      return false;
    }
    const rawHand = touches[touches.length - 1].hand;
    const lastHand: InteractionHand = rawHand ?? InteractionHand.NONE;
    if (lastHand === this.lastConfirmed || lastHand === InteractionHand.NONE) {
      return false;
    }
    this.lastConfirmed = lastHand;
    this.callbacks.onChange(lastHand);
    return true;
  }

  getHandednessTargetArea(currentArea: DockArea, hand: InteractionHand): DockArea {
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

  reset(): void {
    this.lastConfirmed = InteractionHand.NONE;
  }
}

//=====安全区相关=====
const SAFE_AREA_AVOID_GAP: number = 16;
const SAFE_AREA_SPRING_STIFFNESS: number = 228;
const SAFE_AREA_SPRING_DAMPING: number = 30;

@ObservedV2
class MirrorSafeAreaState {
  @Trace
  public top: ToolBarSafeAreaMode = ToolBarSafeAreaMode.NONE;
  @Trace
  public right: ToolBarSafeAreaMode = ToolBarSafeAreaMode.NONE;
  @Trace
  public bottom: ToolBarSafeAreaMode = ToolBarSafeAreaMode.NONE;
  @Trace
  public left: ToolBarSafeAreaMode = ToolBarSafeAreaMode.NONE;
}

//=====运行时信息=====
function getMaxToolBars(): number {
  return 4;
}

function getMaxDraggableToolBars(): number {
  return 2;
}

@ObservedV2
class ToolBarRuntimeState {
  @Trace public state: ToolBarState = ToolBarState.FLOATING; //默认状态为FLOATING
  @Trace public dockArea: DockArea = DockArea.BOTTOM; //预期不会为空，初始先赋一个BOTTOM
  @Trace public direction: Axis = Axis.Horizontal;
  @Trace public width: number = 0;
  @Trace public height: number = 0;
  @Trace public offsetX: number = 0;
  @Trace public offsetY: number = 0;
  @Trace public expectedMain: number = 0; //预期的以ToolBarContainer为参考的主轴长度
  @Trace public expectedCross: number = 0; //只需要在ToolBarV2的主轴/交叉轴长度变化、方向变化、或容器尺寸变化的时候需要更新
  //拖拽相关
  @Trace public isDragging: boolean = false;
  @Trace public dragStartPosX: number = 0;
  @Trace public dragStartPosY: number = 0;
  @Trace public dragOffsetX: number = 0;
  @Trace public dragOffsetY: number = 0;
  @Trace public lastFingerLocalX: number = 0;
  @Trace public lastFingerLocalY: number = 0;
  @Trace public dragVisualMinimized: boolean = false;
  @Trace public handXScale: number = 1;
  @Trace public handYScale: number = 1;
  @Trace public hiddenVisibility: Visibility = Visibility.Visible;
  public hideByScroll: boolean = false;
  @Trace public displayVisibility: Visibility = Visibility.Visible;
  @Trace public hiddenOpacity: number = 1;
  @Trace public hiddenOffsetX: number = 0;
  @Trace public hiddenOffsetY: number = 0;
  public hideAnimTimers: number[] = [];
  //多工具栏仲裁用
  public dockAreaPriority = 0;
}

//=====ToolBarContainer主体=====
@ComponentV2
export struct ToolBarContainer {
  @BuilderParam
  content: Callback<void>;
  @Require @Param
  readonly toolbars: ToolBarConfigs[];
  @Param
  containerConfigs: ToolBarContainerConfigs | undefined = undefined;
  @Local containerWidth: number = 0;
  @Local containerHeight: number = 0;
  @Local runtimeStates: ToolBarRuntimeState[] = [];
  private bridges: ToolBarContainerBridge[] = [];
  @Local activeToolBarIndex?: number;
  private bridgeReady: boolean[] = [];
  private configRefs: ToolBarConfigs[] = [];
  private configIds: Map<ToolBarConfigs, number> = new Map();
  private nextConfigId: number = 1;
  private toolBarListInitialized: boolean = false;
  private toolBarSyncScheduled: boolean = false;
  private layoutOrder: number[] = []; //ȼ飬ڶ๤
  @Local mirrorSafeArea: MirrorSafeAreaState = new MirrorSafeAreaState();

  private getToolBarZIndex(index: number): number {
    return index === this.activeToolBarIndex ? 2 : 1;
  }

  //跟手相关
  private handRecognizer: HandednessAdaptationRecognizer = new HandednessAdaptationRecognizer({
    onChange: (hand: InteractionHand) => {
      if (this.isHandednessAdaptionEnabled()) {
        this.applyHandednessAdjustment(0, hand);
      }
    }
  })

  @Monitor('containerConfigs.adaptToHandedness')
  onAdaptToHandednessChange(mon: IMonitor): void {
    const on: HandednessAdaptationMode = mon.value<HandednessAdaptationMode>()?.now ?? HandednessAdaptationMode.NONE;
    if (on !== HandednessAdaptationMode.DEFAULT) {
      this.handRecognizer.reset();
    }
  }

  private getToolBarCount(): number {
    return Math.min(this.toolbars.length, this.runtimeStates.length, this.bridges.length, getMaxToolBars());
  }

  private getToolBarConfigKey(config: ToolBarConfigs): string {
    let id = this.configIds.get(config);
    if (id === undefined) {
      id = this.nextConfigId++;
      this.configIds.set(config, id);
    }
    return `toolbar_${id}`;
  }

  private isIndexValid(index: number): boolean {
    return index >= 0 && index < this.getToolBarCount();
  }

  aboutToAppear(): void {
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

  private initRuntimeState(index: number): void {
    const config = this.toolbars[index];
    const rs = this.runtimeStates[index];
    const dockArea = config.initialParams.dockArea;
    rs.dockArea = DockAreaUtils.ALL_DOCKAREAS.includes(dockArea) ? dockArea : DockArea.BOTTOM;
    rs.state = config.initialParams.state ? config.initialParams.state : ToolBarState.FLOATING;
    const direction = DockAreaUtils.getDirectionFromDockArea(dockArea, config.initialParams.direction);
    rs.direction = direction === Axis.Horizontal || direction === Axis.Vertical ? direction : Axis.Horizontal;
  }

  private attachBridgeReady(index: number): void {
    const bridge = this.bridges[index];
    if (!bridge) {
      return;
    }
    bridge.onAccessorReady = () => {
      this.bridgeReady[index] = true;
      this.trySyncAfterAccessorsReady();
    };
  }

  private trySyncAfterAccessorsReady(): void {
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

  private bindToolBarConfig(index: number): void {
    const config = this.toolbars[index];
    config.controller?.__bindToToolBar(
      (area: DockArea, direction?: Axis) => this.doSetDock(index, area, direction),
      () => this.doPin(index),
      () => this.doUnpin(index),
      () => this.doMinimize(index),
      () => this.doRestore(index),
      (): ToolBarState => this.doGetState(index),
      (): DockArea => this.doGetDockArea(index),
      (): Axis => this.doGetDirection(index)
    );
    config.hideController?.__bindToToolBar(
      (): Visibility => this.runtimeStates[index].hiddenVisibility,
      (slide: boolean) => this.setToolBarHiddenVisibility(index, Visibility.Hidden, slide),
      (slide: boolean) => this.setToolBarHiddenVisibility(index, Visibility.Visible, slide),
      (): ToolBarState => this.doGetState(index),
      (): Axis => this.doGetDirection(index)
    );
  }

  private scheduleToolBarReconcile(): void {
    if (this.toolBarSyncScheduled) {
      return;
    }
    this.toolBarSyncScheduled = true;
    setTimeout(() => {
      this.toolBarSyncScheduled = false;
      this.reconcileToolBars();
    }, 0);
  }

  @Computed
  get toolBarConfigFingerprint(): string {
    let fingerprint = '';
    for (let i = 0; i < this.toolbars.length; i++) {
      fingerprint += `${i}:${this.getToolBarConfigKey(this.toolbars[i])};`;
    }
    return fingerprint;
  }

  @Monitor('toolBarConfigFingerprint')
  onToolBarConfigFingerprintChange(): void {
    this.scheduleToolBarReconcile();
  }

  @Monitor('toolbars')
  onToolbarsChange(): void {
    this.scheduleToolBarReconcile();
  }

  @Monitor('toolbars.length')
  onToolbarsLengthChange(): void {
    this.scheduleToolBarReconcile();
  }

  private reconcileToolBars(): void {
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
    const nextStates: ToolBarRuntimeState[] = [];
    const nextBridges: ToolBarContainerBridge[] = [];
    const nextReady: boolean[] = [];
    const newConfigs: boolean[] = [];
    const usedConfigs: boolean[] = [];
    const usedBridges: boolean[] = [];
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

  aboutToDisappear(): void {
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

  private ensureHideControllerVisibility(index: number, dir: Axis): void {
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

  private setToolBarHiddenVisibility(index: number, visibility: Visibility, slide: boolean = false): void {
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

  private clearToolBarHiddenAnimation(index: number): void {
    const rs = this.runtimeStates[index];
    for (let i = 0; i < rs.hideAnimTimers.length; i++) {
      clearTimeout(rs.hideAnimTimers[i]);
    }
    rs.hideAnimTimers = [];
  }

  private getHiddenAnimCurve(): ICurve {
    return curves.interpolatingSpring(0, 1, HIDE_ANIM_SPRING_STIFFNESS, HIDE_ANIM_SPRING_DAMPING);
  }

  private getHiddenAnimTempo(): number {
    return this.containerConfigs?.debugAnimationMode === true ? 0.05 : 1;
  }

  private getHiddenPhaseDelay(durationMs: number): number {
    return Math.max(1, Math.round(durationMs * this.getHiddenAnimTempo()));
  }

  private playToolBarShowAnimation(index: number, slide: boolean): void {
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
    animateTo({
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
      animateTo({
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

  private playToolBarHideAnimation(index: number, slide: boolean): void {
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
    animateTo({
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
      animateTo({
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

  private setupBridgeCallbacks(index: number): void {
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
      const con = ToolBarPositionUtils.getContainerRectWithDockOffsetApplied(this.containerWidth, this.containerHeight,
        this.containerConfigs?.dockOffset);
      const startRect = ToolBarPositionUtils.clampToolBarRect(
        new ToolBarRect(rs.dragStartPosX - buoySize / 2, rs.dragStartPosY - buoySize / 2, buoySize, buoySize), con);
      rs.offsetX = startRect.x;
      rs.offsetY = startRect.y;
      this.activeToolBarIndex = index;
      animateTo({
        duration: AnimateUtils.getMoveSpringDuration(),
        tempo: (this.containerConfigs?.debugAnimationMode === true ? 0.05 : 1),
        curve: this.getBuoySpringCurve()
      }, () => {
        rs.dragVisualMinimized = true;
        this.syncAllToolBarLayouts(ToolBarLayoutChangeReason.DRAG_START);
      });
      this.toolbars[index].callbacks?.onDragStart?.();
    }

    bridge.onDragUpdate = (offsetX: number, offsetY: number) => {
      const rs = this.runtimeStates[index];
      if (!rs.isDragging) {
        return;
      }
      rs.dragOffsetX = offsetX;
      rs.dragOffsetY = offsetY;
      const buoySize = this.getBuoyIconSize(index);
      const con = ToolBarPositionUtils.getContainerRectWithDockOffsetApplied(this.containerWidth, this.containerHeight,
        this.containerConfigs?.dockOffset);
      const rct = ToolBarPositionUtils.clampToolBarRect(
        new ToolBarRect(rs.dragStartPosX + rs.dragOffsetX - buoySize / 2,
          rs.dragStartPosY + rs.dragOffsetY - buoySize / 2,
          buoySize, buoySize), con);
      rs.offsetX = rct.x;
      rs.offsetY = rct.y;
      this.toolbars[index].callbacks?.onDrag?.(rs.offsetX, rs.offsetY);
    };

    bridge.onDragEnd = (offsetX: number, offsetY: number) => {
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
    }

    bridge.onBuoyTap = () => {
      if (!this.isDraggable(index)) {
        return;
      }
      this.doRestore(index, true);
    }

    bridge.updateAxisConfigChange = () => {
      this.moveLayoutOrderByState(index, false);
      this.syncAllToolBarLayouts(ToolBarLayoutChangeReason.ADV_AREA_CHANGE);
    }

    bridge.onGroupResizeEnd = () => {
      this.syncAllToolBarLayouts(ToolBarLayoutChangeReason.ADV_AREA_CHANGE);
    }

  }

  private updateToolBarExpectedAxis(index: number) {
    const rs = this.runtimeStates[index];
    const horizontal = this.getEffectiveDirection(index) === Axis.Horizontal;
    const bridge = this.bridges[index];
    if (!bridge || !bridge.getEffectiveMainAxisVp || !bridge.getEffectiveCrossAxisVp) {
      return;
    }
    //让ToolBarV2以当前方方向和容器尺寸参考，计算出尺寸
    rs.expectedMain = bridge.getEffectiveMainAxisVp(horizontal ? this.containerWidth : this.containerHeight);
    rs.expectedCross = bridge.getEffectiveCrossAxisVp(horizontal ? this.containerHeight : this.containerWidth);
  }

  private getBuoySpringCurve(): ICurve {
    return curves.interpolatingSpring(0, 1, BUOY_ANIM_SPRING_STIFFNESS, BUOY_ANIM_SPRING_DAMPING);
  }

  private getMoveSpringCurve(): ICurve {
    return curves.interpolatingSpring(
      HANDEDNESS_SPRING_VELOCITY, HANDEDNESS_SPRING_MASS,
      HANDEDNESS_STIFFNESS, HANDEDNESS_DAMPING,
    );
  }

  private isHandednessAdaptionEnabled(): boolean {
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

  private applyHandednessAdjustment(index: number, hand: InteractionHand): void {
    const rs = this.runtimeStates[index];
    if (!rs || rs.state === ToolBarState.FIXED || rs.isDragging) {
      return;
    }

    const currentArea = rs.dockArea;
    const targetArea = this.handRecognizer.getHandednessTargetArea(currentArea, hand);
    if (targetArea === currentArea) {
      return;
    }

    const springCurve: ICurve = curves.interpolatingSpring(
      HANDEDNESS_SPRING_VELOCITY, HANDEDNESS_SPRING_MASS,
      HANDEDNESS_STIFFNESS, HANDEDNESS_DAMPING
    );

    animateTo({
      duration: HANDEDNESS_SCALE_DURATION,
      tempo: (this.containerConfigs?.debugAnimationMode === true ? 0.05 : 1),
      curve: springCurve
    }, () => {
      this.updateToolBarState(index, undefined, targetArea, undefined);
    });

    animateTo({
      duration: HANDEDNESS_SCALE_DURATION,
      tempo: (this.containerConfigs?.debugAnimationMode === true ? 0.05 : 1),
      curve: springCurve
    }, () => {
      rs.handXScale = HANDEDNESS_ITEM_X_SCALE;
      rs.handYScale = HANDEDNESS_ITEM_Y_SCALE;
    });
    setTimeout(() => {
      animateTo({
        duration: HANDEDNESS_SCALE_DURATION,
        tempo: (this.containerConfigs?.debugAnimationMode === true ? 0.05 : 1),
        curve: springCurve
      }, () => {
        rs.handXScale = HANDEDNESS_NORMAL_SCALE;
        rs.handYScale = HANDEDNESS_NORMAL_SCALE;
      });
    }, HANDEDNESS_SCALE_DURATION);
  }

  private isFixed(index: number): boolean {
    return this.runtimeStates[index].state === ToolBarState.FIXED;
  }

  private isFloating(index: number): boolean {
    return this.runtimeStates[index].state === ToolBarState.FLOATING;
  }

  private isMinimized(index: number): boolean {
    return this.runtimeStates[index].state === ToolBarState.MINIMIZED;
  }

  private isDraggable(index: number): boolean {
    if (this.runtimeStates[index].state === ToolBarState.FIXED) {
      return false;
    }
    if (this.getToolBarCount() > getMaxDraggableToolBars()) {
      return false;
    }
    return this.toolbars[index].floatingConfigs?.draggable ?? true;
  }

  private hasOtherDragging(index: number): boolean {
    const count = this.getToolBarCount();
    for (let i = 0; i < count; i++) {
      if (i !== index && this.runtimeStates[i].isDragging) {
        return true;
      }
    }
    return false;
  }

  private isEdgeOccupiedByOther(index: number, area: DockArea, dir: Axis): boolean { //想要以展开态吸附的边，是否整个边已被占用
    const targetEdge = DockAreaUtils.getBelongingEdgeDockArea(area, dir);
    for (let i = 0; i < this.runtimeStates.length; i++) {
      const rs = this.runtimeStates[i];
      if (i === index || rs.state === ToolBarState.MINIMIZED && DockAreaUtils.isCorner(rs.dockArea) || rs.isDragging) {
        continue;
      }
      if (DockAreaUtils.getBelongingEdgeDockArea(rs.dockArea, rs.direction) === targetEdge) {
        return true;
      }
    }
    return false;
  }

  private isAreaOccupiedByOther(index: number, area: DockArea): boolean {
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

  private getDockAreas(index: number): DockArea[] {
    return this.toolbars[index].floatingConfigs?.dockAreas ?? DockAreaUtils.ALL_DOCKAREAS;
  }

  private getEffectiveDirection(index: number): Axis {
    return DockAreaUtils.getDirectionFromDockArea(this.runtimeStates[index].dockArea,
      this.runtimeStates[index].direction);
  }

  private collectClaims(index: number): ToolBarRect[] {
    const rs = this.runtimeStates[index];
    if (rs.state === ToolBarState.MINIMIZED) {
      const buoyRect = ToolBarPositionUtils.getToolBarRectForDockMinimized(this.containerWidth, this.containerHeight,
        this.getBuoyIconSize(index), rs.dockArea, this.containerConfigs?.dockOffset);
      return [buoyRect];
    }
    const result: ToolBarRect[] = [];
    const areas = this.bridges[index]?.getAdvAreaRects() ?? [];
    for (let i = 0; i < areas.length; i++) {
      const r = areas[i];
      if (r.w > 0 && r.h > 0) {
        result.push(new ToolBarRect(rs.offsetX + r.x, rs.offsetY + r.y, r.w, r.h));
      }
    }
    if (result.length === 0 && rs.width > 0 && rs.height > 0) { //特殊情况回退，如果advArea信息还不可用，使用工具栏整体尺寸
      result.push(new ToolBarRect(rs.offsetX, rs.offsetY, rs.width, rs.height));
    }
    return result;
  }

  private getContentSpan(index: number, dir: Axis, baseRect: ToolBarRect): [number, number] {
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

  private getOccupiedPadding(index: number, dir: Axis): ToolBarDockOffset {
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

  private initLayoutOrder(): void {
    const priority: DockArea[] = [
      DockArea.BOTTOM, DockArea.BOTTOM_LEFT, DockArea.BOTTOM_RIGHT,
      DockArea.LEFT, DockArea.RIGHT, DockArea.TOP_LEFT, DockArea.TOP_RIGHT, DockArea.TOP
    ];
    const indices: number[] = [];
    for (let i = 0; i < this.runtimeStates.length; i++) {
      this.runtimeStates[i].dockAreaPriority = priority.indexOf(this.runtimeStates[i].dockArea);
      indices.push(i);
    }
    indices.sort((a: number, b: number) => {
      const ma = this.runtimeStates[a].state === ToolBarState.MINIMIZED ? 0 : 1;
      const mb = this.runtimeStates[b].state === ToolBarState.MINIMIZED ? 0 : 1;
      if (ma !== mb) {
        return ma - mb;
      }
      return this.runtimeStates[a].dockAreaPriority - this.runtimeStates[b].dockAreaPriority;
    });
    this.layoutOrder = indices;
  }

  private moveLayoutOrderByState(index: number, toFront?: boolean): void {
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

  private syncBuoyBridgeState(index: number): void {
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
    bridge.buoyIcon = icon !== undefined && !(icon instanceof SymbolGlyphModifier) ? icon as ResourceStr : undefined;
    bridge.buoySymbolModifier = icon instanceof SymbolGlyphModifier ? icon : undefined;
    bridge.buoyIconColor = minimizeConfigs?.iconColor;
    bridge.buoyText = minimizeConfigs?.text;
    bridge.buoyTextColor = minimizeConfigs?.textColor;
    bridge.buoyHasBuilder = minimizeConfigs?.builder !== undefined;
    bridge.buoyBuilder = minimizeConfigs?.builder as (() => void) | undefined;
    bridge.setGroupFade?.(bridge.buoyVisible);
  }

  private syncToolBarSizeForDirection(index: number, dir: Axis): void {
    const rs = this.runtimeStates[index];
    this.updateToolBarExpectedAxis(index);
    const baseLimit = ToolBarPositionUtils.getContainerRectWithDockOffsetApplied(this.containerWidth,
      this.containerHeight, this.containerConfigs?.dockOffset);
    let occupy = new ToolBarDockOffset(0, 0, 0, 0);
    if (rs.state !== ToolBarState.MINIMIZED) {
      const tw = Math.min(dir === Axis.Horizontal ? rs.expectedMain : rs.expectedCross, baseLimit.w);
      const th = Math.min(dir === Axis.Horizontal ? rs.expectedCross : rs.expectedMain, baseLimit.h);
      this.bridges[index]?.setConstraintMaxSize?.(tw, th);
      this.bridges[index]?.updateComputedAdvAreaRects?.(this.containerWidth, this.containerHeight);
      occupy = this.getOccupiedPadding(index, dir);
    }
    const limit = ToolBarPositionUtils.getContainerRectWithDockOffsetApplied(this.containerWidth,
      this.containerHeight, this.containerConfigs?.dockOffset, dir, occupy);
    rs.width = Math.min(dir === Axis.Horizontal ? rs.expectedMain : rs.expectedCross, limit.w);
    rs.height = Math.min(dir === Axis.Horizontal ? rs.expectedCross : rs.expectedMain, limit.h);
    this.bridges[index]?.setConstraintMaxSize?.(rs.width, rs.height);
    this.bridges[index]?.updateComputedAdvAreaRects?.(this.containerWidth, this.containerHeight);
  }

  private syncAllToolBarLayouts(reason: ToolBarLayoutChangeReason = ToolBarLayoutChangeReason.COMMAD) {
    if (this.containerWidth <= 0 || this.containerHeight <= 0) {
      return;
    }
    if (reason === ToolBarLayoutChangeReason.INIT) {
      this.initLayoutOrder();
    }

    const baseLimit = ToolBarPositionUtils.getContainerRectWithDockOffsetApplied(this.containerWidth,
      this.containerHeight, this.containerConfigs?.dockOffset);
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
      const limit = ToolBarPositionUtils.getContainerRectWithDockOffsetApplied(this.containerWidth,
        this.containerHeight, this.containerConfigs?.dockOffset, dir, occupy);
      rs.width = Math.min(dir === Axis.Horizontal ? rs.expectedMain : rs.expectedCross, limit.w);
      rs.height = Math.min(dir === Axis.Horizontal ? rs.expectedCross : rs.expectedMain, limit.h);
      this.bridges[i]?.setConstraintMaxSize?.(rs.width, rs.height);
      this.setToolBarPositionToDock(i, occupy);
      this.bridges[i]?.updateComputedAdvAreaRects?.(this.containerWidth, this.containerHeight);
    }
  }

  private updateToolBarState(index: number, state?: ToolBarState, area?: DockArea, direction?: Axis) {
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

  private setToolBarPositionToDock(index: number, occupy?: ToolBarDockOffset): void {
    const rs = this.runtimeStates[index];
    if (rs.isDragging) {
      return;
    }
    const rct = this.getCurrentPosition(index, occupy);
    rs.offsetX = rct.x;
    rs.offsetY = rct.y;
  }

  private abortDragSession(index: number): void {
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
    animateTo({
      duration: AnimateUtils.getMoveSpringDuration(),
      tempo: (this.containerConfigs?.debugAnimationMode === true ? 0.05 : 1),
      curve: this.getBuoySpringCurve()
    }, () => {
      this.syncAllToolBarLayouts(ToolBarLayoutChangeReason.DRAG_CANCEL);
    });
  }

  private getCurrentPosition(index: number, occupy?: ToolBarDockOffset): ToolBarRect {
    const rs = this.runtimeStates[index];
    const cw = this.containerWidth;
    const ch = this.containerHeight;
    const buoySize = this.getBuoyIconSize(index)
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

  private transitionToState(index: number, newState: ToolBarState): void {
    const rs = this.runtimeStates[index];
    if (newState === rs.state) {
      return;
    }

    const needsAnimation = newState === ToolBarState.MINIMIZED || rs.state === ToolBarState.MINIMIZED;
    const applyState = (): void => {
      this.updateToolBarState(index, newState, undefined, undefined);
      // rs.dragVisualMinimized = newState === ToolBarState.MINIMIZED;
    };
    if (needsAnimation) {
      animateTo({
        duration: AnimateUtils.getMoveSpringDuration(),
        tempo: (this.containerConfigs?.debugAnimationMode === true ? 0.05 : 1),
        curve: this.getBuoySpringCurve()
      }, applyState);
    } else {
      applyState();
    }
  }

  private doSetDock(index: number, area: DockArea, direction?: Axis): void {
    if (!DockAreaUtils.ALL_DOCKAREAS.includes(area)) {
      return;
    }
    if (direction !== undefined && direction !== Axis.Horizontal && direction !== Axis.Vertical) {
      return;
    }
    const rs = this.runtimeStates[index];
    const dir = DockAreaUtils.isCorner(area) ? direction ?? rs.direction : DockAreaUtils.getDirectionFromDockArea(area);
    if (rs.dockArea === area && this.getEffectiveDirection(index) === dir) {
      return;
    }
    this.abortDragSession(index);
    this.activeToolBarIndex = index;

    animateTo({
      duration: AnimateUtils.getMoveSpringDuration(),
      tempo: (this.containerConfigs?.debugAnimationMode === true ? 0.05 : 1),
      curve: this.getMoveSpringCurve()
    }, () => {
      this.updateToolBarState(index, undefined, area, dir);
    });
  }

  private doPin(index: number): void {
    if (this.isFixed(index)) {
      return;
    }
    this.abortDragSession(index);
    this.activeToolBarIndex = index;
    this.transitionToState(index, ToolBarState.FIXED);
  }

  private doUnpin(index: number): void {
    if (this.isFixed(index)) {
      this.abortDragSession(index);
      this.activeToolBarIndex = index;
      this.transitionToState(index, ToolBarState.FLOATING);
    }
  }

  private doMinimize(index: number): void {
    if (this.isFloating(index)) {
      this.abortDragSession(index);
      this.activeToolBarIndex = index;
      this.transitionToState(index, ToolBarState.MINIMIZED);
    }
  }

  private doRestore(index: number, backToPrevious?: boolean): void {
    const rs = this.runtimeStates[index];
    if (!this.isMinimized(index)) {
      return;
    }
    this.abortDragSession(index);
    this.activeToolBarIndex = index;

    if (backToPrevious === true && DockAreaUtils.isCorner(rs.dockArea)) {
      if (this.getToolBarCount() > getMaxDraggableToolBars()) {
        return; //??
      }

      const dir = this.getEffectiveDirection(index);
      const isH = dir === Axis.Horizontal;
      const edges = DockAreaUtils.getAdjacentEdgesForCorner(rs.dockArea, isH);
      let target = edges[0];
      if (this.isAreaOccupiedByOther(index, target) || this.isEdgeOccupiedByOther(index, target, dir)) {
        target = edges[1]; //如果原始位置已被占用，或整条边被占用，则直接放到另一条边上，不再考虑是否冲突
      }
      this.dockToArea(index, ToolBarState.FLOATING, target,
        DockAreaUtils.getDirectionFromDockArea(target, rs.direction));
      return;
    }

    //非backToPrevious，说明是API restore，不考虑重叠判断
    this.transitionToState(index, ToolBarState.FLOATING);
  }

  private doGetState(index: number): ToolBarState {
    if (!this.isIndexValid(index)) {
      return ToolBarState.FLOATING;
    }
    return this.runtimeStates[index].state;
  }

  private doGetDockArea(index: number): DockArea {
    if (!this.isIndexValid(index)) {
      return DockArea.BOTTOM;
    }
    return this.runtimeStates[index].dockArea; // QPY：许多的this.runtimeStates[index]这种写法，会不会数组越界？感觉直接传对象更好吧
  }

  private doGetDirection(index: number): Axis {
    if (!this.isIndexValid(index)) {
      return Axis.Horizontal;
    }
    return this.runtimeStates[index].direction;
  }

  private isDockCornerModeExpand(index: number): boolean {
    return this.toolbars[index].floatingConfigs?.cornerMode === DockCornerMode.EXPAND;
  }

  private snapToDropZone(index: number, snapRefX: number, snapRefY: number): void {
    const rs = this.runtimeStates[index];
    this.moveLayoutOrderByState(index);

    const dockAres = this.getDockAreas(index);
    const area =
      DockAreaUtils.getDockAreaFromPosition(this.containerWidth, this.containerHeight, snapRefX, snapRefY, dockAres);
    const willMinimize = DockAreaUtils.isCorner(area) && !this.isDockCornerModeExpand(index);
    const targetDir = DockAreaUtils.getDirectionFromDockArea(area, rs.direction);
    if (!DockAreaUtils.isDockAreaEnabled(area, dockAres) || this.isAreaOccupiedByOther(index, area) ||
      !willMinimize && this.isEdgeOccupiedByOther(index, area, targetDir)) {
      animateTo({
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
      this.dockToArea(index, ToolBarState.MINIMIZED, area, DockAreaUtils.getDirectionFromDockArea(area, rs.direction));
    } else {
      this.dockToArea(index, ToolBarState.FLOATING, area, DockAreaUtils.getDirectionFromDockArea(area, rs.direction));
    }
  }

  private dockToArea(index: number, state: ToolBarState, area: DockArea, direction?: Axis): void {
    const rs = this.runtimeStates[index];
    const fromBuoy = rs.state === ToolBarState.MINIMIZED || rs.dragVisualMinimized;
    if (fromBuoy && direction !== undefined) { //修复水平拖到垂直时，方向切换跳动的问题
      rs.direction = direction;
      this.bridges[index]?.setDirection?.(direction);
      // this.syncToolBarSizeForDirection(index, direction);
    }

    setTimeout(() => {
      animateTo({
        duration: AnimateUtils.getMoveSpringDuration(),
        tempo: (this.containerConfigs?.debugAnimationMode === true ? 0.05 : 1),
        curve: this.getBuoySpringCurve()
      }, () => {
        rs.dragVisualMinimized = false;
        this.updateToolBarState(index, state, area, direction);
      });
    }, 0);
  }

  //
  //
  //
  //
  //
  private getBuoyIconSize(index: number): number {
    const size = this.toolbars[index].floatingConfigs?.minimizeConfigs?.buoySize;
    const crossAxis = this.bridges[index]?.getEffectiveCrossAxisVp?.() ?? DEFAULT_BUOY_SIZE;
    const fallback = crossAxis > 0 ? crossAxis : DEFAULT_BUOY_SIZE;
    const maxSize = Math.max(36, crossAxis > 0 ? crossAxis : DEFAULT_BUOY_SIZE);
    const requested = size !== undefined ? CommonUtils.lengthMetricsToVp(size) : fallback;
    const value = Number.isFinite(requested) ? requested : fallback;
    return Math.max(36, Math.min(maxSize, value));
  }

  private getBuoyIconContentSize(index: number): number {
    const size = this.toolbars[index].floatingConfigs?.minimizeConfigs?.iconSize;
    if (size !== undefined) {
      const sizeVp = CommonUtils.lengthMetricsToVp(size);
      if (Number.isFinite(sizeVp) && sizeVp > 0) {
        return sizeVp;
      }
    }
    return DEFAULT_BUOY_ICON_SIZE;
  }

  //
  //
  //
  //
  //
  //
  private getBuoyDragScale(h: number): number {
    if (h <= 40) {
      return 1.35;
    }
    if (h <= 72) {
      return 1.35 - (h - 40) / 32 * 0.35;
    }
    return 72 / h;
  }

  //
  private getBuoyIconDescriptor(index: number): BuoyIconDescriptor | undefined {
    //
    const customIcon = this.toolbars[index].floatingConfigs?.minimizeConfigs?.icon;
    if (customIcon !== undefined) {
      if (customIcon instanceof SymbolGlyphModifier) {
        return { kind: 'symbolModifier', modifier: customIcon };
      }
      return { kind: 'resource', resource: customIcon as ResourceStr };
    }
    //
    const items = this.toolbars[index].toolBarList;
    //
    for (let i = 0; i < items.length; i++) {
      const it = items[i];
      if (it.state === ToolBarV2ItemState.ACTIVATE && it.icon) {
        const d = this.extractItemIconDescriptor(it);
        if (d) {
          return d;
        }
      }
    }
    //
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

  //
  private extractItemIconDescriptor(item: ToolBarV2Item): BuoyIconDescriptor | undefined { //我理解悬浮球相关的功能可以全部转到ToolBarV2中
    if (!item.icon) {
      return undefined;
    }
    if (item.icon instanceof ToolBarV2SymbolGlyph) {
      const sym = item.icon as ToolBarV2SymbolGlyph;
      //
      const mod = (item.state === ToolBarV2ItemState.ACTIVATE && sym.activated)
        ? sym.activated : sym.normal;
      return { kind: 'symbolModifier', modifier: mod };
    }
    const img = item.icon as ToolBarV2ItemImage;
    if (img.src) {
      return { kind: 'resource', resource: img.src };
    }
    return undefined;
  }

  //

  private getBuoyIcon(index: number): ResourceStr | undefined {
    const d = this.getBuoyIconDescriptor(index);
    if (d && d.kind === 'resource') {
      return d.resource;
    }
    return undefined;
  }

  //
  private getBuoySymbolModifier(index: number): SymbolGlyphModifier | undefined {
    const d = this.getBuoyIconDescriptor(index);
    if (d && d.kind === 'symbolModifier') {
      return d.modifier;
    }
    return undefined;
  }

  //
  //
  //
  private getBuoyIconColor(index: number): ResourceColor {
    const customIcon = this.toolbars[index].floatingConfigs?.minimizeConfigs?.icon;
    if (customIcon !== undefined) {
      return $r('sys.color.icon_primary');
    }
    const items = this.toolbars[index].toolBarList;
    //
    for (let i = 0; i < items.length; i++) {
      const it = items[i];
      if (it.state === ToolBarV2ItemState.ACTIVATE && it.icon) {
        return this.itemIconColorForBuoy(it, true);
      }
    }
    //
    for (let i = 0; i < items.length; i++) {
      const it = items[i];
      if (it.icon && it.state !== ToolBarV2ItemState.DISABLE) {
        return this.itemIconColorForBuoy(it, false);
      }
    }
    return $r('sys.color.icon_primary');
  }

  //
  private itemIconColorForBuoy(item: ToolBarV2Item, activated: boolean): ResourceColor {
    const icon = item.icon;
    if (icon instanceof ToolBarV2SymbolGlyph) {
      return activated ? $r('sys.color.icon_emphasize') : $r('sys.color.icon_primary');
    }
    const img = icon as ToolBarV2ItemImage;
    if (activated) {
      return img.activatedColor?.color ?? img.color?.color ?? $r('sys.color.icon_emphasize');
    }
    return img.color?.color ?? $r('sys.color.icon_primary');
  }

  private isSymbolResource(resource: ResourceStr | undefined): boolean {
    if (!resource || typeof resource === 'string') {
      return false;
    }
    return (resource as Resource).type === RESOURCE_TYPE_SYMBOL;
  }

  private isBuoyVisible(index: number): boolean { //用于控制悬浮球的显示
    return this.isMinimized(index) || this.runtimeStates[index].dragVisualMinimized;
  }

  @Computed
  get draggableConfigFingerprint(): string {
    let fingerprint = '';
    for (let i = 0; i < this.toolbars.length; i++) {
      fingerprint += `${i}:${this.toolbars[i].floatingConfigs?.draggable ?? 'und'};`;
    }
    return fingerprint;
  }

  @Monitor('draggableConfigFingerprint')
  onDraggableConfigChange(): void {
    setTimeout(() => {
      const count = this.getToolBarCount();
      for (let i = 0; i < count; i++) {
        this.syncBuoyBridgeState(i);
      }
    }, 0);
  }

  @Computed
  get minimizeConfigFingerprint(): string {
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
          const resource = icon as Resource;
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

  @Monitor('minimizeConfigFingerprint')
  onMinimizeConfigChange(): void {
    setTimeout(() => {
      this.syncAllToolBarLayouts();
    }, 0);
  }

  @Monitor('containerConfigs.dockOffset')
  onDockOffsetChange(): void {
    setTimeout(() => {
      this.syncAllToolBarLayouts(ToolBarLayoutChangeReason.DOCKOFFSET_CHANGE);
    }, 0);
  }

  @Monitor('containerConfigs.gutter')
  onGutterChange(): void {
    setTimeout(() => {
      this.syncAllToolBarLayouts(ToolBarLayoutChangeReason.GUTTER_CHANGE);
    }, 0);
  }

  //-----安全区相关
  @Monitor('containerConfigs.safeArea')
  onSafeAreaChange(): void {
    setTimeout(() => {
      const target = this.containerConfigs?.safeArea;
      if (!target) {
        return;
      }
      animateTo(
        { curve: curves.interpolatingSpring(0, 1, SAFE_AREA_SPRING_STIFFNESS, SAFE_AREA_SPRING_DAMPING) },
        () => {
          this.syncMirrorSafeArea(target);
        });
    }, 0);
  }

  private syncMirrorSafeArea(target: ToolBarSafeAreaOptions): void {
    this.mirrorSafeArea.top = target.top ?? ToolBarSafeAreaMode.NONE;
    this.mirrorSafeArea.right = target.right ?? ToolBarSafeAreaMode.NONE;
    this.mirrorSafeArea.bottom = target.bottom ?? ToolBarSafeAreaMode.NONE;
    this.mirrorSafeArea.left = target.left ?? ToolBarSafeAreaMode.NONE;
  }

  private getEdgeSafeAreaMode(edge: 'top' | 'bottom' | 'left' | 'right'): ToolBarSafeAreaMode {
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

  private getEdgeAvoidGap(edge: 'top' | 'bottom' | 'left' | 'right'): number {
    return this.getEdgeSafeAreaMode(edge) !== ToolBarSafeAreaMode.NONE ? SAFE_AREA_AVOID_GAP : 0;
  }

  private isHorizontalEdgeAvoid(index: number, area: DockArea): boolean {
    if (area === DockArea.TOP || area === DockArea.BOTTOM) {
      return true;
    }
    if (DockAreaUtils.isCorner(area)) {
      return this.getEffectiveDirection(index) === Axis.Horizontal;
    }
    return false;
  }

  private getToolBarPadding(): Padding | undefined {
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
    const pad: Record<string, number> = {};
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
    return pad as Padding;
  }

  private getToolbarPaddingForMode(mode: ToolBarSafeAreaMode): Padding {
    const full = this.getToolBarPadding();
    const fullRec: Record<string, number> = {};
    if (full) {
      const src = full as Record<string, number>;
      fullRec.top = src.top ?? 0;
      fullRec.bottom = src.bottom ?? 0;
      fullRec.left = src.left ?? 0;
      fullRec.right = src.right ?? 0;
    }
    const pad: Record<string, number> = {};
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
    return pad as Padding;
  }

  private getExpandSafeAreaTypes(): SafeAreaType[] {
    return this.getExpandSafeAreaEdges().length > 0
      ? [SafeAreaType.SYSTEM, SafeAreaType.CUTOUT, SafeAreaType.KEYBOARD] : [];
  }

  private getExpandSafeAreaEdges(): SafeAreaEdge[] {
    const edges: SafeAreaEdge[] = [];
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

  @Builder
  toolBarBuilder(index: number): void {
    Stack() {
      ToolBarBridgeProvider({
        toolBarList: this.toolbars[index].toolBarList,
        advancedToolBarModifier: this.toolbars[index].advancedToolBarModifier,
        bridge: this.bridges[index],
      })
    }
    .offset({
      x: this.runtimeStates[index].offsetX + this.runtimeStates[index].hiddenOffsetX,
      y: this.runtimeStates[index].offsetY + this.runtimeStates[index].hiddenOffsetY
    })
    .scale({
      x: this.runtimeStates[index].handXScale,
      y: this.runtimeStates[index].handYScale
    })
    .zIndex(this.getToolBarZIndex(index))
    .visibility(this.runtimeStates[index].displayVisibility)
    .hitTestBehavior(HitTestMode.Transparent)
    .opacity((this.containerWidth > 0 && this.containerHeight > 0 ? 1 : 0) * this.runtimeStates[index].hiddenOpacity)
    .onTouch((event: TouchEvent) => {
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
    })
  }

  build() {
    Stack() {
      Stack() {
        this.content()
      }
      .width('100%')
      .height('100%')
      .padding(this.getToolbarPaddingForMode(ToolBarSafeAreaMode.PADDING))
      .safeAreaPadding(this.getToolbarPaddingForMode(ToolBarSafeAreaMode.SAFEAREA_PADDING))
      .expandSafeArea(this.getExpandSafeAreaTypes(), this.getExpandSafeAreaEdges())

      ForEach(this.toolbars.slice(0, this.getToolBarCount()), (config: ToolBarConfigs, index: number) => {
        this.toolBarBuilder(index)
      }, (config: ToolBarConfigs, index: number) => `${index}_${this.getToolBarConfigKey(config)}`)

      if (this.containerConfigs?.debugMode) {
        ToolBarContainerDebugOverlay({
          containerWidth: this.containerWidth,
          containerHeight: this.containerHeight,
          containerConfigs: this.containerConfigs,
          toolbars: this.toolbars.slice(0, this.getToolBarCount()),
          runtimeStates: this.runtimeStates.slice(0, this.getToolBarCount()),
          bridges: this.bridges.slice(0, this.getToolBarCount())
        })
          .width('100%')
          .height('100%')
          .zIndex(3)
          .hitTestBehavior(HitTestMode.Transparent)
      }
    }
    .width('100%')
    .height('100%')
    .alignContent(Alignment.TopStart)
    .hitTestBehavior(HitTestMode.Transparent)
    .onTouch((event: TouchEvent) => {
      if (!this.isHandednessAdaptionEnabled()) {
        return;
      }
      this.handRecognizer.updateFromTouch(event.touches);
    })
    .onAreaChange((_oldValue, newValue) => {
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
    })
  }
}
