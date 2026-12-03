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

/**
 * ========================================
 * Image 高级视觉效果与变换综合示例
 * ========================================
 * 本示例演示 Image 组件的高级视觉效果、变换、滤镜及交互能力
 *
 * 涉及的Image API:
 * 1. 视觉效果: blur / shadow / brightness / contrast / saturation / grayscale / invert / sepia
 * 2. 颜色滤镜: colorFilter / fillColor
 * 3. 混合模式: blendMode
 * 4. 变换: rotate / scale / skew / translate / transform
 * 5. 裁剪与圆角: clip / borderRadius
 * 6. 透明度与可见性: opacity / visibility
 * 7. 加载控制: sourceSize / interpolate / objectFit / alt
 * 8. 事件回调: onComplete / onError
 * 9. 手势交互: onClick / draggable
 * 10. 动画: animateTo 过渡效果
 *
 * ========================================
 * 如何测试
 * ========================================
 * 1. 进入页面后观察默认视觉效果
 * 2. 通过滑块调节各项效果参数，实时观察变化
 * 3. 切换不同 ImageFit 模式对比显示差异
 * 4. 切换不同图片源测试加载行为
 * 5. 点击预设方案快速查看组合效果
 * 6. 在对比区域查看效果前后的差异
 *
 * 预期结果:
 * - 各效果参数实时生效，图片视觉变化明显
 * - 滑块拖动流畅，无闪烁
 * - 预设方案一键切换效果正确
 * - 对比区域清晰展示效果差异
 * ========================================
 */

interface EffectPreset {
  name: string;
  blur: number;
  brightness: number;
  contrast: number;
  saturation: number;
  grayscale: number;
  invert: number;
  sepia: number;
  rotate: number;
  scale: number;
  opacity: number;
  borderRadius: number;
}

interface ImageSourceItem {
  name: string;
  res: Resource;
}

interface FitModeItem {
  name: string;
  fit: ImageFit;
}

interface BlendModeItem {
  name: string;
  mode: BlendMode;
}

interface LogEntry {
  time: string;
  message: string;
  type: string;
}

interface GalleryItem {
  id: number;
  title: string;
  effect: string;
  color: string;
}

interface TransformConfig {
  rotateAngle: number;
  scaleX: number;
  scaleY: number;
  skewX: number;
  skewY: number;
  translateX: number;
  translateY: number;
}

interface FilterMatrix {
  label: string;
  matrix: number[];
}

@Entry
@Component
struct ImageExample126 {
  @State currentBlur: number = 0;
  @State currentBrightness: number = 1.0;
  @State currentContrast: number = 1.0;
  @State currentSaturation: number = 1.0;
  @State currentGrayscale: number = 0;
  @State currentInvert: number = 0;
  @State currentSepia: number = 0;
  @State currentRotate: number = 0;
  @State currentScale: number = 1.0;
  @State currentOpacity: number = 1.0;
  @State currentBorderRadius: number = 12;
  @State currentShadowRadius: number = 0;
  @State currentShadowColor: string = '#80000000';
  @State currentShadowOffsetX: number = 0;
  @State currentShadowOffsetY: number = 0;
  @State imageWidth: number = 200;
  @State imageHeight: number = 200;
  @State imageFit: ImageFit = ImageFit.Cover;
  @State imageSource: Resource = $r('app.media.startIcon');
  @State enableInterpolate: boolean = true;
  @State sourceWidth: number = 200;
  @State sourceHeight: number = 200;
  @State enableClip: boolean = true;
  @State enableShadow: boolean = false;
  @State selectedPreset: string = '原始';
  @State selectedBlendMode: BlendMode = BlendMode.SRC_OVER;
  @State selectedBlendModeName: string = 'SRC_OVER';
  @State enableColorFilter: boolean = false;
  @State enableFillColor: boolean = false;
  @State fillColorValue: string = '#80FF6347';
  @State showOriginal: boolean = true;
  @State loadStatus: string = '等待加载';
  @State loadTime: string = '-';
  @State imageInfo: string = '';
  @State startTime: number = 0;
  @State logEntries: LogEntry[] = [];
  @State enableAnimation: boolean = false;
  @State animationAngle: number = 0;
  @State animationScale: number = 1.0;
  @State galleryItems: GalleryItem[] = [];
  @State selectedGalleryIndex: number = 0;
  @State enableDrag: boolean = false;
  @State dragCount: number = 0;
  @State clickCount: number = 0;
  @State matchTextDirection: boolean = false;
  @State enableAutoResize: boolean = false;
  @State currentTransform: TransformConfig = {
    rotateAngle: 0,
    scaleX: 1.0,
    scaleY: 1.0,
    skewX: 0,
    skewY: 0,
    translateX: 0,
    translateY: 0,
  };
  @State selectedFilterMatrixIndex: number = 0;
  @State showAdvancedControls: boolean = false;
  @State showTransformControls: boolean = false;
  @State showGallerySection: boolean = false;
  @State showBlendModeSection: boolean = false;
  @State showLogSection: boolean = false;
  @State reloadKey: number = 0;

  private imageSources: ImageSourceItem[] = [
    { name: 'startIcon', res: $r('app.media.startIcon') },
    { name: 'icon', res: $r('app.media.icon') },
    { name: 'star', res: $r('app.media.star') },
    { name: 'svg', res: $r('app.media.svg') },
  ];

  private fitModes: FitModeItem[] = [
    { name: 'Cover', fit: ImageFit.Cover },
    { name: 'Contain', fit: ImageFit.Contain },
    { name: 'Fill', fit: ImageFit.Fill },
    { name: 'None', fit: ImageFit.None },
    { name: 'ScaleDown', fit: ImageFit.ScaleDown },
  ];

  private blendModes: BlendModeItem[] = [
    { name: 'SRC_OVER', mode: BlendMode.SRC_OVER },
    { name: 'SRC_IN', mode: BlendMode.SRC_IN },
    { name: 'SRC_OUT', mode: BlendMode.SRC_OUT },
    { name: 'DST_OVER', mode: BlendMode.DST_OVER },
    { name: 'DST_IN', mode: BlendMode.DST_IN },
    { name: 'DST_OUT', mode: BlendMode.DST_OUT },
    { name: 'SRC_ATOP', mode: BlendMode.SRC_ATOP },
    { name: 'DST_ATOP', mode: BlendMode.DST_ATOP },
    { name: 'XOR', mode: BlendMode.XOR },
    { name: 'CLEAR', mode: BlendMode.CLEAR },
  ];

