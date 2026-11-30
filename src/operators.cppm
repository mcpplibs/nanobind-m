// mcpplibs.mwrap.nanobind.operators — <nanobind/operators.h>: nb::self and
// the operator-binding helpers, under their upstream names.
//
// The header's `static const self_t self` has internal linkage and cannot be
// exported. The include below renames that object, and the module defines the
// exported nb::self with the same upstream type. The operator functions are
// named in nanobind::detail, where argument-dependent lookup finds them; each
// is re-exported so a Clang importer can resolve `nb::self + nb::self`.
module;
#include <nanobind/nanobind.h>
#define self detail_self
#include <nanobind/operators.h>
#undef self

export module mcpplibs.mwrap.nanobind.operators;

export import mcpplibs.mwrap.nanobind._core;

export namespace nanobind {

inline constexpr detail::self_t self{};

using ::nanobind::detail::hash;
using ::nanobind::detail::abs;

namespace detail {
using ::nanobind::detail::operator-;
using ::nanobind::detail::operator+;
using ::nanobind::detail::operator*;
using ::nanobind::detail::operator/;
using ::nanobind::detail::operator%;
using ::nanobind::detail::operator<<;
using ::nanobind::detail::operator>>;
using ::nanobind::detail::operator&;
using ::nanobind::detail::operator^;
using ::nanobind::detail::operator|;
using ::nanobind::detail::operator>;
using ::nanobind::detail::operator>=;
using ::nanobind::detail::operator<;
using ::nanobind::detail::operator<=;
using ::nanobind::detail::operator==;
using ::nanobind::detail::operator!=;
using ::nanobind::detail::operator+=;
using ::nanobind::detail::operator-=;
using ::nanobind::detail::operator*=;
using ::nanobind::detail::operator/=;
using ::nanobind::detail::operator%=;
using ::nanobind::detail::operator<<=;
using ::nanobind::detail::operator>>=;
using ::nanobind::detail::operator&=;
using ::nanobind::detail::operator^=;
using ::nanobind::detail::operator|=;
using ::nanobind::detail::operator~;
using ::nanobind::detail::operator!;
}  // namespace detail

}  // namespace nanobind
