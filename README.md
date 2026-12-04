# nanobind-m

> nanobind 3.1.0 as C++23 modules: bind C++ to Python with no boilerplate headers to arrange.

English · [简体中文](README.zh.md) · [Upstream](https://github.com/wjakob/nanobind) · [Releases](https://github.com/mcpplibs/nanobind-m/releases) · [mcpp](https://github.com/mcpp-community/mcpp) · [Index](https://github.com/mcpplibs/mcpp-index)

[![CI](https://github.com/mcpplibs/nanobind-m/actions/workflows/ci.yml/badge.svg)](https://github.com/mcpplibs/nanobind-m/actions/workflows/ci.yml)
[![Wrapper license](https://img.shields.io/badge/wrapper-Apache--2.0-blue)](LICENSE)
[![Upstream license](https://img.shields.io/badge/nanobind-BSD--3--Clause-blue)](upstream/nanobind/LICENSE)

This is a thin wrapper around [nanobind](https://github.com/wjakob/nanobind)
v3.1.0. The header API is exported unchanged: `import
mcpplibs.mwrap.nanobind;` gives you `nb::class_`, `nb::def`, `nb::cast`, the
exception types and the object wrappers, while the STL, ndarray and operator
helpers live in submodules. The implementation comes from `compat.nanobind`
3.1.0; no upstream C++ source is vendored here.

The module interface and the runtime are compiled against the Python SDK on
`<Python.h>`'s include path. That must be the same Python ABI the bindings run
in — version, free-threaded configuration and `Py_LIMITED_API`. The default
`python-sdk` feature provisions `xim:python` 3.13.12; a consumer's own
declaration, `MCPP_PYTHON_EXECUTABLE`/`VIRTUAL_ENV`, or
`MCPP_PYTHON_INCLUDE_DIR` takes precedence (see [Usage and API](docs/usage.md)).

## Modules

- `import mcpplibs.mwrap.nanobind;`: handles, objects, classes, functions, casts, exceptions and utilities.
- `import mcpplibs.mwrap.nanobind.stl;`: casters for `std::string`, containers, `std::optional`, `std::variant`, `std::function`, smart pointers, filesystem and chrono.
- `import mcpplibs.mwrap.nanobind.ndarray;`: `nb::ndarray`, DLPack types, device/order/framework tags and `nb::dtype`.
- `import mcpplibs.mwrap.nanobind.operators;`: `nb::self` and operator-binding helpers.
- `import mcpplibs.mwrap.nanobind.macros;`: `NB_VERSION_*` as `inline constexpr` constants.

> More Modules API -> [Usage and API](docs/usage.md)

`NB_MODULE`, `NB_TRAMPOLINE`, `NB_OVERRIDE*` and `NB_MAKE_OPAQUE` are macros and
cannot be exported by a named module. Include
`<mwrap/nanobind/macros.hpp>` **before** every import in that translation unit:

```cpp
#include <mwrap/nanobind/macros.hpp>   // first
import mcpplibs.mwrap.nanobind;        // then
import mcpplibs.mwrap.nanobind.stl;
```

## Getting started

A new project uses the default template:

```sh
mcpp new pybind --template mcpplibs.mwrap.nanobind@3.1.0
cd pybind
mcpp run
```

The generated program builds a Python module with `NB_MODULE`, registers it
with `PyImport_AppendInittab`, and imports it from the embedded interpreter.

In an existing project:

```toml
[dependencies]
mcpplibs.mwrap.nanobind = "3.1.0"
```

The default `python-sdk` feature provisions `xim:python` 3.13.12, so no
`[xlings.workspace]` entry is needed.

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

The default `python-sdk` feature provisions the SDK used for both the module
interface and the runtime. If your application gets Python from `uv`, a virtual
environment, or a custom build, disable it and supply your own through
`MCPP_PYTHON_INCLUDE_DIR` or `MCPP_PYTHON_EXECUTABLE` (and `MCPP_PYTHON_HOME` at
run time for an embedded interpreter). A system Python needs its development
package.

### Features

| Feature | Default | Effect |
|---|---|---|
| `runtime` | yes | Compiles `src/nb_runtime.cpp` from compat.nanobind's forwarder, so one link of the module is enough. |
| `python-sdk` | yes | Provisions the default `xim:python` 3.13.12 SDK for the module interface and runtime. |
| `tests` | no | Links the Python embedding library into this package's own test executables only. |

To supply a custom SDK, keep the runtime and disable the packaged default:

```toml
mcpplibs.mwrap.nanobind = { version = "3.1.0", default-features = false, features = ["runtime"] }
```

To supply the runtime yourself (for example with `NB_SHARED` or a custom
`Py_LIMITED_API` build), disable defaults and keep only `python-sdk` if you still
want the packaged SDK:

```toml
mcpplibs.mwrap.nanobind = { version = "3.1.0", default-features = false, features = ["python-sdk"] }
```

Then compile `<mcpp_nanobind_combined.hpp>` in exactly one translation unit of
your program, as `compat.nanobind` documents.

## Platforms

Linux (GCC 16, LLVM 23), macOS (LLVM 23) and Windows (LLVM 23) are covered by
CI. Linux CPython extension modules must not link `libpython`; this package
never adds that link to a consumer. The embedded test executables and the
default template do link it, because they host an interpreter themselves.

## License

The wrapper is Apache-2.0; see [LICENSE](LICENSE) and the attribution in
[NOTICE](NOTICE). Upstream nanobind remains BSD-3-Clause: its original
[LICENSE](upstream/nanobind/LICENSE) and [README](upstream/nanobind/README.md)
are retained byte for byte, with checksums in
[upstream/documents.json](upstream/documents.json).