  private presets: EffectPreset[] = [
    {
      name: '原始', blur: 0, brightness: 1.0, contrast: 1.0, saturation: 1.0,
      grayscale: 0, invert: 0, sepia: 0, rotate: 0, scale: 1.0, opacity: 1.0, borderRadius: 12,
    },
    {
      name: '模糊梦幻', blur: 8, brightness: 1.1, contrast: 0.95, saturation: 1.2,
      grayscale: 0, invert: 0, sepia: 0, rotate: 0, scale: 1.0, opacity: 0.9, borderRadius: 20,
    },
    {
      name: '复古照片', blur: 0, brightness: 0.9, contrast: 1.1, saturation: 0.6,
      grayscale: 0, invert: 0, sepia: 0.8, rotate: 0, scale: 1.0, opacity: 1.0, borderRadius: 8,
    },
    {
      name: '黑白经典', blur: 0, brightness: 1.0, contrast: 1.2, saturation: 0,
      grayscale: 1, invert: 0, sepia: 0, rotate: 0, scale: 1.0, opacity: 1.0, borderRadius: 0,
    },
    {
      name: '底片效果', blur: 0, brightness: 1.0, contrast: 1.0, saturation: 1.0,
      grayscale: 0, invert: 1, sepia: 0, rotate: 0, scale: 1.0, opacity: 1.0, borderRadius: 0,
    },
    {
      name: '高饱和', blur: 0, brightness: 1.05, contrast: 1.15, saturation: 2.0,
      grayscale: 0, invert: 0, sepia: 0, rotate: 0, scale: 1.0, opacity: 1.0, borderRadius: 15,
    },
    {
      name: '柔光朦胧', blur: 3, brightness: 1.15, contrast: 0.85, saturation: 0.9,
      grayscale: 0, invert: 0, sepia: 0.1, rotate: 0, scale: 1.0, opacity: 0.95, borderRadius: 25,
    },
    {
      name: '旋转动效', blur: 0, brightness: 1.0, contrast: 1.0, saturation: 1.0,
      grayscale: 0, invert: 0, sepia: 0, rotate: 15, scale: 1.1, opacity: 1.0, borderRadius: 50,
    },
    {
      name: '暗角聚焦', blur: 2, brightness: 0.8, contrast: 1.3, saturation: 1.1,
      grayscale: 0, invert: 0, sepia: 0, rotate: 0, scale: 1.05, opacity: 1.0, borderRadius: 30,
    },
    {
      name: '冷色调', blur: 0, brightness: 0.95, contrast: 1.05, saturation: 0.8,
      grayscale: 0, invert: 0, sepia: 0.3, rotate: 0, scale: 1.0, opacity: 1.0, borderRadius: 10,
    },
    {
      name: '暖色调', blur: 0, brightness: 1.05, contrast: 0.95, saturation: 1.3,
      grayscale: 0, invert: 0, sepia: 0.5, rotate: 0, scale: 1.0, opacity: 1.0, borderRadius: 10,
    },
    {
      name: '极简圆角', blur: 0, brightness: 1.0, contrast: 1.0, saturation: 1.0,
      grayscale: 0, invert: 0, sepia: 0, rotate: 0, scale: 1.0, opacity: 1.0, borderRadius: 100,
    },
  ];

  private filterMatrices: FilterMatrix[] = [
    {
      label: '无滤镜',
      matrix: [1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0],
    },
    {
      label: '暖色滤镜',
      matrix: [0.8, 0.2, 0, 0, 0.1, 0, 0.9, 0.1, 0, 0, 0, 0, 0.8, 0, 0, 0, 0, 0, 1, 0],
    },
    {
      label: '冷色滤镜',
      matrix: [0.8, 0, 0.2, 0, 0, 0.1, 0.8, 0.1, 0, 0.1, 0.2, 0.1, 0.8, 0, 0, 0, 0, 0, 1, 0],
    },
    {
      label: '高对比',
      matrix: [1.5, 0, 0, 0, -0.25, 0, 1.5, 0, 0, -0.25, 0, 0, 1.5, 0, -0.25, 0, 0, 0, 1, 0],
    },
    {
      label: '复古棕',
      matrix: [0.393, 0.769, 0.189, 0, 0, 0.349, 0.686, 0.168, 0, 0, 0.272, 0.534, 0.131, 0, 0, 0, 0, 0, 1, 0],
    },
    {
      label: '青色调',
      matrix: [0.5, 0.3, 0.2, 0, 0, 0.3, 0.8, 0.1, 0, 0.05, 0.2, 0.3, 0.5, 0, 0.1, 0, 0, 0, 1, 0],
    },
    {
      label: '紫色调',
      matrix: [0.6, 0.3, 0.1, 0, 0.05, 0.2, 0.5, 0.3, 0, 0.1, 0.3, 0.2, 0.6, 0, 0.05, 0, 0, 0, 1, 0],
    },
    {
      label: '去色增亮',
      matrix: [1.2, 0, 0, 0, 0.1, 0, 1.2, 0, 0, 0.1, 0, 0, 1.2, 0, 0.1, 0, 0, 0, 1, 0],
    },
  ];

  private galleryColors: string[] = [
    '#FF6B6B', '#4ECDC4', '#45B7D1', '#FFA07A', '#98D8C8',
    '#F7DC6F', '#BB8FCE', '#85C1E9', '#82E0AA', '#F8B739',
  ];

  private galleryEffects: string[] = [
    '模糊', '亮度', '对比度', '饱和度', '灰度',
    '反色', '棕褐', '旋转', '缩放', '透明',
  ];

  aboutToAppear(): void {
    this.initGalleryItems();
    this.addLog('页面初始化', 'info');
  }

  private initGalleryItems(): void {
    this.galleryItems = [];
    for (let i = 0; i < 10; i++) {
      this.galleryItems.push({
        id: i,
        title: '效果 ' + (i + 1),
        effect: this.galleryEffects[i % this.galleryEffects.length],
        color: this.galleryColors[i % this.galleryColors.length],
      });
    }
  }

  private addLog(message: string, type: string): void {
    const now = new Date();
    const time = now.getHours() + ':' + now.getMinutes() + ':' + now.getSeconds();
    this.logEntries.unshift({ time, message, type });
    if (this.logEntries.length > 20) {
      this.logEntries.pop();
    }
  }

  private applyPreset(preset: EffectPreset): void {
    this.currentBlur = preset.blur;
    this.currentBrightness = preset.brightness;
    this.currentContrast = preset.contrast;
    this.currentSaturation = preset.saturation;
    this.currentGrayscale = preset.grayscale;
    this.currentInvert = preset.invert;
    this.currentSepia = preset.sepia;
    this.currentRotate = preset.rotate;
    this.currentScale = preset.scale;
    this.currentOpacity = preset.opacity;
    this.currentBorderRadius = preset.borderRadius;
    this.selectedPreset = preset.name;
    this.addLog('应用预设: ' + preset.name, 'preset');
  }

  private resetAllEffects(): void {
    this.currentBlur = 0;
    this.currentBrightness = 1.0;
    this.currentContrast = 1.0;
    this.currentSaturation = 1.0;
    this.currentGrayscale = 0;
    this.currentInvert = 0;
    this.currentSepia = 0;
    this.currentRotate = 0;
    this.currentScale = 1.0;
    this.currentOpacity = 1.0;
    this.currentBorderRadius = 12;
    this.currentShadowRadius = 0;
    this.currentShadowOffsetX = 0;
    this.currentShadowOffsetY = 0;
    this.enableShadow = false;
    this.enableColorFilter = false;
    this.enableFillColor = false;
    this.selectedPreset = '原始';
    this.selectedFilterMatrixIndex = 0;
    this.currentTransform = {
      rotateAngle: 0, scaleX: 1.0, scaleY: 1.0,
      skewX: 0, skewY: 0, translateX: 0, translateY: 0,
    };
    this.addLog('重置所有效果', 'reset');
  }

