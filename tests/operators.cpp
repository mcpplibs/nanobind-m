// The operators module, with the Clang ADL audit docs/mwrap.md asks for, and
// the version constants asserted here because this file does not include the
// side header (so NB_VERSION_* are not live macros).
//
// GCC 16.1/16.2 currently ICE in gen_enumeration_type_die when a module-using
// translation unit *applies* one of these operator templates while debug info
// is enabled. The module itself builds; Clang is the authoritative ADL check
// and the GCC run still imports the module and checks the mapped constants.
#include "python_embed.hpp"

import std;
import mcpplibs.mtest;
import mcpplibs.mwrap.nanobind;
import mcpplibs.mwrap.nanobind.macros;
import mcpplibs.mwrap.nanobind.operators;

using namespace mcpplibs::mtest;
namespace nb = nanobind;
namespace m = mcpplibs::mwrap::nanobind::macros;

static_assert(m::NB_VERSION_MAJOR == 3);
static_assert(m::NB_VERSION_MINOR == 1);
static_assert(m::NB_VERSION_PATCH == 0);
static_assert(m::NB_VERSION_DEV == 0);

static_assert(std::is_class_v<std::remove_cvref_t<decltype(nb::self)>>);
#if defined(__clang__)
using self_plus_self = decltype(nb::self + nb::self);
using scalar_plus_self = decltype(2 + nb::self);
using self_negated = decltype(-nb::self);
static_assert(!std::is_void_v<self_plus_self>);
static_assert(!std::is_void_v<scalar_plus_self>);
static_assert(!std::is_void_v<self_negated>);
#endif

UTest operators{"operators", [] {
    expect(fatal(nanobind_test::start())) << nanobind_test::start_error;
    struct Guard {
        ~Guard() { nanobind_test::finish(); }
    } guard;

    "version constants"_test = [] {
        expect(eq(m::NB_VERSION_MAJOR, 3));
        expect(eq(m::NB_VERSION_MINOR, 1));
        expect(eq(m::NB_VERSION_PATCH, 0));
        expect(eq(m::NB_VERSION_DEV, 0));
    };

#if defined(__clang__)
    "clang adl"_test = [] {
        // Instantiate the expressions, not merely their types, so Clang must
        // find the exported detail::operator* through argument-dependent lookup.
        (void) (nb::self + nb::self);
        (void) (2 + nb::self);
        (void) (-nb::self);
    };
#endif
}};
