# SystemC FetchContent 示例项目

本项目演示了如何使用 CMake 3.11+ 的 FetchContent 特性从 GitHub 直接拉取 SystemC 源码并集成到项目中。

## 项目结构

```
systemc_fetchcontent/
├── CMakeLists.txt    # CMake 构建配置
├── main.cpp          # SystemC 用例代码
└── build/            # 构建目录
```

## 快速开始

### 1. 构建项目

```bash
cd systemc_fetchcontent
mkdir -p build && cd build
cmake ..
cmake --build . -j$(nproc)
```

### 2. 运行测试

```bash
./systemc_example
```

## CMake FetchContent 详解

### 什么是 FetchContent？

FetchContent 是 CMake 3.11 引入的特性，允许在配置阶段从 Git、SVN 或 URL 下载源码，并作为项目的一部分进行构建。

### 核心配置选项

```cmake
cmake_minimum_required(VERSION 3.11)

# FetchContent 选项
set(FETCHCONTENT_QUIET FALSE)           # 显示详细下载/构建过程
set(FETCHCONTENT_UPDATES_DISCONNECTED FALSE)  # 允许更新已下载的内容

include(FetchContent)

# 声明依赖
FetchContent_Declare(
    systemc
    GIT_REPOSITORY https://github.com/accellera-official/systemc.git
    GIT_TAG 3.0.2                        # 指定版本
    GIT_PROGRESS TRUE                     # 显示 Git 操作进度
)

# 下载并构建依赖
FetchContent_MakeAvailable(systemc)

# 链接库
target_link_libraries(my_app SYSTEMC::systemc)
```

### 常用 FetchContent 变量

| 变量 | 说明 |
|------|------|
| `FETCHCONTENT_QUIET` | 控制是否显示详细输出 |
| `FETCHCONTENT_UPDATES_DISCONNECTED` | 是否允许更新已下载的源码 |
| `FETCHCONTENT_FULLY_DISCONNECTED` | 完全离线模式 |
| `FETCHCONTENT_TRY_FALLBACK` | 下载失败时允许使用本地缓存 |

### Git 相关选项

- `GIT_REPOSITORY` - Git 仓库地址
- `GIT_TAG` - 版本标签
- `GIT_BRANCH` - 分支名称
- `GIT_PROGRESS` - 显示 Git 操作进度

## SystemC 知识

### SystemC 简介

SystemC 是一个 C++ 库，用于系统级芯片（SoC）建模和仿真。它提供了硬件描述语言（HDL）的特性，同时使用纯 C++ 语法。

### 版本信息

- 当前使用版本：**SystemC 3.0.2**（最新版本）
- GitHub 仓库：https://github.com/accellera-official/systemc

### 常用组件

- `sc_module` - SystemC 模块
- `sc_signal` - 信号
- `sc_in<T>` / `sc_out<T>` - 输入/输出端口
- `sc_method` - 方法进程
- `sc_thread` - 线程进程

### 基本用法示例

```cpp
#include <systemc.h>

SC_MODULE(Adder) {
    sc_in<int> a, b;
    sc_out<int> sum;

    void do_add() {
        sum.write(a.read() + b.read());
    }

    SC_CTOR(Adder) {
        SC_METHOD(do_add);
        sensitive << a << b;
    }
};

int sc_main(int argc, char* argv[]) {
    sc_signal<int> sig_a, sig_b, sig_sum;
    Adder adder("adder");
    adder.a(sig_a);
    adder.b(sig_b);
    adder.sum(sig_sum);

    sig_a.write(5);
    sig_b.write(3);
    sc_start();

    cout << "Sum: " << sig_sum.read() << endl;
    return 0;
}
```

## WSL2 网络问题解决

### 问题描述

在 WSL2 环境中，有时候无法通过 `curl` 访问 GitHub（连接超时），但 `git` 命令可以正常工作。

### 诊断步骤

```bash
# 1. 检查网络连接
ip route show
cat /etc/resolv.conf

# 2. 测试 DNS 解析
nslookup github.com 8.8.8.8

# 3. 测试网络连通性
ping -c 1 github.com

# 4. 测试 Git 连接
git ls-remote https://github.com/accellera-official/systemc.git HEAD
```

### 解决方案

实际上，WSL2 的网络配置通常是正常的。问题可能是：

1. **临时网络波动** - 重试几次通常可以解决
2. **防火墙/代理设置** - 如果使用代理，需要配置 Git
3. **DNS 问题** - 可以尝试使用 Google DNS (8.8.8.8)

### Git 代理配置（如果需要）

```bash
# 设置 HTTP 代理
git config --global http.proxy http://proxy:port
git config --global https.proxy https://proxy:port

# 或者使用环境变量
export HTTP_PROXY=http://proxy:port
export HTTPS_PROXY=https://proxy:port
```

### 为什么 curl 失败但 git 成功？

- `curl` 使用完整的 HTTP 堆栈，可能受系统代理/防火墙影响
- `git` 有自己的网络实现，更灵活
- CMake FetchContent 底层使用 Git，所以可以正常工作

## 常见问题

### Q: 如何更新到新版本？

A: 修改 CMakeLists.txt 中的 `GIT_TAG` 为新版本号，然后重新配置：

```bash
cmake .. -DFETCHCONTENT_UPDATES_DISCONNECTED=FALSE
```

### Q: 如何清理下载的源码？

A: 删除构建目录中的 `_deps` 文件夹，或重新创建 build 目录。

### Q: 离线构建？

A: 设置 `FETCHCONTENT_UPDATES_DISCONNECTED TRUE`，这样首次下载后不会尝试更新。

## 参考链接

- [CMake FetchContent 官方文档](https://cmake.org/cmake/help/latest/module/FetchContent.html)
- [SystemC 官方仓库](https://github.com/accellera-official/systemc)
- [SystemC 官方文档](https://systemc.org/)
- [WSL2 文档](https://docs.microsoft.com/en-us/windows/wsl/)