  private triggerReload(): void {
    this.loadStatus = '等待加载';
    this.startTime = Date.now();
    this.reloadKey++;
    this.addLog('触发重新加载 (key=' + this.reloadKey + ')', 'reload');
  }

  private toggleAnimation(): void {
    this.enableAnimation = !this.enableAnimation;
    if (this.enableAnimation) {
      this.addLog('动画开启', 'animation');
      this.runAnimation();
    } else {
      this.addLog('动画关闭', 'animation');
      this.animationAngle = 0;
      this.animationScale = 1.0;
    }
  }

  private runAnimation(): void {
    if (!this.enableAnimation) {
      return;
    }
    animateTo({ duration: 2000, curve: Curve.EaseInOut, iterations: -1 }, () => {
      this.animationAngle = 360;
      this.animationScale = 1.3;
    });
  }

  build() {
    Scroll() {
      Column({ space: 16 }) {
        Text('Image 高级视觉效果综合示例')
          .fontSize(24)
          .fontWeight(FontWeight.Bold)
          .fontColor(Color.Black)
          .margin({ top: 20, bottom: 6 })

        Text('ImageExample126 · 滤镜 / 变换 / 混合模式 / 交互')
          .fontSize(12)
          .fontColor(Color.Gray)
          .margin({ bottom: 8 })

        this.BuildPreviewSection()

        Divider().strokeWidth(2).color('#E0E0E0')

        this.BuildEffectControlsSection()

        Divider().strokeWidth(2).color('#E0E0E0')

        this.BuildPresetGallerySection()

        Divider().strokeWidth(2).color('#E0E0E0')

        this.BuildImageSourceSection()

        Divider().strokeWidth(2).color('#E0E0E0')

        this.BuildFitModeSection()

        Divider().strokeWidth(2).color('#E0E0E0')

        this.BuildTransformSection()

        Divider().strokeWidth(2).color('#E0E0E0')

        this.BuildAdvancedToggleSection()

        if (this.showAdvancedControls) {
          this.BuildAdvancedControlsSection()
          Divider().strokeWidth(2).color('#E0E0E0')
        }

        if (this.showBlendModeSection) {
          this.BuildBlendModeSection()
          Divider().strokeWidth(2).color('#E0E0E0')
        }

        if (this.showGallerySection) {
          this.BuildGallerySection()
          Divider().strokeWidth(2).color('#E0E0E0')
        }

        if (this.showLogSection) {
          this.BuildLogSection()
          Divider().strokeWidth(2).color('#E0E0E0')
        }

        this.BuildActionButtonsSection()

        this.BuildComparisonSection()

        Text('提示: 组合多种效果可以创建丰富的视觉风格')
          .fontSize(12)
          .fontColor(Color.Blue)
          .margin({ top: 10, bottom: 20 })
      }
      .width('100%')
      .padding({ left: 16, right: 16 })
    }
    .width('100%')
    .height('100%')
    .backgroundColor('#F5F5F5')
  }

  @Builder
  BuildPreviewSection(): void {
    Column({ space: 14 }) {
      Text('效果预览 - ' + this.selectedPreset)
        .fontSize(18)
        .fontWeight(FontWeight.Medium)
        .fontColor(Color.Black)
        .width('100%')

      Stack({ alignContent: Alignment.Center }) {
        Column() {
          Image(this.imageSource)
            .key('preview_' + this.reloadKey)
            .width(this.imageWidth)
            .height(this.imageHeight)
            .objectFit(this.imageFit)
            .borderRadius(this.enableClip ? this.currentBorderRadius : 0)
            .blur(this.currentBlur)
            .brightness(this.currentBrightness)
            .contrast(this.currentContrast)
            .saturate(this.currentSaturation)
            .grayscale(this.currentGrayscale)
            .invert(this.currentInvert)
            .sepia(this.currentSepia)
            .rotate({
              angle: this.enableAnimation ? this.animationAngle : this.currentRotate,
              centerX: '50%',
              centerY: '50%',
            })
            .scale({
              x: this.enableAnimation ? this.animationScale : this.currentScale,
              y: this.enableAnimation ? this.animationScale : this.currentScale,
            })
            .opacity(this.currentOpacity)
            .interpolate(this.enableInterpolate)
            .sourceSize({ width: this.sourceWidth, height: this.sourceHeight })
            .matchTextDirection(this.matchTextDirection)
            .autoResize(this.enableAutoResize)
            .alt($r('app.media.icon'))
            .onComplete((event) => {
              const elapsed = Date.now() - this.startTime;
              this.loadTime = elapsed + 'ms';
              this.loadStatus = '加载成功';
              if (event && event.width !== undefined) {
                this.imageInfo = '解码: ' + event.width + 'x' + event.height;
              }
              this.addLog('图片加载完成 ' + this.imageInfo, 'success');
            })
            .onError(() => {
              this.loadStatus = '加载失败';
              this.loadTime = '-';
              this.addLog('图片加载失败', 'error');
            })
            .draggable(this.enableDrag)
            .onClick(() => {
              this.clickCount++;
              this.addLog('点击图片 #' + this.clickCount, 'click');
            })

          if (this.enableShadow) {
            Image(this.imageSource)
              .width(this.imageWidth)
              .height(this.imageHeight)
              .objectFit(this.imageFit)
              .borderRadius(this.enableClip ? this.currentBorderRadius : 0)
              .shadow({
                radius: this.currentShadowRadius,
                color: this.currentShadowColor,
                offsetX: this.currentShadowOffsetX,
                offsetY: this.currentShadowOffsetY,
              })
              .opacity(0)
              .position({ x: 0, y: 0 })
          }
        }
        .width(this.imageWidth + 40)
        .height(this.imageHeight + 40)
        .justifyContent(FlexAlign.Center)
        .alignItems(HorizontalAlign.Center)
      }
      .width('100%')
      .height(this.imageHeight + 80)
      .backgroundColor('#FAFAFA')
      .borderRadius(16)
      .border({ width: 1, color: '#E8E8E8' })
      .shadow(this.enableShadow ? {
        radius: this.currentShadowRadius,
        color: this.currentShadowColor,
        offsetX: this.currentShadowOffsetX,
        offsetY: this.currentShadowOffsetY,
      } : { radius: 0, color: Color.Transparent })

      if (this.enableFillColor) {
        Text('fillColor 已启用: ' + this.fillColorValue)
          .fontSize(11)
          .fontColor('#FF6347')
          .margin({ top: 4 })
      }

      if (this.enableColorFilter) {
        Text('colorFilter 矩阵: ' + this.filterMatrices[this.selectedFilterMatrixIndex].label)
          .fontSize(11)
          .fontColor('#007DFF')
          .margin({ top: 4 })
      }

      Row({ space: 20 }) {
        Column({ space: 3 }) {
          Text('状态')
            .fontSize(10)
            .fontColor(Color.Gray)
          Text(this.loadStatus)
            .fontSize(12)
            .fontColor(this.loadStatus === '加载成功' ? Color.Green : (this.loadStatus === '加载失败' ? Color.Red : Color.Gray))
        }

        Column({ space: 3 }) {
          Text('耗时')
            .fontSize(10)
            .fontColor(Color.Gray)
          Text(this.loadTime)
            .fontSize(12)
            .fontColor(Color.Gray)
        }

        Column({ space: 3 }) {
          Text('尺寸')
            .fontSize(10)
            .fontColor(Color.Gray)
          Text(this.imageWidth + 'x' + this.imageHeight)
            .fontSize(12)
            .fontColor(Color.Gray)
        }

        Column({ space: 3 }) {
          Text('信息')
            .fontSize(10)
            .fontColor(Color.Gray)
          Text(this.imageInfo)
            .fontSize(12)
            .fontColor(Color.Blue)
        }
      }
      .width('100%')
      .justifyContent(FlexAlign.SpaceEvenly)
      .padding({ top: 8, bottom: 4 })
    }
    .width('100%')
    .padding(16)
    .backgroundColor('#FFFFFF')
    .borderRadius(16)
  }

