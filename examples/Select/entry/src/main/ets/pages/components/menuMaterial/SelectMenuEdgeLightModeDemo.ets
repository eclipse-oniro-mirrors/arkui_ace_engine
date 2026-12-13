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
import uiMaterial from '@ohos.arkui.uiMaterial';

// 示例：Select menuEdgeLightMode 菜单边缘光效示例
// 注意：menuEdgeLightMode 必须与 menuSystemMaterial 一起使用才生效，
// 单独设置 menuEdgeLightMode 不会产生边缘光效。
// 演示 EDGELIGHT_AUTO / EDGELIGHT_ENABLED / EDGELIGHT_DISABLED 三种边缘光效模式。
// menuEdgeLightMode 默认值为 EDGELIGHT_DISABLED。

@Entry
@Component
struct SelectMenuEdgeLightModeDemo {
  @State selectedAuto: number = 0;
  @State selectedEnabled: number = 0;
  @State selectedDisabled: number = 0;
  @State selectedAlone: number = 0;
  @State selectedCombined: number = 0;
  @State selectedMixed: number = 0;
  @State selectedArrow: number = 0;
  @State selectedDynamic: number = 0;
  @State dynamicIndex: number = 0;
  private iconStr: Resource = $r('app.media.app_icon');
  private matSemi = new uiMaterial.Material({ type: uiMaterial.MaterialType.SEMI_TRANSPARENT });
  private matThick = new uiMaterial.ImmersiveMaterial({ style: uiMaterial.ImmersiveStyle.THICK });
  private matNone = new uiMaterial.Material({ type: uiMaterial.MaterialType.NONE });

  private basicOptions: SelectOption[] = [
    { value: '复制' }, { value: '粘贴' }, { value: '剪切' }, { value: '删除' },
  ];

  private iconOptions: SelectOption[] = [
    { value: '复制', icon: this.iconStr },
    { value: '粘贴', icon: this.iconStr },
    { value: '剪切', icon: this.iconStr },
    { value: '删除', icon: this.iconStr },
  ];

  private dynamicOptions: SelectOption[] = [
    { value: '浅色模式' }, { value: '深色模式' }, { value: '自适应模式' },
    { value: '高对比模式' }, { value: '省电模式' }, { value: '护眼模式' },
  ];

  build() {
    Scroll() {
      Column({ space: 12 }) {
        Text('Select menuEdgeLightMode 菜单边缘光效示例')
          .fontSize(20)
          .fontWeight(FontWeight.Bold)
        Text('menuEdgeLightMode 必须与 menuSystemMaterial 一起使用才生效')
          .fontSize(12).fontColor('#FF5722').width('90%').textAlign(TextAlign.Center)
        Text('默认值为 EDGELIGHT_DISABLED，配合 ImmersiveMaterial 时可开启边缘光效')
          .fontSize(12).fontColor('#666666').width('90%').textAlign(TextAlign.Center)

        // === 单独设置 menuEdgeLightMode（不生效） ===
        Text('— 单独设置 menuEdgeLightMode（不生效） —')
          .fontSize(15).fontWeight(FontWeight.Bold).width('85%')
        Text('不设置 menuSystemMaterial 时，menuEdgeLightMode 不生效')
          .fontSize(12).fontColor('#FF5722').width('85%')
        Text('1. 仅 menuEdgeLightMode AUTO（无材质，不生效）')
          .fontSize(13).width('85%').fontColor('#FF5722')
        Select(this.basicOptions)
          .selected(this.selectedAlone)
          .value('点击展开菜单')
          .menuEdgeLightMode(EdgeLightMode.EDGELIGHT_AUTO)
          .onSelect((index: number) => { this.selectedAlone = index; })

        Text('2. 仅 menuEdgeLightMode ENABLED（无材质，不生效）')
          .fontSize(13).width('85%').fontColor('#FF5722')
        Select(this.basicOptions)
          .selected(this.selectedAlone)
          .value('点击展开菜单')
          .menuEdgeLightMode(EdgeLightMode.EDGELIGHT_ENABLED)
          .onSelect((index: number) => { this.selectedAlone = index; })

        // === 带图标选项 + menuEdgeLightMode（补充） ===
        Text('— 带图标选项 + menuEdgeLightMode（补充） —')
          .fontSize(15).fontWeight(FontWeight.Bold).width('85%')
        Text('3. icon + THICK + DISABLED')
          .fontSize(13).width('85%').fontColor('#9C27B0')
        Select(this.iconOptions)
          .selected(this.selectedDisabled)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matThick)
          .menuEdgeLightMode(EdgeLightMode.EDGELIGHT_DISABLED)
          .onSelect((index: number) => { this.selectedDisabled = index; })

        Text('4. icon + SEMI + AUTO')
          .fontSize(13).width('85%').fontColor('#9C27B0')
        Select(this.iconOptions)
          .selected(this.selectedAuto)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matSemi)
          .menuEdgeLightMode(EdgeLightMode.EDGELIGHT_AUTO)
          .onSelect((index: number) => { this.selectedAuto = index; })

        // === THICK + menuEdgeLightMode 三种模式 ===
        Text('— THICK + menuEdgeLightMode 三种模式 —')
          .fontSize(15).fontWeight(FontWeight.Bold).width('85%')
        Text('5. THICK + menuEdgeLightMode AUTO（自动）')
          .fontSize(13).width('85%').fontColor('#2196F3')
        Select(this.basicOptions)
          .selected(this.selectedAuto)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matThick)
          .menuEdgeLightMode(EdgeLightMode.EDGELIGHT_AUTO)
          .onSelect((index: number) => {
            this.selectedAuto = index;
            console.info('THICK+AUTO: index=' + index);
          })

