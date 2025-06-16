# Substrate Hook 框架

这是一个基于Cydia Substrate修改的Hook框架，提供了简便的函数Hook和Unhook功能。

## 主要功能

### MSHookFunction

用于Hook一个C/C++函数，替换其实现。

```cpp
void MSHookFunction(void *symbol, void *replace, void **result);
```

- `symbol`: 需要被hook的函数地址
- `replace`: 替代函数的地址
- `result`: 用于存储原始函数地址的指针

### MSUnhookFunction (新增)

用于撤销MSHookFunction的效果，恢复原函数。

```cpp
void MSUnhookFunction(void *symbol, void *original);
```

- `symbol`: 被hook的函数地址
- `original`: 原始函数地址（之前从MSHookFunction的result参数获取）

## 使用示例

### 基本用法

```cpp
// 声明原始函数的指针
void (*original_function)(int);

// Hook函数
void my_replacement_function(int arg) {
    // 自定义逻辑
    printf("Before calling original function\n");
    
    // 调用原始函数
    original_function(arg);
    
    printf("After calling original function\n");
}

// 执行Hook
MSHookFunction((void*)&target_function, (void*)&my_replacement_function, (void**)&original_function);

// ... 业务逻辑 ...

// 撤销Hook，恢复原函数
MSUnhookFunction((void*)&target_function, (void*)original_function);
```

### 使用辅助宏

```cpp
MSHook(void, target_function, int arg) {
    // 自定义逻辑
    printf("Hooked function called with arg: %d\n", arg);
    
    // 调用原始函数
    _target_function(arg);
}

// 执行Hook
MSHookFunction(target_function, MSHake(target_function));

// ... 业务逻辑 ...

// 撤销Hook
MSUnhookFunction(target_function, MSUnhake(target_function));
``` 