  @Builder
  BuildEffectControlsSection(): void {
    Column({ space: 14 }) {
      Text('效果参数控制')
        .fontSize(18)
        .fontWeight(FontWeight.Medium)
        .fontColor(Color.Black)
        .width('100%')

      this.EffectSliderItem('模糊 blur', this.currentBlur, 0, 20, 1, 'px', (v: number) => {
        this.currentBlur = v;
      })

      this.EffectSliderItem('亮度 brightness', this.currentBrightness, 0, 2, 0.05, '', (v: number) => {
        this.currentBrightness = v;
      })

      this.EffectSliderItem('对比度 contrast', this.currentContrast, 0, 2, 0.05, '', (v: number) => {
        this.currentContrast = v;
      })

      this.EffectSliderItem('饱和度 saturate', this.currentSaturation, 0, 3, 0.05, '', (v: number) => {
        this.currentSaturation = v;
      })

      this.EffectSliderItem('灰度 grayscale', this.currentGrayscale, 0, 1, 0.05, '', (v: number) => {
        this.currentGrayscale = v;
      })

      this.EffectSliderItem('反色 invert', this.currentInvert, 0, 1, 0.05, '', (v: number) => {
        this.currentInvert = v;
      })

      this.EffectSliderItem('棕褐 sepia', this.currentSepia, 0, 1, 0.05, '', (v: number) => {
        this.currentSepia = v;
      })

      this.EffectSliderItem('旋转 rotate', this.currentRotate, 0, 360, 5, '°', (v: number) => {
        this.currentRotate = v;
      })

      this.EffectSliderItem('缩放 scale', this.currentScale, 0.5, 2, 0.05, '', (v: number) => {
        this.currentScale = v;
      })

      this.EffectSliderItem('透明度 opacity', this.currentOpacity, 0, 1, 0.05, '', (v: number) => {
        this.currentOpacity = v;
      })

      this.EffectSliderItem('圆角 borderRadius', this.currentBorderRadius, 0, 100, 2, 'px', (v: number) => {
        this.currentBorderRadius = v;
      })
    }
    .width('100%')
    .padding(16)
    .backgroundColor('#FFF8DC')
    .borderRadius(16)
  }

  @Builder
  EffectSliderItem(label: string, value: number, min: number, max: number, step: number, unit: string,
    onChange: (v: number) => void): void {
    Column({ space: 6 }) {
      Row() {
        Text(label)
          .fontSize(13)
          .fontColor(Color.Black)
          .layoutWeight(1)
        Text(value.toFixed(2) + unit)
          .fontSize(12)
          .fontColor(Color.Blue)
          .width(70)
          .textAlign(TextAlign.End)
      }
      .width('100%')

      Slider({ value: value, min: min, max: max, step: step })
        .width('100%')
        .trackColor('#E0E0E0')
        .selectedColor('#007DFF')
        .onChange((v: number) => {
          onChange(v);
        })
    }
    .width('100%')
  }

  @Builder
  BuildPresetGallerySection(): void {
    Column({ space: 14 }) {
      Text('预设效果方案')
        .fontSize(18)
        .fontWeight(FontWeight.Medium)
        .fontColor(Color.Black)
        .width('100%')

      Text('点击方案名称一键应用组合效果')
        .fontSize(11)
        .fontColor(Color.Gray)

      Grid() {
        ForEach(this.presets, (preset: EffectPreset) => {
          GridItem() {
            Column({ space: 4 }) {
              Text(preset.name)
                .fontSize(13)
                .fontWeight(FontWeight.Medium)
                .fontColor(this.selectedPreset === preset.name ? Color.White : Color.Black)

              Row({ space: 4 }) {
                Text('blur:' + preset.blur)
                  .fontSize(8)
                  .fontColor(this.selectedPreset === preset.name ? '#DDDDDD' : Color.Gray)
                Text('rot:' + preset.rotate)
                  .fontSize(8)
                  .fontColor(this.selectedPreset === preset.name ? '#DDDDDD' : Color.Gray)
              }
            }
            .width('100%')
            .height(60)
            .justifyContent(FlexAlign.Center)
            .backgroundColor(this.selectedPreset === preset.name ? '#007DFF' : '#F0F0F0')
            .borderRadius(10)
            .onClick(() => {
              this.applyPreset(preset);
            })
          }
        })
      }
      .columnsTemplate('1fr 1fr 1fr 1fr')
      .rowsGap(10)
      .columnsGap(10)
      .width('100%')
    }
    .width('100%')
    .padding(16)
    .backgroundColor('#F0FFF0')
    .borderRadius(16)
  }