        Text('6. THICK + menuEdgeLightMode ENABLED（强制开启边缘光效）')
          .fontSize(13).width('85%').fontColor('#2196F3')
        Select(this.basicOptions)
          .selected(this.selectedEnabled)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matThick)
          .menuEdgeLightMode(EdgeLightMode.EDGELIGHT_ENABLED)
          .onSelect((index: number) => {
            this.selectedEnabled = index;
            console.info('THICK+ENABLED: index=' + index);
          })

        Text('7. THICK + menuEdgeLightMode DISABLED（强制关闭边缘光效）')
          .fontSize(13).width('85%').fontColor('#2196F3')
        Select(this.basicOptions)
          .selected(this.selectedDisabled)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matThick)
          .menuEdgeLightMode(EdgeLightMode.EDGELIGHT_DISABLED)
          .onSelect((index: number) => {
            this.selectedDisabled = index;
            console.info('THICK+DISABLED: index=' + index);
          })

        // === SEMI_TRANSPARENT + menuEdgeLightMode 三种模式 ===
        Text('— SEMI_TRANSPARENT + menuEdgeLightMode 三种模式 —')
          .fontSize(15).fontWeight(FontWeight.Bold).width('85%')
        Text('8. SEMI + menuEdgeLightMode AUTO')
          .fontSize(13).width('85%').fontColor('#4CAF50')
        Select(this.basicOptions)
          .selected(this.selectedAuto)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matSemi)
          .menuEdgeLightMode(EdgeLightMode.EDGELIGHT_AUTO)
          .onSelect((index: number) => { this.selectedAuto = index; })

        Text('9. SEMI + menuEdgeLightMode ENABLED')
          .fontSize(13).width('85%').fontColor('#4CAF50')
        Select(this.basicOptions)
          .selected(this.selectedEnabled)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matSemi)
          .menuEdgeLightMode(EdgeLightMode.EDGELIGHT_ENABLED)
          .onSelect((index: number) => { this.selectedEnabled = index; })

        Text('10. SEMI + menuEdgeLightMode DISABLED')
          .fontSize(13).width('85%').fontColor('#4CAF50')
        Select(this.basicOptions)
          .selected(this.selectedDisabled)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matSemi)
          .menuEdgeLightMode(EdgeLightMode.EDGELIGHT_DISABLED)
          .onSelect((index: number) => { this.selectedDisabled = index; })

        // === 带图标选项 + menuEdgeLightMode ===
        Text('— 带图标选项 + menuEdgeLightMode —')
          .fontSize(15).fontWeight(FontWeight.Bold).width('85%')
        Text('11. icon + THICK + AUTO')
          .fontSize(13).width('85%').fontColor('#9C27B0')
        Select(this.iconOptions)
          .selected(this.selectedAuto)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matThick)
          .menuEdgeLightMode(EdgeLightMode.EDGELIGHT_AUTO)
          .onSelect((index: number) => { this.selectedAuto = index; })

        Text('12. icon + THICK + ENABLED')
          .fontSize(13).width('85%').fontColor('#9C27B0')
        Select(this.iconOptions)
          .selected(this.selectedEnabled)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matThick)
          .menuEdgeLightMode(EdgeLightMode.EDGELIGHT_ENABLED)
          .onSelect((index: number) => { this.selectedEnabled = index; })

        // === menuEdgeLightMode + menuDistortionMode 组合 ===
        Text('— THICK + menuEdgeLightMode + menuDistortionMode —')
          .fontSize(15).fontWeight(FontWeight.Bold).width('85%')
        Text('13. THICK + EDGELIGHT_AUTO + DISTORTION_AUTO')
          .fontSize(13).width('85%').fontColor('#FF9800')
        Select(this.basicOptions)
          .selected(this.selectedCombined)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matThick)
          .menuEdgeLightMode(EdgeLightMode.EDGELIGHT_AUTO)
          .menuDistortionMode(DistortionMode.DISTORTION_AUTO)
          .onSelect((index: number) => { this.selectedCombined = index; })

        Text('14. THICK + EDGELIGHT_ENABLED + DISTORTION_ENABLED')
          .fontSize(13).width('85%').fontColor('#FF9800')
        Select(this.basicOptions)
          .selected(this.selectedCombined)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matThick)
          .menuEdgeLightMode(EdgeLightMode.EDGELIGHT_ENABLED)
          .menuDistortionMode(DistortionMode.DISTORTION_ENABLED)
          .onSelect((index: number) => { this.selectedCombined = index; })

        Text('15. THICK + EDGELIGHT_DISABLED + DISTORTION_DISABLED')
          .fontSize(13).width('85%').fontColor('#FF9800')
        Select(this.basicOptions)
          .selected(this.selectedCombined)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matThick)
          .menuEdgeLightMode(EdgeLightMode.EDGELIGHT_DISABLED)
          .menuDistortionMode(DistortionMode.DISTORTION_DISABLED)
          .onSelect((index: number) => { this.selectedCombined = index; })

        Text('16. THICK + EDGELIGHT_AUTO + DISTORTION_ENABLED')
          .fontSize(13).width('85%').fontColor('#FF9800')
        Select(this.basicOptions)
          .selected(this.selectedCombined)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matThick)
          .menuEdgeLightMode(EdgeLightMode.EDGELIGHT_AUTO)
          .menuDistortionMode(DistortionMode.DISTORTION_ENABLED)
          .onSelect((index: number) => { this.selectedCombined = index; })

        // === menuEdgeLightMode + menuAlign + arrow ===
        Text('— menuEdgeLightMode + menuAlign + arrow —')
          .fontSize(15).fontWeight(FontWeight.Bold).width('85%')
        Text('17. THICK+AUTO + menuAlign START + arrow END')
          .fontSize(13).width('85%').fontColor('#009688')
        Select(this.basicOptions)
          .selected(this.selectedArrow)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matThick)
          .menuEdgeLightMode(EdgeLightMode.EDGELIGHT_AUTO)
          .menuAlign(MenuAlignType.START, { dx: 0, dy: 0 })
          .arrowPosition(ArrowPosition.END)
          .space(8)
          .optionWidth(200)
          .onSelect((index: number) => { this.selectedArrow = index; })

        Text('18. THICK+ENABLED + menuAlign CENTER + arrow START')
          .fontSize(13).width('85%').fontColor('#009688')
        Select(this.basicOptions)
          .selected(this.selectedArrow)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matThick)
          .menuEdgeLightMode(EdgeLightMode.EDGELIGHT_ENABLED)
          .menuAlign(MenuAlignType.CENTER, { dx: 0, dy: 0 })
          .arrowPosition(ArrowPosition.START)
          .space(12)
          .optionWidth(180)
          .onSelect((index: number) => { this.selectedArrow = index; })

        // === menuEdgeLightMode + menuOutline ===
        Text('— menuEdgeLightMode + menuOutline —')
          .fontSize(15).fontWeight(FontWeight.Bold).width('85%')
        Text('19. THICK+AUTO + menuOutline 红色')
          .fontSize(13).width('85%').fontColor('#CDDC39')
        Select(this.basicOptions)
          .selected(this.selectedCombined)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matThick)
          .menuEdgeLightMode(EdgeLightMode.EDGELIGHT_AUTO)
          .menuOutline({ width: '2vp', color: Color.Red })
          .onSelect((index: number) => { this.selectedCombined = index; })

        Text('20. THICK+ENABLED + menuOutline 蓝色')
          .fontSize(13).width('85%').fontColor('#CDDC39')
        Select(this.basicOptions)
          .selected(this.selectedCombined)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matThick)
          .menuEdgeLightMode(EdgeLightMode.EDGELIGHT_ENABLED)
          .menuOutline({ width: '1vp', color: '#2196F3' })
          .onSelect((index: number) => { this.selectedCombined = index; })

        // === menuEdgeLightMode + menuBackgroundBlurStyleOptions ===
        Text('— menuEdgeLightMode + menuBackgroundBlurStyleOptions —')
          .fontSize(15).fontWeight(FontWeight.Bold).width('85%')
        Text('21. THICK+AUTO + adaptiveColor DEFAULT')
          .fontSize(13).width('85%').fontColor('#FFC107')
        Select(this.basicOptions)
          .selected(this.selectedCombined)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matThick)
          .menuEdgeLightMode(EdgeLightMode.EDGELIGHT_AUTO)
          .menuBackgroundBlurStyleOptions({
            adaptiveColor: AdaptiveColor.DEFAULT,
            colorMode: ThemeColorMode.LIGHT,
            scale: 1.0,
          })
          .onSelect((index: number) => { this.selectedCombined = index; })

        Text('22. THICK+ENABLED + adaptiveColor AVERAGE')
          .fontSize(13).width('85%').fontColor('#FFC107')
        Select(this.basicOptions)
          .selected(this.selectedCombined)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matThick)
          .menuEdgeLightMode(EdgeLightMode.EDGELIGHT_ENABLED)
          .menuBackgroundBlurStyleOptions({
            adaptiveColor: AdaptiveColor.AVERAGE,
            colorMode: ThemeColorMode.SYSTEM,
            scale: 1.0,
          })
          .onSelect((index: number) => { this.selectedCombined = index; })

        Text('23. THICK+DISABLED + policy ALWAYS_ACTIVE')
          .fontSize(13).width('85%').fontColor('#FFC107')
        Select(this.basicOptions)
          .selected(this.selectedCombined)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matThick)
          .menuEdgeLightMode(EdgeLightMode.EDGELIGHT_DISABLED)
          .menuBackgroundBlurStyleOptions({
            policy: BlurStyleActivePolicy.ALWAYS_ACTIVE,
            colorMode: ThemeColorMode.DARK,
            scale: 1.0,
          })
          .onSelect((index: number) => { this.selectedCombined = index; })

        // === menuEdgeLightMode + optionWidth + optionHeight ===
        Text('— menuEdgeLightMode + optionWidth + optionHeight —')
          .fontSize(15).fontWeight(FontWeight.Bold).width('85%')
        Text('24. THICK+AUTO + optionWidth 200 + optionHeight 300')
          .fontSize(13).width('85%').fontColor('#607D8B')
        Select(this.basicOptions)
          .selected(this.selectedArrow)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matThick)
          .menuEdgeLightMode(EdgeLightMode.EDGELIGHT_AUTO)
          .optionWidth(200)
          .optionHeight(300)
          .onSelect((index: number) => { this.selectedArrow = index; })

        Text('25. THICK+ENABLED + optionWidth 150 + optionHeight 200')
          .fontSize(13).width('85%').fontColor('#607D8B')
        Select(this.basicOptions)
          .selected(this.selectedArrow)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matThick)
          .menuEdgeLightMode(EdgeLightMode.EDGELIGHT_ENABLED)
          .optionWidth(150)
          .optionHeight(200)
          .onSelect((index: number) => { this.selectedArrow = index; })

        // === 多选项 + 边缘光效 ===
        Text('— 多选项 + 边缘光效 —')
          .fontSize(15).fontWeight(FontWeight.Bold).width('85%')
        Text('26. 6个选项 + THICK + AUTO')
          .fontSize(13).width('85%').fontColor('#E91E63')
        Select(this.dynamicOptions)
          .selected(this.selectedDynamic)
          .value('选择显示模式')
          .menuSystemMaterial(this.matThick)
          .menuEdgeLightMode(EdgeLightMode.EDGELIGHT_AUTO)
          .optionWidth(180)
          .onSelect((index: number) => { this.selectedDynamic = index; })

        Text('27. 6个选项 + THICK + ENABLED')
          .fontSize(13).width('85%').fontColor('#E91E63')
        Select(this.dynamicOptions)
          .selected(this.selectedDynamic)
          .value('选择显示模式')
          .menuSystemMaterial(this.matThick)
          .menuEdgeLightMode(EdgeLightMode.EDGELIGHT_ENABLED)
          .optionWidth(180)
          .onSelect((index: number) => { this.selectedDynamic = index; })

        // === 仅 menuSystemMaterial 不设置 menuEdgeLightMode（默认 DISABLED） ===
        Text('— 仅 menuSystemMaterial（menuEdgeLightMode 默认 DISABLED） —')
          .fontSize(15).fontWeight(FontWeight.Bold).width('85%')
        Text('28. THICK 不设置 menuEdgeLightMode（默认 DISABLED）')
          .fontSize(13).width('85%').fontColor('#8BC34A')
        Select(this.basicOptions)
          .selected(this.selectedCombined)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matThick)
          .onSelect((index: number) => { this.selectedCombined = index; })

        Text('29. SEMI 不设置 menuEdgeLightMode（默认 DISABLED）')
          .fontSize(13).width('85%').fontColor('#8BC34A')
        Select(this.basicOptions)
          .selected(this.selectedCombined)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matSemi)
          .onSelect((index: number) => { this.selectedCombined = index; })

        // === 动态切换 menuEdgeLightMode ===
        Text('— 动态切换 menuEdgeLightMode —')
          .fontSize(15).fontWeight(FontWeight.Bold).width('85%')
        Text('30. 动态切换边缘光效模式（点击按钮循环切换）')
          .fontSize(13).width('85%').fontColor('#3F51B5')
        Text('当前模式索引: ' + this.dynamicIndex + ' (0=auto,1=enabled,2=disabled)')
          .fontSize(12).fontColor('#FF5722').width('85%')
        Select(this.dynamicOptions)
          .selected(this.selectedDynamic)
          .value('选择显示模式')
          .menuSystemMaterial(this.matThick)
          .menuEdgeLightMode(this.getDynamicEdgeLight(this.dynamicIndex))
          .onSelect((index: number) => {
            this.selectedDynamic = index;
            console.info('Dynamic edgeLight: selected ' + this.dynamicOptions[index].value);
          })
        Row({ space: 10 }) {
          Button('切换边缘光效')
            .onClick(() => { this.dynamicIndex = (this.dynamicIndex + 1) % 3; })
          Button('重置为 AUTO')
            .onClick(() => { this.dynamicIndex = 0; })
        }

        // === NONE 材质 + menuEdgeLightMode ===
        Text('— NONE 材质 + menuEdgeLightMode —')
          .fontSize(15).fontWeight(FontWeight.Bold).width('85%')
        Text('31. NONE + AUTO（NONE材质下边缘光效不生效）')
          .fontSize(13).width('85%').fontColor('#9C27B0')
        Select(this.basicOptions)
          .selected(this.selectedMixed)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matNone)
          .menuEdgeLightMode(EdgeLightMode.EDGELIGHT_AUTO)
          .onSelect((index: number) => { this.selectedMixed = index; })

        Text('32. NONE + ENABLED（NONE材质下边缘光效不生效）')
          .fontSize(13).width('85%').fontColor('#9C27B0')
        Select(this.basicOptions)
          .selected(this.selectedMixed)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matNone)
          .menuEdgeLightMode(EdgeLightMode.EDGELIGHT_ENABLED)
          .onSelect((index: number) => { this.selectedMixed = index; })

        // === 综合组合场景 ===
        Text('— 综合组合场景 —').fontSize(15).fontWeight(FontWeight.Bold).width('85%')
        Text('33. THICK+ENABLED+DISTORTION_ENABLED+全属性')
          .fontSize(13).width('85%').fontColor('#673AB7')
        Select(this.iconOptions)
          .selected(this.selectedMixed)
          .value('综合场景1')
          .menuSystemMaterial(this.matThick)
          .menuEdgeLightMode(EdgeLightMode.EDGELIGHT_ENABLED)
          .menuDistortionMode(DistortionMode.DISTORTION_ENABLED)
          .menuOutline({ width: '1vp', color: '#FF5722' })
          .menuAlign(MenuAlignType.START, { dx: 0, dy: 0 })
          .arrowPosition(ArrowPosition.END)
          .space(8)
          .optionWidth(200)
          .optionHeight(300)
          .font({ size: 16, weight: 500 })
          .fontColor('#333333')
          .selectedOptionFont({ size: 16, weight: 700 })
          .optionFont({ size: 16, weight: 400 })
          .onSelect((index: number) => { this.selectedMixed = index; })

        Text('34. THICK+AUTO+DISTORTION_AUTO+adaptiveColor+font')
          .fontSize(13).width('85%').fontColor('#673AB7')
        Select(this.iconOptions)
          .selected(this.selectedMixed)
          .value('综合场景2')
          .menuSystemMaterial(this.matThick)
          .menuEdgeLightMode(EdgeLightMode.EDGELIGHT_AUTO)
          .menuDistortionMode(DistortionMode.DISTORTION_AUTO)
          .menuBackgroundBlurStyleOptions({
            policy: BlurStyleActivePolicy.ALWAYS_ACTIVE,
            colorMode: ThemeColorMode.SYSTEM,
            scale: 1.0,
          })
          .menuAlign(MenuAlignType.CENTER, { dx: 0, dy: 0 })
          .font({ size: 18, weight: FontWeight.Bold })
          .fontColor(Color.Blue)
          .selectedOptionFont({ size: 16, weight: FontWeight.Normal })
          .optionFont({ size: 16, weight: FontWeight.Medium })
          .onSelect((index: number) => { this.selectedMixed = index; })

        Text('35. SEMI+ENABLED+DISTORTION_AUTO+全属性')
          .fontSize(13).width('85%').fontColor('#673AB7')
        Select(this.iconOptions)
          .selected(this.selectedMixed)
          .value('综合场景3')
          .menuSystemMaterial(this.matSemi)
          .menuEdgeLightMode(EdgeLightMode.EDGELIGHT_ENABLED)
          .menuDistortionMode(DistortionMode.DISTORTION_AUTO)
          .menuOutline({ width: '1vp', color: '#9C27B0' })
          .menuAlign(MenuAlignType.START, { dx: 0, dy: 0 })
          .arrowPosition(ArrowPosition.END)
          .space(8)
          .optionWidth(200)
          .optionHeight(300)
          .font({ size: 16, weight: 500 })
          .fontColor('#333333')
          .selectedOptionFont({ size: 16, weight: 700 })
          .optionFont({ size: 16, weight: 400 })
          .onSelect((index: number) => { this.selectedMixed = index; })

        Text('36. THICK+DISABLED+DISTORTION_DISABLED+全属性')
          .fontSize(13).width('85%').fontColor('#673AB7')
        Select(this.iconOptions)
          .selected(this.selectedMixed)
          .value('综合场景4')
          .menuSystemMaterial(this.matThick)
          .menuEdgeLightMode(EdgeLightMode.EDGELIGHT_DISABLED)
          .menuDistortionMode(DistortionMode.DISTORTION_DISABLED)
          .menuOutline({ width: '2vp', color: Color.Green })
          .menuAlign(MenuAlignType.END, { dx: 5, dy: 5 })
          .arrowPosition(ArrowPosition.START)
          .space(10)
          .optionWidth(220)
          .optionHeight(280)
          .font({ size: 14, weight: 400 })
          .fontColor('#666666')
          .selectedOptionFont({ size: 16, weight: 600 })
          .optionFont({ size: 14, weight: 400 })
          .onSelect((index: number) => { this.selectedMixed = index; })

        // === 状态显示区 ===
        Text('— 当前选择状态 —').fontSize(15).fontWeight(FontWeight.Bold).width('85%')
        Text('AUTO选中: ' + this.basicOptions[this.selectedAuto]?.value)
          .fontSize(12).width('85%').fontColor('#333333')
        Text('ENABLED选中: ' + this.basicOptions[this.selectedEnabled]?.value)
          .fontSize(12).width('85%').fontColor('#333333')
        Text('DISABLED选中: ' + this.basicOptions[this.selectedDisabled]?.value)
          .fontSize(12).width('85%').fontColor('#333333')
        Text('动态选中: ' + this.dynamicOptions[this.selectedDynamic]?.value)
          .fontSize(12).width('85%').fontColor('#333333')

        Button('重置所有选择')
          .onClick(() => {
            this.selectedAuto = 0;
            this.selectedEnabled = 0;
            this.selectedDisabled = 0;
            this.selectedAlone = 0;
            this.selectedCombined = 0;
            this.selectedMixed = 0;
            this.selectedArrow = 0;
            this.selectedDynamic = 0;
            this.dynamicIndex = 0;
          })
      }
      .width('100%')
      .padding({ left: 12, right: 12, top: 12, bottom: 30 })
    }
    .width('100%')
    .height('100%')
  }

  private getDynamicEdgeLight(index: number): EdgeLightMode {
    switch (index) {
      case 0:
        return EdgeLightMode.EDGELIGHT_AUTO;
      case 1:
        return EdgeLightMode.EDGELIGHT_ENABLED;
      case 2:
        return EdgeLightMode.EDGELIGHT_DISABLED;
      default:
        return EdgeLightMode.EDGELIGHT_AUTO;
    }
  }
}
