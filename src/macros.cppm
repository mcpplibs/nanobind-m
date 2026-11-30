// mcpplibs.mwrap.nanobind.macros — the version macros of <nanobind/nanobind.h>
// (a named module cannot export a macro), under their original names in
// mcpplibs::mwrap::nanobind::macros.
module;
#include <nanobind/nanobind.h>

namespace mwrap_nanobind_capture {
inline constexpr auto value_NB_VERSION_MAJOR = (NB_VERSION_MAJOR);
inline constexpr auto value_NB_VERSION_MINOR = (NB_VERSION_MINOR);
inline constexpr auto value_NB_VERSION_PATCH = (NB_VERSION_PATCH);
inline constexpr auto value_NB_VERSION_DEV = (NB_VERSION_DEV);
}  // namespace mwrap_nanobind_capture

#undef NB_VERSION_MAJOR
#undef NB_VERSION_MINOR
#undef NB_VERSION_PATCH
#undef NB_VERSION_DEV

export module mcpplibs.mwrap.nanobind.macros;

export namespace mcpplibs::mwrap::nanobind::macros {
inline constexpr auto NB_VERSION_MAJOR = mwrap_nanobind_capture::value_NB_VERSION_MAJOR;
inline constexpr auto NB_VERSION_MINOR = mwrap_nanobind_capture::value_NB_VERSION_MINOR;
inline constexpr auto NB_VERSION_PATCH = mwrap_nanobind_capture::value_NB_VERSION_PATCH;
inline constexpr auto NB_VERSION_DEV = mwrap_nanobind_capture::value_NB_VERSION_DEV;
}  // namespace mcpplibs::mwrap::nanobind::macros