  @Builder
  BuildImageSourceSection(): void {
    Column({ space: 14 }) {
      Text('图片源与尺寸')
        .fontSize(18)
        .fontWeight(FontWeight.Medium)
        .fontColor(Color.Black)
        .width('100%')

      Text('切换图片源')
        .fontSize(13)
        .fontColor(Color.Gray)

      Row({ space: 8 }) {
        ForEach(this.imageSources, (item: ImageSourceItem) => {
          Button(item.name)
            .fontSize(11)
            .height(32)
            .backgroundColor(this.imageSource === item.res ? '#007DFF' : '#E0E0E0')
            .fontColor(this.imageSource === item.res ? Color.White : Color.Black)
            .layoutWeight(1)
            .onClick(() => {
              this.imageSource = item.res;
              this.addLog('切换图片源: ' + item.name, 'source');
              this.triggerReload();
            })
        })
      }
      .width('100%')

      this.EffectSliderItem('显示宽度', this.imageWidth, 50, 350, 10, 'px', (v: number) => {
        this.imageWidth = v;
      })

      this.EffectSliderItem('显示高度', this.imageHeight, 50, 350, 10, 'px', (v: number) => {
        this.imageHeight = v;
      })

      this.EffectSliderItem('解码宽度 sourceSize', this.sourceWidth, 16, 800, 8, 'px', (v: number) => {
        this.sourceWidth = v;
      })

      this.EffectSliderItem('解码高度 sourceSize', this.sourceHeight, 16, 800, 8, 'px', (v: number) => {
        this.sourceHeight = v;
      })

      Row({ space: 12 }) {
        Button(this.enableInterpolate ? '插值: 开' : '插值: 关')
          .fontSize(12)
          .backgroundColor(this.enableInterpolate ? Color.Green : Color.Gray)
          .onClick(() => {
            this.enableInterpolate = !this.enableInterpolate;
            this.addLog('插值切换: ' + this.enableInterpolate, 'toggle');
          })

        Button(this.enableClip ? '裁剪: 开' : '裁剪: 关')
          .fontSize(12)
          .backgroundColor(this.enableClip ? Color.Green : Color.Gray)
          .onClick(() => {
            this.enableClip = !this.enableClip;
            this.addLog('裁剪切换: ' + this.enableClip, 'toggle');
          })

        Button(this.matchTextDirection ? '方向匹配: 开' : '方向匹配: 关')
          .fontSize(11)
          .backgroundColor(this.matchTextDirection ? Color.Green : Color.Gray)
          .onClick(() => {
            this.matchTextDirection = !this.matchTextDirection;
            this.addLog('方向匹配: ' + this.matchTextDirection, 'toggle');
          })

        Button(this.enableAutoResize ? '自动调整: 开' : '自动调整: 关')
          .fontSize(11)
          .backgroundColor(this.enableAutoResize ? Color.Green : Color.Gray)
          .onClick(() => {
            this.enableAutoResize = !this.enableAutoResize;
            this.addLog('自动调整: ' + this.enableAutoResize, 'toggle');
          })
      }
      .width('100%')
      .justifyContent(FlexAlign.Center)
    }
    .width('100%')
    .padding(16)
    .backgroundColor('#E6F7FF')
    .borderRadius(16)
  }

  @Builder
  BuildFitModeSection(): void {
    Column({ space: 14 }) {
      Text('ImageFit 模式对比')
        .fontSize(18)
        .fontWeight(FontWeight.Medium)
        .fontColor(Color.Black)
        .width('100%')

      Row({ space: 8 }) {
        ForEach(this.fitModes, (item: FitModeItem) => {
          Button(item.name)
            .fontSize(10)
            .height(30)
            .backgroundColor(this.imageFit === item.fit ? '#007DFF' : '#E0E0E0')
            .fontColor(this.imageFit === item.fit ? Color.White : Color.Black)
            .layoutWeight(1)
            .onClick(() => {
              this.imageFit = item.fit;
              this.addLog('ImageFit: ' + item.name, 'fit');
            })
        })
      }
      .width('100%')

      Text('当前模式: ' + this.fitModes.find(f => f.fit === this.imageFit)?.name)
        .fontSize(12)
        .fontColor(Color.Blue)

      Row({ space: 8 }) {
        ForEach(this.fitModes, (item: FitModeItem) => {
          Column({ space: 4 }) {
            Stack() {
              Image(this.imageSource)
                .width(70)
                .height(70)
                .objectFit(item.fit)
                .borderRadius(6)
                .backgroundColor('#F0F0F0')
            }
            .width(74)
            .height(74)
            .backgroundColor('#EEEEEE')
            .borderRadius(8)
            .border({
              width: this.imageFit === item.fit ? 2 : 1,
              color: this.imageFit === item.fit ? '#007DFF' : '#D0D0D0',
            })

            Text(item.name)
              .fontSize(9)
              .fontColor(this.imageFit === item.fit ? '#007DFF' : Color.Gray)
          }
          .layoutWeight(1)
          .alignItems(HorizontalAlign.Center)
        })
      }
      .width('100%')
    }
    .width('100%')
    .padding(16)
    .backgroundColor('#FFE4E1')
    .borderRadius(16)
  }

  @Builder
  BuildTransformSection(): void {
    Column({ space: 14 }) {
      Text('变换控制 (Transform)')
        .fontSize(18)
        .fontWeight(FontWeight.Medium)
        .fontColor(Color.Black)
        .width('100%')

      this.EffectSliderItem('旋转角度', this.currentTransform.rotateAngle, 0, 360, 5, '°', (v: number) => {
        this.currentTransform.rotateAngle = v;
      })

      this.EffectSliderItem('X轴缩放', this.currentTransform.scaleX, 0.3, 2, 0.05, '', (v: number) => {
        this.currentTransform.scaleX = v;
      })

      this.EffectSliderItem('Y轴缩放', this.currentTransform.scaleY, 0.3, 2, 0.05, '', (v: number) => {
        this.currentTransform.scaleY = v;
      })

      this.EffectSliderItem('X轴倾斜', this.currentTransform.skewX, -1, 1, 0.05, '', (v: number) => {
        this.currentTransform.skewX = v;
      })

      this.EffectSliderItem('Y轴倾斜', this.currentTransform.skewY, -1, 1, 0.05, '', (v: number) => {
        this.currentTransform.skewY = v;
      })

      this.EffectSliderItem('X轴位移', this.currentTransform.translateX, -100, 100, 5, 'px', (v: number) => {
        this.currentTransform.translateX = v;
      })

      this.EffectSliderItem('Y轴位移', this.currentTransform.translateY, -100, 100, 5, 'px', (v: number) => {
        this.currentTransform.translateY = v;
      })

      Stack({ alignContent: Alignment.Center }) {
        Image(this.imageSource)
          .width(120)
          .height(120)
          .objectFit(ImageFit.Cover)
          .borderRadius(8)
          .rotate({ angle: this.currentTransform.rotateAngle, centerX: '50%', centerY: '50%' })
          .scale({ x: this.currentTransform.scaleX, y: this.currentTransform.scaleY })
          .skew({ x: this.currentTransform.skewX, y: this.currentTransform.skewY })
          .translate({ x: this.currentTransform.translateX, y: this.currentTransform.translateY })
      }
      .width('100%')
      .height(180)
      .backgroundColor('#F8F8F8')
      .borderRadius(12)
      .border({ width: 1, color: '#E0E0E0' })
    }
    .width('100%')
    .padding(16)
    .backgroundColor('#F5F0FF')
    .borderRadius(16)
  }

  @Builder
  BuildAdvancedToggleSection(): void {
    Column({ space: 12 }) {
      Text('高级功能面板')
        .fontSize(18)
        .fontWeight(FontWeight.Medium)
        .fontColor(Color.Black)
        .width('100%')

      Row({ space: 8 }) {
        Button(this.showAdvancedControls ? '隐藏高级控制' : '显示高级控制')
          .fontSize(12)
          .backgroundColor(this.showAdvancedControls ? '#FF6347' : '#007DFF')
          .fontColor(Color.White)
          .layoutWeight(1)
          .onClick(() => {
            this.showAdvancedControls = !this.showAdvancedControls;
          })

        Button(this.showBlendModeSection ? '隐藏混合模式' : '显示混合模式')
          .fontSize(12)
          .backgroundColor(this.showBlendModeSection ? '#FF6347' : '#007DFF')
          .fontColor(Color.White)
          .layoutWeight(1)
          .onClick(() => {
            this.showBlendModeSection = !this.showBlendModeSection;
          })

        Button(this.showGallerySection ? '隐藏画廊' : '显示画廊')
          .fontSize(12)
          .backgroundColor(this.showGallerySection ? '#FF6347' : '#007DFF')
          .fontColor(Color.White)
          .layoutWeight(1)
          .onClick(() => {
            this.showGallerySection = !this.showGallerySection;
          })

        Button(this.showLogSection ? '隐藏日志' : '显示日志')
          .fontSize(12)
          .backgroundColor(this.showLogSection ? '#FF6347' : '#007DFF')
          .fontColor(Color.White)
          .layoutWeight(1)
          .onClick(() => {
            this.showLogSection = !this.showLogSection;
          })
      }
      .width('100%')
    }
    .width('100%')
    .padding(16)
    .backgroundColor('#FFF0F5')
    .borderRadius(16)
  }

