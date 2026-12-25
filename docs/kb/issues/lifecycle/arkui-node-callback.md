# ArkUI Native 节点回调生命周期编码规范

## 问题概述

适用于注册后由框架保存、后续可能再次执行的 C API 回调。以 `SetOnTouch` 为例：**回调保存观察者，每次执行时从观察者取节点，不再另外保存节点裸指针。**

## 根因分类

回调仍在执行，不代表它引用的所有对象都还有效。需要分别确认以下三类对象的生命周期：

| 对象 | 编码要求 |
| --- | --- |
| `ArkUI_Node` | 回调不拥有节点时，通过 `LifeCycleObserver` 观察。`shared_ptr` 保活的是观察者，不是节点。 |
| 回调闭包 | 如果执行中允许重新注册或注销，派发方须保证本次调用的闭包存活到返回。参见[回调重入](reentrant-callback.md)。 |
| 事件引用、用户数据、其他宿主 | 分别确认所有者和有效期。节点仍存活不代表这些对象仍有效；不要把借用参数直接留给异步任务。 |

## 排查路径

评审时先确认注册接口对参数类型和所有权的约定，再核对派发线程、允许重入的位置，以及节点失效时事件应如何处理。最后确认注销与析构顺序符合这些约定。

## 修复方案

### 注册与派发

1. **注册时确认类型和有效期。** 只有接口明确约定 `extraParam` 是有效的 `ArkUI_Node*` 时才转换。构造观察者前判空；判空不能证明指针仍有效。不要把任意 `void*` 用户数据当节点。
2. **显式捕获。** 按值捕获观察者和必要的值数据，例如 `nodeId`。不要同时捕获 `arkUINode` 或指向同一节点的 `extraParam`，也不要通过引用捕获注册函数的局部变量。
3. **使用时取值。** 通过 `observer->Get<ArkUI_Node>()` 取得本次使用的借用指针。检查和使用同一个结果，不要检查观察者后改用旧指针。不得将结果缓存到下一次回调。
4. **按事件约定处理失效。** 必须访问节点的操作在节点失效时跳过；有返回值时遵循原接口约定。只有后续路径明确接受空值时才可传递 `nullptr`。不要统一改变事件传播、默认返回值或错误码。
5. **重入后重新取值。** 调用开发者代码或同步派发事件后，如果还需要节点，先确保观察者本身仍存活，再重新 `Get` 并处理空值。节点存活也不代表原回调仍处于注册状态。
6. **遵守线程约束。** 观察者没有内部线程同步。注册、读取、注销和析构应在同一所属线程串行执行。跨线程时，将必要的值数据投递到所属线程处理；不要在工作线程读取观察者或访问 UI 节点。

### 两种失效策略

**必须依赖节点的操作**：以下是回调片段示例，假定注册时已创建非空 `observer`，且约定节点失效时跳过本次操作。`updateNode` 表示不另行捕获节点的业务操作。

```cpp
auto onEvent = [observer, updateNode]() {
    auto* node = observer->Get<ArkUI_Node>();
    if (!node) {
        return;
    }
    updateNode(node);
};
```

**允许传递空节点的操作**：`SetOnTouch` 在节点失效时仍构造并发送内部事件。`UsePXUnit(nullptr)` 返回 `false`，接收端通过 `GetNativeNodeEventType` 校验节点。内部发送不等于开发者回调一定执行。不要把这个特例当作所有事件的默认策略。

## 关联变更

- !91381（`bace562cbe8`）：让 `ArkUI_Node` 支持生命周期观察，`SetOnTouch` 在派发前检查节点是否存活。
- !92247（`14d03b6c787`）：移除闭包中的节点裸指针，改用观察者返回的节点或空值构造事件。

## 预防措施

评审与回归检查表：

- [ ] 正常派发：节点身份、坐标单位、回调次数和事件传播结果符合原约定。
- [ ] 节点先销毁：观察者返回空值，按选定策略跳过操作或继续允许空值的处理，不访问旧节点。
- [ ] 先注销或替换回调：后续派发不再调用旧回调；重复注册遵循原有覆盖或追加语义。
- [ ] 同步重入：回调内注销、替换或销毁节点时，本次闭包能完成执行，返回后不沿用先前借用的节点指针。
- [ ] 线程与所有权：确认观察者最后一个持有者的释放线程；没有通过强引用让节点和回调相互持有。

## 关联模块

- 节点类型与空值处理：`interfaces/native/node/node_model.h:43`、`interfaces/native/node/node_model.h:139`。
- 观察者订阅、读取与析构通知：`interfaces/inner_api/ace_kit/include/ui/base/lifecycle_observable.h:47`、`interfaces/inner_api/ace_kit/include/ui/base/lifecycle_observable.h:76`。
- Touch 注册与接收端校验：`frameworks/core/interfaces/native/node/node_common_modifier.cpp:13496`、`interfaces/native/node/node_model.cpp:949`。
- 相关测试入口：`test/unittest/interfaces/native_node_test.cpp:2820`（事件类型转换）、`test/unittest/base/reentrant_callback_test.cpp:45`（闭包重入）。检查表是建议验证项，不表示现有测试已覆盖所有场景。

## 相关主题

- [事件基础框架](../../architecture/event-base-framework.md)与[触摸事件](../../capabilities/touch-events.md)：了解事件派发和触摸参数的语义。
