# nanobind-m

> 将 nanobind 3.1.0 提供为 C++23 模块：用 Python 绑定 C++，无需安排样板头文件。

[English](README.md) · 简体中文 · [上游](https://github.com/wjakob/nanobind) · [发布](https://github.com/mcpplibs/nanobind-m/releases) · [mcpp](https://github.com/mcpp-community/mcpp) · [索引](https://github.com/mcpplibs/mcpp-index)

[![CI](https://github.com/mcpplibs/nanobind-m/actions/workflows/ci.yml/badge.svg)](https://github.com/mcpplibs/nanobind-m/actions/workflows/ci.yml)
[![封装许可证](https://img.shields.io/badge/wrapper-Apache--2.0-blue)](LICENSE)
[![上游许可证](https://img.shields.io/badge/nanobind-BSD--3--Clause-blue)](upstream/nanobind/LICENSE)

这是 [nanobind](https://github.com/wjakob/nanobind) v3.1.0 的薄封装。头文件
API 原样导出：`import mcpplibs.mwrap.nanobind;` 即得到 `nb::class_`、
`nb::def`、`nb::cast`、异常类型和对象包装；STL、ndarray 与运算符辅助位于
子模块。实现来自 `compat.nanobind` 3.1.0，本仓库不 vendor 上游 C++ 源码。

模块接口与运行时都针对 `<Python.h>` 所在目录里的 Python SDK 编译。该 SDK
必须与绑定实际运行的 Python ABI 一致——版本、free-threaded 配置和
`Py_LIMITED_API`。默认的 `python-sdk` feature 会提供 `xim:python` 3.13.12；
消费方自己的声明、`MCPP_PYTHON_EXECUTABLE`/`VIRTUAL_ENV` 或
`MCPP_PYTHON_INCLUDE_DIR` 优先（见[用法与 API](docs/usage.md)）。

## 模块

- `import mcpplibs.mwrap.nanobind;`：句柄、对象、类、函数、转换、异常与工具。
- `import mcpplibs.mwrap.nanobind.stl;`：`std::string`、容器、`std::optional`、`std::variant`、`std::function`、智能指针、filesystem 与 chrono 的 caster。
- `import mcpplibs.mwrap.nanobind.ndarray;`：`nb::ndarray`、DLPack 类型、设备/顺序/框架标签和 `nb::dtype`。
- `import mcpplibs.mwrap.nanobind.operators;`：`nb::self` 与运算符绑定辅助。
- `import mcpplibs.mwrap.nanobind.macros;`：以 `inline constexpr` 导出的 `NB_VERSION_*` 常量。

> 更多模块 API -> [用法与 API](docs/usage.md)

`NB_MODULE`、`NB_TRAMPOLINE`、`NB_OVERRIDE*` 和 `NB_MAKE_OPAQUE` 是宏，命名
模块无法导出。在同一个翻译单元中，请把
`<mwrap/nanobind/macros.hpp>` 放在**所有 import 之前**：

```cpp
#include <mwrap/nanobind/macros.hpp>   // 先
import mcpplibs.mwrap.nanobind;        // 后
import mcpplibs.mwrap.nanobind.stl;
```

## 快速开始

新项目使用默认模板：

```sh
mcpp new pybind --template mcpplibs.mwrap.nanobind@3.1.0
cd pybind
mcpp run
```

生成的程序用 `NB_MODULE` 构建 Python 模块，通过 `PyImport_AppendInittab`
注册，并由同一进程内嵌的解释器导入。

已有项目：

```toml
[dependencies]
mcpplibs.mwrap.nanobind = "3.1.0"
```

默认的 `python-sdk` feature 会提供 `xim:python` 3.13.12，因此无需再写
`[xlings.workspace]`。

```cpp
#include <mwrap/nanobind/macros.hpp>

import std;
import mcpplibs.mwrap.nanobind;
import mcpplibs.mwrap.nanobind.stl;

using namespace nanobind::literals;

NB_MODULE(example, m) {
    m.def("add", [](int a, int b) { return a + b; }, "a"_a, "b"_a);
}
```

默认的 `python-sdk` feature 提供同时用于模块接口和运行时的 SDK。如果应用
通过 `uv`、虚拟环境或自行构建的 Python 获得 SDK，请关闭它，并通过
`MCPP_PYTHON_INCLUDE_DIR` 或 `MCPP_PYTHON_EXECUTABLE` 指定自己的 SDK；内嵌
解释器在运行时还需要 `MCPP_PYTHON_HOME`。系统 Python 需要安装开发包。

### Feature

| Feature | 默认 | 作用 |
|---|---|---|
| `runtime` | 是 | 编译 compat.nanobind 转发器对应的 `src/nb_runtime.cpp`，链接一次即可使用模块。 |
| `python-sdk` | 是 | 为模块接口和运行时提供默认的 `xim:python` 3.13.12 SDK。 |
| `tests` | 否 | 只为本包自己的测试可执行文件链接 Python 嵌入库。 |

若要使用自定义 SDK，保留 runtime 并关闭打包的默认 SDK：

```toml
mcpplibs.mwrap.nanobind = { version = "3.1.0", default-features = false, features = ["runtime"] }
```

若要自行提供运行时（例如 `NB_SHARED` 或自定义 `Py_LIMITED_API`），关闭默认
feature；若仍需要打包的 SDK，只保留 `python-sdk`：

```toml
mcpplibs.mwrap.nanobind = { version = "3.1.0", default-features = false, features = ["python-sdk"] }
```

然后按 `compat.nanobind` 的说明，在程序的恰好一个翻译单元中编译
`<mcpp_nanobind_combined.hpp>`。

## 平台

CI 覆盖 Linux（GCC 16、LLVM 23）、macOS（LLVM 23）和 Windows（LLVM 23）。
Linux 上的 CPython 扩展模块不得链接 `libpython`；本包绝不会给消费方添加这条
链接。内嵌测试可执行文件和默认模板会链接它，因为它们自己承载解释器。

## 许可证

封装采用 Apache-2.0；见 [LICENSE](LICENSE) 与 [NOTICE](NOTICE) 中的署名。
上游 nanobind 仍为 BSD-3-Clause：原始
[LICENSE](upstream/nanobind/LICENSE) 与 [README](upstream/nanobind/README.md)
按字节保留，校验和记录于 [upstream/documents.json](upstream/documents.json)。