  @Builder
  BuildAdvancedControlsSection(): void {
    Column({ space: 14 }) {
      Text('高级效果控制')
        .fontSize(18)
        .fontWeight(FontWeight.Medium)
        .fontColor(Color.Black)
        .width('100%')

      Column({ space: 10 }) {
        Text('阴影 Shadow')
          .fontSize(14)
          .fontWeight(FontWeight.Medium)
          .fontColor(Color.Black)

        Row({ space: 12 }) {
          Button(this.enableShadow ? '阴影: 开' : '阴影: 关')
            .fontSize(12)
            .backgroundColor(this.enableShadow ? Color.Green : Color.Gray)
            .onClick(() => {
              this.enableShadow = !this.enableShadow;
              this.addLog('阴影: ' + this.enableShadow, 'toggle');
            })
        }

        if (this.enableShadow) {
          this.EffectSliderItem('阴影半径', this.currentShadowRadius, 0, 50, 1, 'px', (v: number) => {
            this.currentShadowRadius = v;
          })

          this.EffectSliderItem('阴影X偏移', this.currentShadowOffsetX, -30, 30, 1, 'px', (v: number) => {
            this.currentShadowOffsetX = v;
          })

          this.EffectSliderItem('阴影Y偏移', this.currentShadowOffsetY, -30, 30, 1, 'px', (v: number) => {
            this.currentShadowOffsetY = v;
          })
        }
      }
      .width('100%')
      .padding(12)
      .backgroundColor('#F8F8FF')
      .borderRadius(10)

      Column({ space: 10 }) {
        Text('颜色滤镜 ColorFilter')
          .fontSize(14)
          .fontWeight(FontWeight.Medium)
          .fontColor(Color.Black)

        Row({ space: 12 }) {
          Button(this.enableColorFilter ? '滤镜: 开' : '滤镜: 关')
            .fontSize(12)
            .backgroundColor(this.enableColorFilter ? Color.Green : Color.Gray)
            .onClick(() => {
              this.enableColorFilter = !this.enableColorFilter;
              this.addLog('颜色滤镜: ' + this.enableColorFilter, 'toggle');
            })
        }

        if (this.enableColorFilter) {
          Text('选择滤镜矩阵')
            .fontSize(12)
            .fontColor(Color.Gray)

          Grid() {
            ForEach(this.filterMatrices, (item: FilterMatrix, index: number) => {
              GridItem() {
                Column({ space: 3 }) {
                  Text(item.label)
                    .fontSize(11)
                    .fontColor(this.selectedFilterMatrixIndex === index ? Color.White : Color.Black)
                }
                .width('100%')
                .height(40)
                .justifyContent(FlexAlign.Center)
                .backgroundColor(this.selectedFilterMatrixIndex === index ? '#007DFF' : '#F0F0F0')
                .borderRadius(8)
                .onClick(() => {
                  this.selectedFilterMatrixIndex = index;
                  this.addLog('滤镜矩阵: ' + item.label, 'filter');
                })
              }
            })
          }
          .columnsTemplate('1fr 1fr 1fr 1fr')
          .rowsGap(8)
          .columnsGap(8)
          .width('100%')

          Stack({ alignContent: Alignment.Center }) {
            Image(this.imageSource)
              .width(120)
              .height(120)
              .objectFit(ImageFit.Cover)
              .borderRadius(8)
              .colorFilter(this.filterMatrices[this.selectedFilterMatrixIndex].matrix)
          }
          .width('100%')
          .height(140)
          .backgroundColor('#F0F0F0')
          .borderRadius(10)
        }
      }
      .width('100%')
      .padding(12)
      .backgroundColor('#F0FFF0')
      .borderRadius(10)

      Column({ space: 10 }) {
        Text('填充颜色 FillColor')
          .fontSize(14)
          .fontWeight(FontWeight.Medium)
          .fontColor(Color.Black)

        Row({ space: 12 }) {
          Button(this.enableFillColor ? '填充: 开' : '填充: 关')
            .fontSize(12)
            .backgroundColor(this.enableFillColor ? Color.Green : Color.Gray)
            .onClick(() => {
              this.enableFillColor = !this.enableFillColor;
              this.addLog('填充颜色: ' + this.enableFillColor, 'toggle');
            })
        }

        if (this.enableFillColor) {
          Row({ space: 8 }) {
            ForEach(['#80FF6347', '#804ECDC4', '#8045B7D1', '#80F7DC6F', '#80BB8FCE', '#8098D8C8'], (color: string) => {
              Button(color)
                .fontSize(8)
                .height(28)
                .backgroundColor(color)
                .fontColor(Color.Black)
                .layoutWeight(1)
                .onClick(() => {
                  this.fillColorValue = color;
                  this.addLog('填充色: ' + color, 'color');
                })
            })
          }
          .width('100%')

          Stack({ alignContent: Alignment.Center }) {
            Image(this.imageSource)
              .width(120)
              .height(120)
              .objectFit(ImageFit.Cover)
              .borderRadius(8)
              .fillColor(this.fillColorValue)
          }
          .width('100%')
          .height(140)
          .backgroundColor('#F0F0F0')
          .borderRadius(10)
        }
      }
      .width('100%')
      .padding(12)
      .backgroundColor('#FFF8DC')
      .borderRadius(10)

      Column({ space: 10 }) {
        Text('动画与交互')
          .fontSize(14)
          .fontWeight(FontWeight.Medium)
          .fontColor(Color.Black)

        Row({ space: 12 }) {
          Button(this.enableAnimation ? '停止动画' : '启动动画')
            .fontSize(12)
            .backgroundColor(this.enableAnimation ? '#FF6347' : '#007DFF')
            .fontColor(Color.White)
            .onClick(() => {
              this.toggleAnimation();
            })

          Button(this.enableDrag ? '拖拽: 开' : '拖拽: 关')
            .fontSize(12)
            .backgroundColor(this.enableDrag ? Color.Green : Color.Gray)
            .onClick(() => {
              this.enableDrag = !this.enableDrag;
              this.addLog('拖拽: ' + this.enableDrag, 'toggle');
            })
        }
      }
      .width('100%')
      .padding(12)
      .backgroundColor('#E6F7FF')
      .borderRadius(10)
    }
    .width('100%')
    .padding(16)
    .backgroundColor('#FFFFFF')
    .borderRadius(16)
  }

