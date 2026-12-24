# 回调重入时的闭包生命周期：排查与迁移

## 问题概述

开发者在回调中重新注册或注销同一个回调，本身不等于发生了 UAF。要区分两种情况：旧闭包被销毁后，仍在执行的回调访问它的捕获成员；或者闭包仍然存活，但它使用的宿主 `this` 或引用参数已失效。`ReentrantCallback` 只解决前者。

## 关联模块

- 回调槽实现：`frameworks/base/utils/reentrant_callback.h`，查看赋值运算符和调用运算符。
- 单测：`test/unittest/base/reentrant_callback_test.cpp`，覆盖回调替换、注销和可变捕获状态。

## 根因分类

如果成员 `std::function` 是旧闭包的唯一所有者，重新赋值就可能在旧调用返回前结束闭包的生命周期。进入回调前判空只能确认当时注册了目标，不能让它在调用期间保持存活。

## 排查路径

1. 从派发点检查调用的是成员本身、成员的引用，还是能独立保活目标的局部变量。
2. 沿同步回调检查是否可能修改同一个槽；再看返回后使用的是旧闭包的捕获成员，还是宿主或参数。后者需要单独检查所有权。

## 修复方案

对于同线程派发的持久回调，可以改用 `ReentrantCallback`。每次派发持有进入时目标的强引用；期间重新注册或注销立即生效，嵌套派发看到新值。工具不屏蔽递归，也不排队重放修改。

引入 `base/utils/reentrant_callback.h`，保留 setter 的 `std::function` 参数和业务已有的空值策略，仅替换私有成员。例如：

```cpp
ReentrantCallback<bool(const EventInfo&)> onChange_;

void SetOnChange(std::function<bool(const EventInfo&)> callback)
{
    onChange_ = std::move(callback);
}

bool FireChange(const EventInfo& event) const
{
    return onChange_ && onChange_(event);
}
```

空 `std::function` 和 `nullptr` 都表示注销。空槽不能直接调用；按原业务约定判空并返回，不给所有非 void 回调指定统一默认值。

如果已有 `using ChangeCallback = std::function<bool(const EventInfo&)>;`，可直接将成员声明为 `ReentrantCallback<ChangeCallback> onChange_;`，setter 继续接收 `ChangeCallback`，无需重复书写函数签名。两种声明使用相同的派发实现，但不是同一个 C++ 类型。

迁移时可以保留原有的 `callback == nullptr`、`nullptr != callback` 等判空表达式和 `EXPECT_NE(callback, nullptr)` 等断言。`==` 与 `!=` 都支持将 `nullptr` 放在任意一侧；它们只判断是否注册了回调，不比较两个回调是否相同。

## 关联变更

[Issue #84921](https://gitcode.com/openharmony/arkui_ace_engine/issues/84921) 跟踪工具的引入；[PR !92215](https://gitcode.com/openharmony/arkui_ace_engine/merge_requests/92215) 包含实现和单测，不包含业务组件迁移。

## 预防措施

- 非空注册时创建一个新目标；派发只复制强引用，不复制闭包。`mutable` 按值捕获的状态在同一次注册期间保留。原先每次复制闭包再调用的代码可能依赖状态隔离，不能机械替换。
- 槽本身不可复制或移动，也不提供内部函数引用。对于可复制宿主、暴露 `std::function&` 的 getter、一次性消费回调或依赖 `swap` 的代码，先确定所有权语义。不要修改公开 ABI 布局；内部类布局变化时需要重新编译其使用方。
- 强引用只保活闭包，不保活裸 `this`、引用捕获、引用参数或回调返回的借用对象。回调后若还需使用宿主，应独立验证其存活期。
- 不提供跨线程同步。注册、清空、派发均须在同一线程或受调用方同步约束；不要持有业务锁调用开发者代码。
- 每次非空注册会分配存储，每次派发有引用计数成本。优先用于确实允许开发者同步重入的持久事件，不要批量替换所有 `std::function`。

## 相关主题

- [事件基础框架](../../architecture/event-base-framework.md)：从事件派发入口定位组件回调。
