// mcpplibs.mwrap.nanobind.stl — nanobind's STL casters.
//
// The standard library headers are included in the global module fragment
// first. Their include guards then make the same includes inside the
// <nanobind/stl/*.h> headers no-ops below, so only the nanobind partial
// specializations of nanobind::detail::type_caster attach to (and are
// exported from) this module. Importing this module therefore makes
// std::string, std::vector<int>, std::optional<int> and friends bindable
// without including any <nanobind/stl/...> header.
module;
#include <nanobind/nanobind.h>
#include <string>
#include <string_view>
#include <vector>
#include <array>
#include <list>
#include <set>
#include <unordered_set>
#include <map>
#include <unordered_map>
#include <utility>
#include <tuple>
#include <optional>
#include <variant>
#include <functional>
#include <memory>
#include <filesystem>
#include <chrono>
#include <complex>

export module mcpplibs.mwrap.nanobind.stl;

export import mcpplibs.mwrap.nanobind._core;

export {
#include <nanobind/stl/string.h>
#include <nanobind/stl/string_view.h>
#include <nanobind/stl/vector.h>
#include <nanobind/stl/array.h>
#include <nanobind/stl/list.h>
#include <nanobind/stl/set.h>
#include <nanobind/stl/unordered_set.h>
#include <nanobind/stl/map.h>
#include <nanobind/stl/unordered_map.h>
#include <nanobind/stl/pair.h>
#include <nanobind/stl/tuple.h>
#include <nanobind/stl/optional.h>
#include <nanobind/stl/variant.h>
#include <nanobind/stl/function.h>
#include <nanobind/stl/shared_ptr.h>
#include <nanobind/stl/unique_ptr.h>
#include <nanobind/stl/filesystem.h>
#include <nanobind/stl/chrono.h>
#include <nanobind/stl/wstring.h>
#include <nanobind/stl/complex.h>
}
