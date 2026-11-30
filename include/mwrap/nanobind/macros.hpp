// <mwrap/nanobind/macros.hpp> — the nanobind macros a named module cannot
// export: NB_MODULE, NB_TRAMPOLINE, NB_OVERRIDE*, NB_MAKE_OPAQUE and their
// relatives.
//
// Include this header BEFORE `import mcpplibs.mwrap.nanobind;`. A translation
// unit that puts an #include after an import of a module that already declared
// the same entities is rejected by GCC.
#pragma once
#include <nanobind/nanobind.h>
#include <nanobind/trampoline.h>