  @Builder
  BuildBlendModeSection(): void {
    Column({ space: 14 }) {
      Text('混合模式 BlendMode')
        .fontSize(18)
        .fontWeight(FontWeight.Medium)
        .fontColor(Color.Black)
        .width('100%')

      Text('选择混合模式查看图片与背景色的混合效果')
        .fontSize(11)
        .fontColor(Color.Gray)

      Grid() {
        ForEach(this.blendModes, (item: BlendModeItem) => {
          GridItem() {
            Column({ space: 3 }) {
              Text(item.name)
                .fontSize(10)
                .fontColor(this.selectedBlendMode === item.mode ? Color.White : Color.Black)
            }
            .width('100%')
            .height(44)
            .justifyContent(FlexAlign.Center)
            .backgroundColor(this.selectedBlendMode === item.mode ? '#007DFF' : '#F0F0F0')
            .borderRadius(8)
            .onClick(() => {
              this.selectedBlendMode = item.mode;
              this.selectedBlendModeName = item.name;
              this.addLog('混合模式: ' + item.name, 'blend');
            })
          }
        })
      }
      .columnsTemplate('1fr 1fr 1fr 1fr 1fr')
      .rowsGap(8)
      .columnsGap(8)
      .width('100%')

      Text('当前混合模式: ' + this.selectedBlendModeName)
        .fontSize(12)
        .fontColor(Color.Blue)

      Stack({ alignContent: Alignment.Center }) {
        Column() {
          Image(this.imageSource)
            .width(140)
            .height(140)
            .objectFit(ImageFit.Cover)
            .borderRadius(8)
            .blendMode(this.selectedBlendMode)
        }
        .width(160)
        .height(160)
        .backgroundColor('#FFD700')
        .borderRadius(12)
        .justifyContent(FlexAlign.Center)
        .alignItems(HorizontalAlign.Center)
      }
      .width('100%')
      .height(180)
      .backgroundColor('#F8F8F8')
      .borderRadius(12)
    }
    .width('100%')
    .padding(16)
    .backgroundColor('#F5F0FF')
    .borderRadius(16)
  }

  @Builder
  BuildGallerySection(): void {
    Column({ space: 14 }) {
      Text('效果画廊')
        .fontSize(18)
        .fontWeight(FontWeight.Medium)
        .fontColor(Color.Black)
        .width('100%')

      Text('展示多种效果组合的图片画廊')
        .fontSize(11)
        .fontColor(Color.Gray)

      List({ space: 10 }) {
        ForEach(this.galleryItems, (item: GalleryItem) => {
          ListItem() {
            Row({ space: 12 }) {
              Stack({ alignContent: Alignment.Center }) {
                Image(this.imageSource)
                  .width(80)
                  .height(80)
                  .objectFit(ImageFit.Cover)
                  .borderRadius(8)
                  .blur(item.id === 0 ? 5 : 0)
                  .brightness(item.id === 1 ? 1.3 : 1.0)
                  .contrast(item.id === 2 ? 1.5 : 1.0)
                  .saturate(item.id === 3 ? 2.0 : 1.0)
                  .grayscale(item.id === 4 ? 1 : 0)
                  .invert(item.id === 5 ? 1 : 0)
                  .sepia(item.id === 6 ? 0.8 : 0)
                  .rotate({ angle: item.id === 7 ? 15 : 0 })
                  .scale({ x: item.id === 8 ? 1.2 : 1.0, y: item.id === 8 ? 1.2 : 1.0 })
                  .opacity(item.id === 9 ? 0.5 : 1.0)
              }
              .width(90)
              .height(90)
              .backgroundColor(item.color)
              .borderRadius(10)
              .justifyContent(FlexAlign.Center)
              .alignItems(HorizontalAlign.Center)

              Column({ space: 4 }) {
                Text(item.title)
                  .fontSize(14)
                  .fontWeight(FontWeight.Medium)
                  .fontColor(Color.Black)
                Text('效果: ' + item.effect)
                  .fontSize(11)
                  .fontColor(Color.Gray)
                Text('颜色: ' + item.color)
                  .fontSize(10)
                  .fontColor(item.color)
              }
              .layoutWeight(1)
              .alignItems(HorizontalAlign.Start)

              Button(this.selectedGalleryIndex === item.id ? '已选' : '选择')
                .fontSize(11)
                .backgroundColor(this.selectedGalleryIndex === item.id ? '#007DFF' : '#E0E0E0')
                .fontColor(this.selectedGalleryIndex === item.id ? Color.White : Color.Black)
                .onClick(() => {
                  this.selectedGalleryIndex = item.id;
                  this.addLog('选择画廊项: ' + item.title, 'gallery');
                })
            }
            .width('100%')
            .padding(10)
            .backgroundColor('#FFFFFF')
            .borderRadius(12)
          }
        })
      }
      .width('100%')
      .height(400)
    }
    .width('100%')
    .padding(16)
    .backgroundColor('#F0FFF0')
    .borderRadius(16)
  }

  @Builder
  BuildLogSection(): void {
    Column({ space: 10 }) {
      Text('操作日志')
        .fontSize(18)
        .fontWeight(FontWeight.Medium)
        .fontColor(Color.Black)
        .width('100%')

      Row({ space: 12 }) {
        Text('点击次数: ' + this.clickCount)
          .fontSize(11)
          .fontColor(Color.Blue)
        Text('拖拽次数: ' + this.dragCount)
          .fontSize(11)
          .fontColor(Color.Blue)
        Text('重载次数: ' + this.reloadKey)
          .fontSize(11)
          .fontColor(Color.Blue)
      }
      .width('100%')

      List({ space: 4 }) {
        ForEach(this.logEntries, (entry: LogEntry, index: number) => {
          ListItem() {
            Row({ space: 8 }) {
              Text(entry.time)
                .fontSize(10)
                .fontColor(Color.Gray)
                .width(60)
              Text('[' + entry.type + ']')
                .fontSize(10)
                .fontColor(this.getLogTypeColor(entry.type))
                .width(70)
              Text(entry.message)
                .fontSize(11)
                .fontColor(Color.Black)
                .layoutWeight(1)
            }
            .width('100%')
            .padding(6)
            .backgroundColor('#FAFAFA')
            .borderRadius(6)
          }
        })
      }
      .width('100%')
      .height(200)
    }
    .width('100%')
    .padding(16)
    .backgroundColor('#FFFFFF')
    .borderRadius(16)
  }

  private getLogTypeColor(type: string): ResourceColor {
    switch (type) {
      case 'success':
        return Color.Green;
      case 'error':
        return Color.Red;
      case 'preset':
        return '#007DFF';
      case 'reset':
        return '#FF6347';
      case 'reload':
        return '#FFA500';
      case 'animation':
        return '#BB8FCE';
      case 'toggle':
        return '#4ECDC4';
      case 'source':
        return '#45B7D1';
      case 'fit':
        return '#F7DC6F';
      case 'click':
        return '#98D8C8';
      case 'blend':
        return '#85C1E9';
      case 'filter':
        return '#82E0AA';
      case 'color':
        return '#F8B739';
      case 'gallery':
        return '#FFA07A';
      default:
        return Color.Gray;
    }
  }

