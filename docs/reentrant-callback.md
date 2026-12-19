# 同线程可重入回调：ReentrantCallback

用于在同一线程上注册、派发和注销的单个回调槽。一次派发固定使用进入时的目标；期间重新注册或注销立即生效，嵌套派发看到新值。工具不屏蔽递归，也不排队重放修改。

## 迁移一个成员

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

## 迁移前检查

- 非空注册时创建一个新目标；派发只复制强引用，不复制闭包。`mutable` 按值捕获的状态在同一次注册期间保留。原先每次复制闭包再调用的代码可能依赖状态隔离，不能机械替换。
- 槽本身不可复制或移动，也不提供内部函数引用。对于可复制宿主、暴露 `std::function&` 的 getter、一次性消费回调或依赖 `swap` 的代码，先确定所有权语义。不要修改公开 ABI 布局；内部类布局变化时需要重新编译其使用方。
- 强引用只保活闭包，不保活裸 `this`、引用捕获、引用参数或回调返回的借用对象。回调后若还需使用宿主，应独立验证其存活期。
- 不提供跨线程同步。注册、清空、派发均须在同一线程或受调用方同步约束；不要持有业务锁调用开发者代码。
- 每次非空注册会分配存储，每次派发有引用计数成本。优先用于确实允许开发者同步重入的持久事件，不要批量替换所有 `std::function`。
