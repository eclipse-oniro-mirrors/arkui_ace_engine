# Particle Context

> 文档版本：v1.0
> 更新时间：2026-12-15
> 来源：`docs/context_registry.json` 主题 `Particle`

## 定位

Particle 是 ArkUI 粒子动画组件，位于 `frameworks/core/components_ng/pattern/particle/`。它通过多发射器（emitter）驱动大量粒子粒子的运动、扰动（disturbance）、速度场（velocity field）与涟漪场（ripple field），用于实现粒子特效。Particle 是声明式组件，有独立 `Pattern`/`Model`（NG + 静态），属视觉特效渲染组件。

## 快速路由

### 源码入口

| 关注点 | 稳定路径 | 说明 |
|--------|----------|------|
| Pattern | `frameworks/core/components_ng/pattern/particle/particle_pattern.h` | `ParticlePattern`（继承 `Pattern`），持有 emitterCount、disturbance、rippleField、velocityField |
| Pattern 实现 | `frameworks/core/components_ng/pattern/particle/particle_pattern.cpp` | `OnVisibleChange`/`OnAttachToMainTree`/`ToJsonValue`/`UpdateDisturbance`/`UpdateRippleFields`/`UpdateVelocityFields`/`updateEmitterPosition` |
| Model（NG） | `frameworks/core/components_ng/pattern/particle/particle_model_ng.cpp` | `ParticleModelNG`（动态前端创建/更新） |
| Model 头文件 | `frameworks/core/components_ng/pattern/particle/particle_model.h` | 定义 `ParticleDisturbance`/`ParticleVelocityField`/`ParticleRippleField`/`ParticleFieldRegion`/`EmitterProperty` 等结构 |
| 粒子属性 | `frameworks/core/components_ng/property/particle_property.h` | 粒子属性定义（emitter、粒子生命周期、颜色、大小等） |

### 关键类型

| 类型 | 说明 |
|------|------|
| `ParticleDisturbance` | 扰动场，影响粒子运动轨迹 |
| `ParticleDisturbanceShapeType` | 扰动区域形状枚举：`RECT`/`CIRCLE`/`ELLIPSE`/`MAX` |
| `ParticleVelocityField` | 速度场（`velocity` + `ParticleFieldRegion`） |
| `ParticleRippleField` | 涟漪场 |
| `ParticleFieldRegion` | 场区域（`shape`/`position`/`size`） |
| `EmitterProperty` | 发射器属性（位置、速率等），`updateEmitterPosition` 更新 |

### 关键接口

| 接口 | 说明 |
|------|------|
| `UpdateDisturbance(disturbance)` | 更新扰动场列表 |
| `UpdateRippleFields(rippleFields)` | 更新涟漪场 |
| `UpdateVelocityFields(velocityFields)` | 更新速度场 |
| `updateEmitterPosition(property)` | 更新发射器位置（ACE_FORCE_EXPORT） |
| `ParseVelocityFields(json)` / `ParseRippleFields(json)` | 解析 JSON 配置到场 |
| `ToJsonValue(json, filter)` | 序列化为 Inspector JSON |

### 渲染与可见性

- `OnVisibleChange(isVisible)`：可见性变化时控制粒子动画启停；`haveUnVisibleParent_` 标记是否存在不可见父节点，避免不可见时无效渲染。
- 粒子渲染通过 PaintMethod/RenderContext 绘制（与 `docs/kb/capabilities/` 渲染能力衔接）。

### TDD 测试落点

| 测试 | 路径 | 说明 |
|------|------|------|
| Pattern 测试 | `test/unittest/core/pattern/particle/` | ParticlePattern 的 disturbance/ripple/velocity/emitter 更新分支覆盖 |
| BUILD 注册 | `test/unittest/core/pattern/particle/BUILD.gn` | 注册到 particle 测试套 |

## 常见问题定位

| 问题 | 优先查看 |
|------|----------|
| 粒子不显示 | `OnAttachToMainTree`/`OnVisibleChange` 与 `haveUnVisibleParent_` |
| 扰动/速度场不生效 | `UpdateDisturbance`/`UpdateVelocityFields` 调用链与字段解析 |
| 发射器位置错误 | `updateEmitterPosition` 与 `EmitterProperty` |
| Inspector 数据缺失 | `ToJsonValue`/`ToEmitterPropertyJsonValue` 序列化 |

## 相关主题

- [Explicit Animation](../../capabilities/explicit-animation.md)
- [Image Animator](media/image-animator.md)