  @Builder
  BuildActionButtonsSection(): void {
    Column({ space: 12 }) {
      Text('操作')
        .fontSize(18)
        .fontWeight(FontWeight.Medium)
        .fontColor(Color.Black)
        .width('100%')

      Row({ space: 10 }) {
        Button('重新加载')
          .fontSize(12)
          .backgroundColor('#007DFF')
          .fontColor(Color.White)
          .layoutWeight(1)
          .onClick(() => {
            this.triggerReload();
          })

        Button('重置效果')
          .fontSize(12)
          .backgroundColor('#FF6347')
          .fontColor(Color.White)
          .layoutWeight(1)
          .onClick(() => {
            this.resetAllEffects();
          })

        Button('切换原图')
          .fontSize(12)
          .backgroundColor('#4ECDC4')
          .fontColor(Color.White)
          .layoutWeight(1)
          .onClick(() => {
            this.showOriginal = !this.showOriginal;
            this.addLog('原图对比: ' + this.showOriginal, 'toggle');
          })

        Button('清空日志')
          .fontSize(12)
          .backgroundColor('#FFA500')
          .fontColor(Color.White)
          .layoutWeight(1)
          .onClick(() => {
            this.logEntries = [];
            this.addLog('日志已清空', 'info');
          })
      }
      .width('100%')

      Row({ space: 10 }) {
        Button('动画切换')
          .fontSize(12)
          .backgroundColor(this.enableAnimation ? '#FF6347' : '#007DFF')
          .fontColor(Color.White)
          .layoutWeight(1)
          .onClick(() => {
            this.toggleAnimation();
          })

        Button('拖拽切换')
          .fontSize(12)
          .backgroundColor(this.enableDrag ? '#FF6347' : '#007DFF')
          .fontColor(Color.White)
          .layoutWeight(1)
          .onClick(() => {
            this.enableDrag = !this.enableDrag;
            this.addLog('拖拽: ' + this.enableDrag, 'toggle');
          })

        Button('插值切换')
          .fontSize(12)
          .backgroundColor(this.enableInterpolate ? '#FF6347' : '#007DFF')
          .fontColor(Color.White)
          .layoutWeight(1)
          .onClick(() => {
            this.enableInterpolate = !this.enableInterpolate;
            this.addLog('插值: ' + this.enableInterpolate, 'toggle');
          })

        Button('裁剪切换')
          .fontSize(12)
          .backgroundColor(this.enableClip ? '#FF6347' : '#007DFF')
          .fontColor(Color.White)
          .layoutWeight(1)
          .onClick(() => {
            this.enableClip = !this.enableClip;
            this.addLog('裁剪: ' + this.enableClip, 'toggle');
          })
      }
      .width('100%')
    }
    .width('100%')
    .padding(16)
    .backgroundColor('#FFFFFF')
    .borderRadius(16)
  }

  @Builder
  BuildComparisonSection(): void {
    Column({ space: 14 }) {
      Text('效果对比')
        .fontSize(18)
        .fontWeight(FontWeight.Medium)
        .fontColor(Color.Black)
        .width('100%')

      Text('左: 原始图片  |  右: 当前效果')
        .fontSize(11)
        .fontColor(Color.Gray)

      Row({ space: 12 }) {
        Column({ space: 6 }) {
          Text('原始')
            .fontSize(11)
            .fontColor(Color.Gray)
          Image(this.imageSource)
            .width(130)
            .height(130)
            .objectFit(ImageFit.Cover)
            .borderRadius(8)
            .interpolate(true)
          Text('无效果')
            .fontSize(9)
            .fontColor('#999999')
        }
        .alignItems(HorizontalAlign.Center)

        Column({ space: 6 }) {
          Text('当前效果')
            .fontSize(11)
            .fontColor('#007DFF')
          Image(this.imageSource)
            .width(130)
            .height(130)
            .objectFit(ImageFit.Cover)
            .borderRadius(this.enableClip ? this.currentBorderRadius : 0)
            .blur(this.currentBlur)
            .brightness(this.currentBrightness)
            .contrast(this.currentContrast)
            .saturate(this.currentSaturation)
            .grayscale(this.currentGrayscale)
            .invert(this.currentInvert)
            .sepia(this.currentSepia)
            .rotate({ angle: this.currentRotate })
            .scale({ x: this.currentScale, y: this.currentScale })
            .opacity(this.currentOpacity)
            .interpolate(this.enableInterpolate)
          Text(this.selectedPreset)
            .fontSize(9)
            .fontColor('#007DFF')
        }
        .alignItems(HorizontalAlign.Center)
      }
      .width('100%')
      .justifyContent(FlexAlign.Center)

      Column({ space: 8 }) {
        Text('当前效果参数摘要')
          .fontSize(12)
          .fontWeight(FontWeight.Medium)
          .fontColor(Color.Black)

        this.ParamSummaryItem('blur', this.currentBlur.toFixed(1))
        this.ParamSummaryItem('brightness', this.currentBrightness.toFixed(2))
        this.ParamSummaryItem('contrast', this.currentContrast.toFixed(2))
        this.ParamSummaryItem('saturate', this.currentSaturation.toFixed(2))
        this.ParamSummaryItem('grayscale', this.currentGrayscale.toFixed(2))
        this.ParamSummaryItem('invert', this.currentInvert.toFixed(2))
        this.ParamSummaryItem('sepia', this.currentSepia.toFixed(2))
        this.ParamSummaryItem('rotate', this.currentRotate.toFixed(0) + '°')
        this.ParamSummaryItem('scale', this.currentScale.toFixed(2))
        this.ParamSummaryItem('opacity', this.currentOpacity.toFixed(2))
        this.ParamSummaryItem('borderRadius', this.currentBorderRadius.toFixed(0) + 'px')
        this.ParamSummaryItem('shadow', this.enableShadow ? 'ON' : 'OFF')
        this.ParamSummaryItem('colorFilter', this.enableColorFilter ? 'ON' : 'OFF')
        this.ParamSummaryItem('fillColor', this.enableFillColor ? 'ON' : 'OFF')
        this.ParamSummaryItem('interpolate', this.enableInterpolate ? 'ON' : 'OFF')
        this.ParamSummaryItem('animation', this.enableAnimation ? 'ON' : 'OFF')
        this.ParamSummaryItem('blendMode', this.selectedBlendModeName)
      }
      .width('100%')
      .padding(12)
      .backgroundColor('#F8F8F8')
      .borderRadius(10)
    }
    .width('100%')
    .padding(16)
    .backgroundColor('#FFE4E1')
    .borderRadius(16)
  }

  @Builder
  ParamSummaryItem(param: string, value: string): void {
    Row({ space: 8 }) {
      Text(param)
        .fontSize(10)
        .fontColor('#007DFF')
        .fontFamily('monospace')
        .width(120)
      Text(value)
        .fontSize(10)
        .fontColor(Color.Black)
        .fontFamily('monospace')
        .layoutWeight(1)
    }
    .width('100%')
    .padding(4)
  }
}