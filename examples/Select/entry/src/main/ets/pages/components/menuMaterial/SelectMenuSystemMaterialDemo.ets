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

// 示例：Select menuSystemMaterial 菜单系统材质示例
// 演示 Material.empty、MaterialType.NONE、MaterialType.SEMI_TRANSPARENT、
// ImmersiveMaterial(THICK) 四种材质对 Select 弹出菜单的影响。
// menuSystemMaterial 默认值为 Material.empty（即不使用系统材质）。

@Entry
@Component
struct SelectMenuSystemMaterialDemo {
  @State selectedEmpty: number = 0;
  @State selectedNone: number = 0;
  @State selectedSemi: number = 0;
  @State selectedImm: number = 0;
  @State selectedMixed: number = 0;
  @State selectedArrow: number = 0;
  @State selectedDynamic: number = 0;
  @State dynamicIndex: number = 0;
  private iconStr: Resource = $r('app.media.app_icon');
  private matEmpty = uiMaterial.Material.empty;
  private matNone = new uiMaterial.Material({ type: uiMaterial.MaterialType.NONE });
  private matSemi = new uiMaterial.Material({ type: uiMaterial.MaterialType.SEMI_TRANSPARENT });
  private matThick = new uiMaterial.ImmersiveMaterial({ style: uiMaterial.ImmersiveStyle.THICK });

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
    { value: '北京' }, { value: '上海' }, { value: '广州' },
    { value: '深圳' }, { value: '杭州' }, { value: '成都' },
  ];

  build() {
    Scroll() {
      Column({ space: 12 }) {
        Text('Select menuSystemMaterial 菜单系统材质示例')
          .fontSize(20)
          .fontWeight(FontWeight.Bold)
        Text('演示 EMPTY/NONE/SEMI_TRANSPARENT/THICK(ImmersiveMaterial) 四种材质')
          .fontSize(12).fontColor('#666666').width('90%').textAlign(TextAlign.Center)

        // === 基础材质对比 ===
        Text('— 基础材质对比 —').fontSize(15).fontWeight(FontWeight.Bold).width('85%')
        Text('1. menuSystemMaterial Material.empty（默认，不使用系统材质）')
          .fontSize(13).width('85%').fontColor('#FF5722')
        Select(this.basicOptions)
          .selected(this.selectedEmpty)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matEmpty)
          .onSelect((index: number) => {
            this.selectedEmpty = index;
            console.info('menuSystemMaterial EMPTY: index=' + index);
          })

        Text('2. menuSystemMaterial NONE（菜单不使用材质效果）')
          .fontSize(13).width('85%').fontColor('#FF5722')
        Select(this.basicOptions)
          .selected(this.selectedNone)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matNone)
          .onSelect((index: number) => {
            this.selectedNone = index;
          })

        Text('3. menuSystemMaterial SEMI_TRANSPARENT（半透明材质）')
          .fontSize(13).width('85%').fontColor('#FF5722')
        Select(this.basicOptions)
          .selected(this.selectedSemi)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matSemi)
          .onSelect((index: number) => {
            this.selectedSemi = index;
          })

        Text('4. menuSystemMaterial THICK（沉浸式厚材质）')
          .fontSize(13).width('85%').fontColor('#FF5722')
        Select(this.basicOptions)
          .selected(this.selectedImm)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matThick)
          .onSelect((index: number) => {
            this.selectedImm = index;
          })

        // === 带图标的选项 + 材质 ===
        Text('— 带图标选项 + 材质 —').fontSize(15).fontWeight(FontWeight.Bold).width('85%')
        Text('5. 带icon选项 + SEMI_TRANSPARENT')
          .fontSize(13).width('85%').fontColor('#2196F3')
        Select(this.iconOptions)
          .selected(this.selectedImm)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matSemi)
          .onSelect((index: number) => {
            this.selectedImm = index;
          })

        Text('6. 带icon选项 + THICK')
          .fontSize(13).width('85%').fontColor('#2196F3')
        Select(this.iconOptions)
          .selected(this.selectedSemi)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matThick)
          .onSelect((index: number) => {
            this.selectedSemi = index;
          })

        // === 带图标选项 + 材质（补充） ===
        Text('— 带图标选项 + 材质（补充） —')
          .fontSize(15).fontWeight(FontWeight.Bold).width('85%')
        Text('7. 带icon选项 + NONE')
          .fontSize(13).width('85%').fontColor('#2196F3')
        Select(this.iconOptions)
          .selected(this.selectedNone)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matNone)
          .onSelect((index: number) => { this.selectedNone = index; })

        Text('8. 带icon选项 + Material.empty')
          .fontSize(13).width('85%').fontColor('#2196F3')
        Select(this.iconOptions)
          .selected(this.selectedEmpty)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matEmpty)
          .onSelect((index: number) => { this.selectedEmpty = index; })

        // === systemMaterial 与 menuSystemMaterial 同时设置 ===
        Text('— systemMaterial 与 menuSystemMaterial 同时设置 —')
          .fontSize(15).fontWeight(FontWeight.Bold).width('85%')
        Text('9. 组件SEMI + 菜单SEMI（两者一致）')
          .fontSize(13).width('85%').fontColor('#4CAF50')
        Select(this.basicOptions)
          .selected(this.selectedMixed)
          .value('点击展开菜单')
          .systemMaterial(this.matSemi)
          .menuSystemMaterial(this.matSemi)
          .onSelect((index: number) => { this.selectedMixed = index; })

        Text('10. 组件SEMI + 菜单THICK（组件半透明，菜单沉浸式）')
          .fontSize(13).width('85%').fontColor('#4CAF50')
        Select(this.basicOptions)
          .selected(this.selectedMixed)
          .value('点击展开菜单')
          .systemMaterial(this.matSemi)
          .menuSystemMaterial(this.matThick)
          .onSelect((index: number) => { this.selectedMixed = index; })

        Text('11. 组件THICK + 菜单SEMI（组件沉浸式，菜单半透明）')
          .fontSize(13).width('85%').fontColor('#4CAF50')
        Select(this.basicOptions)
          .selected(this.selectedMixed)
          .value('点击展开菜单')
          .systemMaterial(this.matThick)
          .menuSystemMaterial(this.matSemi)
          .onSelect((index: number) => { this.selectedMixed = index; })

        Text('12. 组件THICK + 菜单THICK（两者沉浸式）')
          .fontSize(13).width('85%').fontColor('#4CAF50')
        Select(this.basicOptions)
          .selected(this.selectedMixed)
          .value('点击展开菜单')
          .systemMaterial(this.matThick)
          .menuSystemMaterial(this.matThick)
          .onSelect((index: number) => { this.selectedMixed = index; })

        // === menuSystemMaterial + menuBackgroundBlurStyleOptions ===
        Text('— menuSystemMaterial + menuBackgroundBlurStyleOptions —')
          .fontSize(15).fontWeight(FontWeight.Bold).width('85%')
        Text('13. THICK + adaptiveColor DEFAULT')
          .fontSize(13).width('85%').fontColor('#9C27B0')
        Select(this.basicOptions)
          .selected(this.selectedSemi)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matThick)
          .menuBackgroundBlurStyleOptions({
            adaptiveColor: AdaptiveColor.DEFAULT,
            colorMode: ThemeColorMode.LIGHT,
            scale: 1.0,
          })
          .onSelect((index: number) => { this.selectedSemi = index; })

        Text('14. THICK + adaptiveColor AVERAGE')
          .fontSize(13).width('85%').fontColor('#9C27B0')
        Select(this.basicOptions)
          .selected(this.selectedSemi)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matThick)
          .menuBackgroundBlurStyleOptions({
            adaptiveColor: AdaptiveColor.AVERAGE,
            colorMode: ThemeColorMode.SYSTEM,
            scale: 1.0,
          })
          .onSelect((index: number) => { this.selectedSemi = index; })

        Text('15. SEMI_TRANSPARENT + policy ALWAYS_ACTIVE')
          .fontSize(13).width('85%').fontColor('#9C27B0')
        Select(this.basicOptions)
          .selected(this.selectedSemi)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matSemi)
          .menuBackgroundBlurStyleOptions({
            policy: BlurStyleActivePolicy.ALWAYS_ACTIVE,
            colorMode: ThemeColorMode.DARK,
            scale: 1.0,
          })
          .onSelect((index: number) => { this.selectedSemi = index; })

        Text('16. NONE + policy FOLLOWS_WINDOW')
          .fontSize(13).width('85%').fontColor('#9C27B0')
        Select(this.basicOptions)
          .selected(this.selectedNone)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matNone)
          .menuBackgroundBlurStyleOptions({
            policy: BlurStyleActivePolicy.FOLLOWS_WINDOW_ACTIVE_STATE,
            colorMode: ThemeColorMode.LIGHT,
            scale: 1.0,
          })
          .onSelect((index: number) => { this.selectedNone = index; })

        // === menuSystemMaterial + menuOutline ===
        Text('— menuSystemMaterial + menuOutline —')
          .fontSize(15).fontWeight(FontWeight.Bold).width('85%')
        Text('17. THICK + menuOutline 红色边框')
          .fontSize(13).width('85%').fontColor('#FF9800')
        Select(this.basicOptions)
          .selected(this.selectedImm)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matThick)
          .menuOutline({ width: '2vp', color: Color.Red })
          .onSelect((index: number) => { this.selectedImm = index; })

        Text('18. SEMI_TRANSPARENT + menuOutline 蓝色边框')
          .fontSize(13).width('85%').fontColor('#FF9800')
        Select(this.basicOptions)
          .selected(this.selectedSemi)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matSemi)
          .menuOutline({ width: '1vp', color: '#2196F3' })
          .onSelect((index: number) => { this.selectedSemi = index; })

        Text('19. NONE + menuOutline 绿色边框')
          .fontSize(13).width('85%').fontColor('#FF9800')
        Select(this.basicOptions)
          .selected(this.selectedNone)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matNone)
          .menuOutline({ width: '3vp', color: Color.Green })
          .onSelect((index: number) => { this.selectedNone = index; })

        // === menuSystemMaterial + menuAlign ===
        Text('— menuSystemMaterial + menuAlign —')
          .fontSize(15).fontWeight(FontWeight.Bold).width('85%')
        Text('20. THICK + menuAlign START')
          .fontSize(13).width('85%').fontColor('#009688')
        Select(this.basicOptions)
          .selected(this.selectedArrow)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matThick)
          .menuAlign(MenuAlignType.START, { dx: 0, dy: 0 })
          .onSelect((index: number) => { this.selectedArrow = index; })

        Text('21. THICK + menuAlign CENTER')
          .fontSize(13).width('85%').fontColor('#009688')
        Select(this.basicOptions)
          .selected(this.selectedArrow)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matThick)
          .menuAlign(MenuAlignType.CENTER, { dx: 0, dy: 0 })
          .onSelect((index: number) => { this.selectedArrow = index; })

        Text('22. THICK + menuAlign END')
          .fontSize(13).width('85%').fontColor('#009688')
        Select(this.basicOptions)
          .selected(this.selectedArrow)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matThick)
          .menuAlign(MenuAlignType.END, { dx: 0, dy: 0 })
          .onSelect((index: number) => { this.selectedArrow = index; })

        // === menuSystemMaterial + arrowPosition + optionWidth ===
        Text('— menuSystemMaterial + arrowPosition + optionWidth —')
          .fontSize(15).fontWeight(FontWeight.Bold).width('85%')
        Text('23. THICK + arrow END + space 8 + optionWidth 200')
          .fontSize(13).width('85%').fontColor('#795548')
        Select(this.basicOptions)
          .selected(this.selectedArrow)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matThick)
          .arrowPosition(ArrowPosition.END)
          .space(8)
          .optionWidth(200)
          .optionHeight(300)
          .onSelect((index: number) => { this.selectedArrow = index; })

        Text('24. SEMI + arrow START + space 12 + optionWidth 150')
          .fontSize(13).width('85%').fontColor('#795548')
        Select(this.basicOptions)
          .selected(this.selectedArrow)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matSemi)
          .arrowPosition(ArrowPosition.START)
          .space(12)
          .optionWidth(150)
          .optionHeight(200)
          .onSelect((index: number) => { this.selectedArrow = index; })

        // === menuSystemMaterial + font 相关属性 ===
        Text('— menuSystemMaterial + 字体属性 —')
          .fontSize(15).fontWeight(FontWeight.Bold).width('85%')
        Text('25. THICK + font size 16 + weight 500')
          .fontSize(13).width('85%').fontColor('#CDDC39')
        Select(this.basicOptions)
          .selected(this.selectedArrow)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matThick)
          .font({ size: 16, weight: 500 })
          .fontColor('#333333')
          .selectedOptionFont({ size: 16, weight: 700 })
          .optionFont({ size: 16, weight: 400 })
          .onSelect((index: number) => { this.selectedArrow = index; })

        Text('26. SEMI + font size 20 + weight Bold')
          .fontSize(13).width('85%').fontColor('#CDDC39')
        Select(this.basicOptions)
          .selected(this.selectedArrow)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matSemi)
          .font({ size: 20, weight: FontWeight.Bold })
          .fontColor(Color.Blue)
          .selectedOptionFont({ size: 18, weight: FontWeight.Normal })
          .optionFont({ size: 18, weight: FontWeight.Medium })
          .onSelect((index: number) => { this.selectedArrow = index; })

        // === menuBackgroundEffect + menuSystemMaterial ===
        Text('— menuBackgroundEffect + menuSystemMaterial —')
          .fontSize(15).fontWeight(FontWeight.Bold).width('85%')
        Text('27. THICK + menuBackgroundEffect')
          .fontSize(13).width('85%').fontColor('#3F51B5')
        Select(this.basicOptions)
          .selected(this.selectedImm)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matThick)
          .menuBackgroundEffect({
            radius: 50,
            saturation: 1.0,
            brightness: 1.0,
            color: '#33000000',
            policy: BlurStyleActivePolicy.ALWAYS_ACTIVE,
          })
          .onSelect((index: number) => { this.selectedImm = index; })

        Text('28. SEMI + menuBackgroundEffect')
          .fontSize(13).width('85%').fontColor('#3F51B5')
        Select(this.basicOptions)
          .selected(this.selectedSemi)
          .value('点击展开菜单')
          .menuSystemMaterial(this.matSemi)
          .menuBackgroundEffect({
            radius: 80,
            saturation: 1.2,
            brightness: 0.9,
            color: '#22000000',
            adaptiveColor: AdaptiveColor.AVERAGE,
          })
          .onSelect((index: number) => { this.selectedSemi = index; })

        // === 多选项场景 + 材质 ===
        Text('— 多选项场景 + 材质 —')
          .fontSize(15).fontWeight(FontWeight.Bold).width('85%')
        Text('29. 6个选项 + THICK')
          .fontSize(13).width('85%').fontColor('#8BC34A')
        Select(this.dynamicOptions)
          .selected(this.selectedDynamic)
          .value('选择城市')
          .menuSystemMaterial(this.matThick)
          .optionWidth(180)
          .onSelect((index: number) => { this.selectedDynamic = index; })

        Text('30. 6个选项 + SEMI_TRANSPARENT')
          .fontSize(13).width('85%').fontColor('#8BC34A')
        Select(this.dynamicOptions)
          .selected(this.selectedDynamic)
          .value('选择城市')
          .menuSystemMaterial(this.matSemi)
          .optionWidth(180)
          .onSelect((index: number) => { this.selectedDynamic = index; })

        // === Material.empty 用法 ===
        Text('— Material.empty 用法 —').fontSize(15).fontWeight(FontWeight.Bold).width('85%')
        Text('31. menuSystemMaterial Material.empty')
          .fontSize(13).width('85%').fontColor('#00BCD4')
        Select(this.basicOptions)
          .selected(this.selectedEmpty)
          .value('点击展开菜单')
          .menuSystemMaterial(uiMaterial.Material.empty)
          .onSelect((index: number) => { this.selectedEmpty = index; })

        Text('32. systemMaterial Material.empty + menuSystemMaterial THICK')
          .fontSize(13).width('85%').fontColor('#00BCD4')
        Select(this.basicOptions)
          .selected(this.selectedEmpty)
          .value('点击展开菜单')
          .systemMaterial(uiMaterial.Material.empty)
          .menuSystemMaterial(this.matThick)
          .onSelect((index: number) => { this.selectedEmpty = index; })

        // === 动态切换 menuSystemMaterial ===
        Text('— 动态切换 menuSystemMaterial —')
          .fontSize(15).fontWeight(FontWeight.Bold).width('85%')
        Text('33. 动态切换材质（点击按钮循环切换）')
          .fontSize(13).width('85%').fontColor('#FFC107')
        Text('当前材质索引: ' + this.dynamicIndex + ' (0=empty,1=none,2=semi,3=thick)')
          .fontSize(12).fontColor('#FF5722').width('85%')
        Select(this.dynamicOptions)
          .selected(this.selectedDynamic)
          .value('点击展开菜单')
          .menuSystemMaterial(this.getDynamicMaterial(this.dynamicIndex))
          .onSelect((index: number) => {
            this.selectedDynamic = index;
            console.info('Dynamic material: selected ' + this.dynamicOptions[index].value);
          })
        Row({ space: 10 }) {
          Button('切换材质')
            .onClick(() => { this.dynamicIndex = (this.dynamicIndex + 1) % 4; })
          Button('重置为 empty')
            .onClick(() => { this.dynamicIndex = 0; })
        }

        // === 不设置 menuSystemMaterial（对比组） ===
        Text('— 不设置 menuSystemMaterial（对比组） —')
          .fontSize(15).fontWeight(FontWeight.Bold).width('85%')
        Text('34. 不设置 menuSystemMaterial（默认行为）')
          .fontSize(13).width('85%').fontColor('#E91E63')
        Select(this.basicOptions)
          .selected(this.selectedArrow)
          .value('点击展开菜单')
          .onSelect((index: number) => { this.selectedArrow = index; })

        Text('35. 不设置 menuSystemMaterial + menuOutline')
          .fontSize(13).width('85%').fontColor('#E91E63')
        Select(this.basicOptions)
          .selected(this.selectedArrow)
          .value('点击展开菜单')
          .menuOutline({ width: '1vp', color: Color.Gray })
          .onSelect((index: number) => { this.selectedArrow = index; })

        Text('36. 不设置 menuSystemMaterial + blurStyleOptions')
          .fontSize(13).width('85%').fontColor('#E91E63')
        Select(this.basicOptions)
          .selected(this.selectedArrow)
          .value('点击展开菜单')
          .menuBackgroundBlurStyleOptions({
            policy: BlurStyleActivePolicy.ALWAYS_ACTIVE,
            colorMode: ThemeColorMode.SYSTEM,
            scale: 1.0,
          })
          .onSelect((index: number) => { this.selectedArrow = index; })

        // === 综合组合场景 ===
        Text('— 综合组合场景 —').fontSize(15).fontWeight(FontWeight.Bold).width('85%')
        Text('37. THICK + menuOutline + menuAlign + arrow + space + font')
          .fontSize(13).width('85%').fontColor('#673AB7')
        Select(this.iconOptions)
          .selected(this.selectedMixed)
          .value('综合场景1')
          .menuSystemMaterial(this.matThick)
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

        Text('38. SEMI + blurStyleOptions + menuOutline + font')
          .fontSize(13).width('85%').fontColor('#673AB7')
        Select(this.iconOptions)
          .selected(this.selectedMixed)
          .value('综合场景2')
          .menuSystemMaterial(this.matSemi)
          .menuBackgroundBlurStyleOptions({
            policy: BlurStyleActivePolicy.ALWAYS_ACTIVE,
            colorMode: ThemeColorMode.SYSTEM,
            scale: 1.0,
          })
          .menuOutline({ width: '2vp', color: Color.Blue })
          .menuAlign(MenuAlignType.CENTER, { dx: 0, dy: 0 })
          .font({ size: 18, weight: FontWeight.Bold })
          .fontColor(Color.Blue)
          .selectedOptionFont({ size: 16, weight: FontWeight.Normal })
          .optionFont({ size: 16, weight: FontWeight.Medium })
          .onSelect((index: number) => { this.selectedMixed = index; })

        Text('39. systemMaterial THICK + menuSystemMaterial THICK + 全属性')
          .fontSize(13).width('85%').fontColor('#673AB7')
        Select(this.iconOptions)
          .selected(this.selectedMixed)
          .value('综合场景3')
          .systemMaterial(this.matThick)
          .menuSystemMaterial(this.matThick)
          .menuOutline({ width: '2vp', color: '#9C27B0' })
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

        Text('40. NONE + 所有属性组合')
          .fontSize(13).width('85%').fontColor('#673AB7')
        Select(this.iconOptions)
          .selected(this.selectedMixed)
          .value('综合场景4')
          .menuSystemMaterial(this.matNone)
          .menuOutline({ width: '1vp', color: Color.Green })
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

        Text('41. systemMaterial THICK + menuSystemMaterial THICK + 全属性')
          .fontSize(13).width('85%').fontColor('#673AB7')
        Select(this.iconOptions)
          .selected(this.selectedMixed)
          .value('综合场景3')
          .systemMaterial(this.matThick)
          .menuSystemMaterial(this.matThick)
          .menuOutline({ width: '2vp', color: '#9C27B0' })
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

        // === 状态显示区 ===
        Text('— 当前选择状态 —').fontSize(15).fontWeight(FontWeight.Bold).width('85%')
        Text('empty选中: ' + this.basicOptions[this.selectedEmpty]?.value)
          .fontSize(12).width('85%').fontColor('#333333')
        Text('none选中: ' + this.basicOptions[this.selectedNone]?.value)
          .fontSize(12).width('85%').fontColor('#333333')
        Text('semi选中: ' + this.basicOptions[this.selectedSemi]?.value)
          .fontSize(12).width('85%').fontColor('#333333')
        Text('thick选中: ' + this.basicOptions[this.selectedImm]?.value)
          .fontSize(12).width('85%').fontColor('#333333')

        Button('重置所有选择')
          .onClick(() => {
            this.selectedEmpty = 0;
            this.selectedNone = 0;
            this.selectedSemi = 0;
            this.selectedImm = 0;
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

  private getDynamicMaterial(index: number): uiMaterial.Material {
    switch (index) {
      case 0:
        return this.matEmpty;
      case 1:
        return this.matNone;
      case 2:
        return this.matSemi;
      case 3:
        return this.matThick;
      default:
        return this.matEmpty;
    }
  }
}
