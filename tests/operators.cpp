// The operators module, with the Clang ADL audit docs/mwrap.md asks for.
//
// GCC 16.1/16.2 currently ICE in gen_enumeration_type_die when a module-using
// translation unit *applies* one of these operator templates (the compiled
// module itself is fine). The Clang side is the authoritative ADL check; the
// GCC run still imports the module and checks nb::self's type.
#include "python_embed.hpp"

#include <cstdio>
#include <type_traits>

import std;
import mcpplibs.mwrap.nanobind;
import mcpplibs.mwrap.nanobind.operators;

namespace nb = nanobind;

static_assert(std::is_class_v<std::remove_cvref_t<decltype(nb::self)>>);
#if defined(__clang__)
using self_plus_self = decltype(nb::self + nb::self);
using scalar_plus_self = decltype(2 + nb::self);
using self_negated = decltype(-nb::self);
static_assert(!std::is_void_v<self_plus_self>);
static_assert(!std::is_void_v<scalar_plus_self>);
static_assert(!std::is_void_v<self_negated>);
#endif

int main() {
    if (!nanobind_test::start())
        return 1;
    int rc = nanobind_test::run("print('operators module imported')");
#if defined(__clang__)
    // Instantiate the expressions, not merely their types, so Clang must find
    // the exported detail::operator* through ADL.
    (void) (nb::self + nb::self);
    (void) (2 + nb::self);
    (void) (-nb::self);
#endif
    nanobind_test::finish();
    return rc;
}
