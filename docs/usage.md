# Usage and API

`mcpplibs.mwrap.nanobind` exports nanobind 3.1.0's header API under the original
`nanobind` namespace. Submodules add the STL casters, ndarray/DLPack support,
operator helpers and the version macros. The implementation is
`compat.nanobind` 3.1.0; nothing from upstream's C++ sources is vendored.

## Quick reference

```toml
[dependencies]
mcpplibs.mwrap.nanobind = "3.1.0"
```

The default features include `python-sdk`, which provisions `xim:python`
3.13.12, so no `[xlings.workspace]` entry is needed for a zero-config build. A
consumer can still declare a nearer `[xlings.workspace]` entry, or disable the
feature and choose another SDK (see [Python SDK resolution](#python-sdk-resolution)).

```cpp
#include <mwrap/nanobind/macros.hpp>  // every #include first

import std;
import mcpplibs.mwrap.nanobind;
import mcpplibs.mwrap.nanobind.stl;

namespace nb = nanobind;
using namespace nb::literals;

NB_MODULE(example, m) {
    m.def("add", [](int a, int b) { return a + b; }, "a"_a, "b"_a);
    m.def("words", [](const std::vector<std::string>& words) {
        return words.size();
    });
}
```

## Python SDK resolution

The default features are `runtime` and `python-sdk`:

```toml
[features]
default = ["runtime", "python-sdk"]
python-sdk = { description = "Provision the default xim:python 3.13.12 SDK for nanobind" }

[feature-xlings.python-sdk]
"xim:python" = "3.13.12"
```

`python-sdk` provisions the packaged `xim:python` 3.13.12 SDK so a zero-config
build works out of the box. `build.mcpp` resolves the directory that contains
`Python.h` in this order:

1. `MCPP_PYTHON_INCLUDE_DIR`, which must contain `Python.h`. If it is set but
   does not, configuration fails; it never falls back to a lower choice.
2. `MCPP_PYTHON_EXECUTABLE`, taking the include directory from the
   interpreter's prefix. If it is set but the prefix has no `Python.h`,
   configuration fails; it never falls back to `xim:python` or `PATH`.
3. `VIRTUAL_ENV`, when the environment's `include` directory contains
   `Python.h`.
4. `xim:python`, provisioned by `python-sdk` or declared by a consumer's
   `[xlings.workspace]`. On Windows it uses `<payload>/include`; on Unix it
   scans `<payload>/include/python3.*` and prefers the highest version.
5. `python3` (Unix) / `python` (Windows) on `PATH`, taking the include
   directory from the interpreter's prefix.
6. A non-zero configure that names every way to supply the SDK.

To use a custom venv, host or cross-compilation SDK instead of the packaged
default, disable `python-sdk` while keeping the runtime:

```toml
mcpplibs.mwrap.nanobind = { version = "3.1.0", default-features = false, features = ["runtime"] }
```

Then supply the SDK through `MCPP_PYTHON_INCLUDE_DIR`,
`MCPP_PYTHON_EXECUTABLE`, `VIRTUAL_ENV`, a consumer `[xlings.workspace]`
declaration or `PATH`.

The build adds only a private include directory. It never calls
`link_lib("python...")` for a normal build: a Linux CPython extension module
must not link `libpython`, and a dependency must not put Python on a consumer's
link line.

The package's own tests are different. They are embedded interpreters, so the
`tests` feature (activated by `[test] features = ["tests"]`) links the Python
library and adds its run-time search directory. No consumer activates that
feature through a dependency edge.

When the selected SDK is not a stock `xim:python` payload, these run-time
variables complete the picture:

| Variable | Meaning |
|---|---|
| `MCPP_PYTHON_HOME` | Interpreter prefix (`PyConfig.home`). |
| `MCPP_PYTHON_LIBRARY_DIR` | Directory holding `libpython3.x.so`/`.dylib` or `python3xx.lib`. |
| `MCPP_PYTHON_LIBRARY` | Link name, for example `python3.13` or `python313`. |

A consumer's nearer `[xlings.workspace]` entry wins over the `python-sdk`
feature's default. `MCPP_PYTHON_INCLUDE_DIR` and `MCPP_PYTHON_EXECUTABLE` win
over both when set, for `uv`, a custom build or a
`Py_LIMITED_API`/free-threaded interpreter.

## The module surface

`mcpplibs.mwrap.nanobind` exports the unchanged upstream entities, including:

- Handles and objects: `handle`, `object`, `borrow`, `steal`, `none`, `ellipsis`,
  `not_implemented`, `bool_`, `int_`, `float_`, `str`, `bytes`, `bytearray`,
  `tuple`, `list`, `dict`, `set`, `frozenset`, `slice`, `capsule`, `module_`,
  `weakref`, `memoryview`, `args`, `kwargs`, `type_object`, `type_object_t`,
  `callable`, `iterable`, `iterator`, `sequence`, `mapping`, `fallback`, `typed`.
- Binding: `class_`, `enum_`, `init`, `init_implicit`, `new_`, `cpp_function`,
  `def_visitor`, `arg`, `arg_v`, `scope`, `name`, `sig`, `call_guard`,
  `call_policy`, `dynamic_attr`, `is_method`, `is_operator`, `is_getter`,
  `is_implicit`, `is_arithmetic`, `is_flag`, `is_str`, `is_final`, `is_generic`,
  `is_weak_referenceable`, `kw_only`, `lock_self`, `never_destruct`, `pooled`,
  `keep_alive`, `supplement`, `intrusive_ptr`, `type_slots`,
  `type_slots_callback`, `rv_policy`, `exception_type`.
- Conversion and utilities: `cast`, `try_cast`, `find`, `make_tuple`,
  `isinstance`, `issubclass`, `hasattr`, `getattr`, `setattr`, `delattr`, `len`,
  `repr`, `print`, `iter`, `hash`, `type`, `type_name`, `is_alive`, `globals`,
  `builtins`, `register_module`, `implicitly_convertible`, the leak/implicit-cast
  warning switches, `gil_scoped_acquire`, `gil_scoped_release`, `ft_mutex`,
  `ft_lock_guard`, `ft_object_guard`, `ft_object2_guard` and `error_scope`.
- Exceptions: `python_error`, `builtin_exception`, `cast_error`, `exception`,
  `stop_iteration`, `index_error`, `key_error`, `value_error`, `type_error`,
  `buffer_error`, `import_error`, `attribute_error`, `next_overload`, `raise`,
  `raise_from`, `chain_error`, `raise_type_error` and
  `register_exception_translator`.
- Literals: `nanobind::literals::operator""_a` and `operator""_s`.

The root also re-exports `mcpplibs.mwrap.nanobind.macros`, whose
`NB_VERSION_MAJOR`, `NB_VERSION_MINOR`, `NB_VERSION_PATCH` and `NB_VERSION_DEV`
are `inline constexpr` values. The real preprocessor macros remain available
through the side header.

### STL casters

`import mcpplibs.mwrap.nanobind.stl;` installs casters for `std::string`,
`std::string_view`, `std::wstring`, `std::vector`, `std::array`, `std::list`,
`std::set`, `std::unordered_set`, `std::map`, `std::unordered_map`, `std::pair`,
`std::tuple`, `std::optional`, `std::variant`, `std::function`,
`std::shared_ptr`, `std::unique_ptr`, `std::filesystem::path`,
`std::chrono` types and `std::complex`. No `<nanobind/stl/...>` include is
needed in the consuming translation unit.

The module is built by including the standard headers in its global module
fragment, then the upstream caster headers in its export block. Their include
guards make the repeated standard includes no-ops, so only nanobind's caster
specializations attach to the module.

### ndarray and operators

```cpp
import mcpplibs.mwrap.nanobind.ndarray;
import mcpplibs.mwrap.nanobind.operators;

m.def("sum", [](nb::ndarray<const float, nb::ndim<1>> a) {
    float total = 0;
    for (size_t i = 0; i < a.shape(0); ++i) total += a(i);
    return total;
});

nb::class_<Vec>(m, "Vec")
    .def(nb::self + nb::self)      // operator helpers
    .def(nb::self == nb::self);
```

`ndarray.h` is not imported by the root module, so a program that never uses
arrays does not pay for DLPack declarations. `operators.h` is likewise its own
module. Clang requires the operators to be exported for argument-dependent
lookup to find them from an importing translation unit; `tests/operators.cpp`
is the audit.

> GCC 16.1 and 16.2 ICE in `gen_enumeration_type_die` when a module-using
> translation unit *expands* one of nanobind's operator templates while debug
> info is enabled. The operators module itself builds, and the same code works
> with Clang 23 and with GCC at `-g0`. This is a GCC modules/debug-info defect,
> not an interface difference; use Clang for operator bindings until it is
> fixed upstream.

## Include-before-import and macros

`NB_MODULE`, `NB_TRAMPOLINE`, `NB_OVERRIDE`, `NB_OVERRIDE_NAME`,
`NB_OVERRIDE_PURE`, `NB_OVERRIDE_PURE_NAME` and `NB_MAKE_OPAQUE` are macros.
Include `<mwrap/nanobind/macros.hpp>` (which includes
`<nanobind/nanobind.h>` and `<nanobind/trampoline.h>`) before the first import:

```cpp
#include <mwrap/nanobind/macros.hpp>

import std;
import mcpplibs.mwrap.nanobind;
import mcpplibs.mwrap.nanobind.stl;
```

GCC rejects a header included after an import of a module that already declared
the same entities. Clang is stricter about operators: they must be exported,
which `mcpplibs.mwrap.nanobind.operators` does.

## Custom runtime

The default `runtime` feature compiles one translation unit:

```cpp
#include <mcpp_nanobind_combined.hpp>
```

`compat.nanobind` generates that forwarder and points it at upstream's
`src/nb_combined.cpp`. This is the only supported way to obtain the runtime:
compile it exactly once per Python extension or embedding binary, with that
binary's Python SDK.

For `NB_SHARED`, a custom `Py_LIMITED_API`, a free-threaded interpreter or your
own visibility/aliasing flags, disable the default runtime and compile the
forwarder yourself:

```toml
mcpplibs.mwrap.nanobind = { version = "3.1.0", default-features = false, features = ["python-sdk"] }
```

Keep `python-sdk` when you still want the packaged SDK; omit it to use your own
SDK through the resolution above.

```toml
[build]
cxxflags = ["-DNB_SHARED", "-fvisibility=hidden", "-fno-strict-aliasing"]
```

The module interface still needs `<Python.h>`; the SDK resolution above is
unchanged.

## Embedded interpreters and the template

`mcpp new --template mcpplibs.mwrap.nanobind@3.1.0` renders `templates/embed/`.
Its `build.mcpp` resolves `xim:python`, emits link/runtime intent and writes
`<python_sdk.h>` with the payload's home. `src/main.cpp` registers an
`NB_MODULE` with `PyImport_AppendInittab`, initializes Python with
`PyConfig.home`, imports the module and asserts its results.

If you embed Python yourself, do the same: take `MCPP_PYTHON_HOME` from the
SDK's payload and call `PyConfig_SetBytesString(&config, &config.home, ...)`
before `Py_InitializeFromConfig`. Without it a relocated interpreter may not
find its standard library.

## Deployment

The package declares `[[runtime.deploy]]` entries. A program built against it
receives, beside the executable:

```text
licenses/nanobind/LICENSE
licenses/nanobind/NOTICE
licenses/nanobind/upstream/nanobind/LICENSE
licenses/nanobind/upstream/nanobind/README.md
```

The upstream files' bytes and SHA256 values are recorded in
`upstream/documents.json`; `.gitattributes` disables text conversion for
`upstream/**`, including checkout on Windows.

## Tests

`mcpp test` builds the package with the `tests` feature and the
`mcpplibs.mtest` development dependency. That feature links the selected Python
SDK into the test executables only; it never reaches a consumer.

The test files declare `UTest` cases and define no `main`: mcpp starts them at
mtest's entry. `behavior`, `ndarray` and `side_header` import
`nanobind_test.embed`, a private support module under `tests/support/` that the
`tests` feature alone compiles; each initializes the embedded interpreter once
inside its `UTest` body, with an RAII guard calling `Py_Finalize()` when the
last case ends. `operators` runs no Python code and is a pure module test.
Covered:

- `behavior`: core objects, classes, casts, exceptions and STL casters.
- `side_header`: the side header before imports, `NB_MODULE`, trampolines,
  `NB_OVERRIDE`, `NB_MAKE_OPAQUE`.
- `ndarray`: native views, dtype/device tags and the Python buffer protocol.
- `operators`: the Clang ADL audit, the GCC import check and the `NB_VERSION_*`
  constants (no `#include` at all).
