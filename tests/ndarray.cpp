// The ndarray submodule: construct a typed view in C++, export it through the
// module's caster, and read it back through a bound function. No NumPy is
// needed; DLPack and the buffer are the contract.
#include <mwrap/nanobind/macros.hpp>
#include "python_embed.hpp"

#include <cmath>
#include <cstdio>
#include <vector>

import std;
import mcpplibs.mwrap.nanobind;
import mcpplibs.mwrap.nanobind.ndarray;

namespace nb = nanobind;

static_assert(nb::c_contig::value == 'C');
static_assert(nb::f_contig::value == 'F');
static_assert(nb::device::cpu::value == 1);
static_assert(nb::numpy::value == 1);
static_assert(nb::dtype<float>().bits == 32);
static_assert(nb::dtype<double>().bits == 64);

namespace {

int failures = 0;

void check(bool condition, const char* what) {
    if (!condition) {
        std::fprintf(stderr, "FAILED: %s\n", what);
        ++failures;
    }
}

}  // namespace

NB_MODULE(nanobind_ndarray, m) {
    m.def("sum", [](nb::ndarray<const float, nb::ndim<1>> array) {
        float sum = 0;
        for (size_t i = 0; i < array.shape(0); ++i) sum += array(i);
        return sum;
    });
    m.def("shape", [](nb::ndarray<const float, nb::ndim<1>> array) { return array.shape(0); });
}

int main() {
    PyImport_AppendInittab("nanobind_ndarray", PyInit_nanobind_ndarray);
    if (!nanobind_test::start())
        return 1;

    try {
        std::vector<float> data{1.0f, 2.0f, 3.0f};
        nb::ndarray<const float, nb::ndim<1>> array(data.data(), {data.size()}, nb::none());
        check(array.ndim() == 1 && array.shape(0) == 3, "native ndarray shape");
        check(array.dtype().bits == 32, "native ndarray dtype");
        check(array.device_type() == nb::device::cpu::value, "native ndarray device");

        nb::module_ mod = nb::module_::import_("nanobind_ndarray");
        // No NumPy is required: the Python side supplies a buffer through the
        // standard library's array.array, and nanobind's ndarray caster reads it.
        nb::module_ array_module = nb::module_::import_("array");
        nb::object python_array = array_module.attr("array")(
            nb::str("f"), nb::make_tuple(nb::float_(1.0), nb::float_(2.0), nb::float_(3.0)));
        check(nb::cast<float>(mod.attr("sum")(python_array)) == 6.0f, "ndarray from Python buffer");
        check(nb::cast<size_t>(mod.attr("shape")(python_array)) == 3, "ndarray shape from Python buffer");
        const auto roundtrip = nb::cast<nb::ndarray<const float, nb::ndim<1>>>(python_array);
        check(roundtrip.ndim() == 1 && roundtrip.shape(0) == 3, "ndarray cast back to C++");
    } catch (const std::exception& error) {
        std::fprintf(stderr, "C++ check failed: %s\n", error.what());
        ++failures;
    }

    nanobind_test::finish();
    return failures == 0 ? 0 : 1;
}
