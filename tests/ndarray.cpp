// The ndarray submodule: native views and the Python buffer protocol. NumPy is
// not required; the Python side supplies a standard array.array buffer.
#include <mwrap/nanobind/macros.hpp>  // NB_MODULE cannot come from a module

import std;
import nanobind_test.embed;
import mcpplibs.mtest;
import mcpplibs.mwrap.nanobind;
import mcpplibs.mwrap.nanobind.ndarray;

using namespace mcpplibs::mtest;
namespace nb = nanobind;

static_assert(nb::c_contig::value == 'C');
static_assert(nb::f_contig::value == 'F');
static_assert(nb::device::cpu::value == 1);
static_assert(nb::numpy::value == 1);
static_assert(nb::dtype<float>().bits == 32);
static_assert(nb::dtype<double>().bits == 64);

NB_MODULE(nanobind_ndarray, m) {
    m.def("sum", [](nb::ndarray<const float, nb::ndim<1>> array) {
        float sum = 0;
        for (size_t i = 0; i < array.shape(0); ++i) sum += array(i);
        return sum;
    });
    m.def("shape", [](nb::ndarray<const float, nb::ndim<1>> array) { return array.shape(0); });
}

UTest ndarray{"ndarray", [] {
    PyImport_AppendInittab("nanobind_ndarray", PyInit_nanobind_ndarray);
    expect(fatal(nanobind_test::start())) << nanobind_test::start_error;
    struct Guard {
        ~Guard() { nanobind_test::finish(); }
    } guard;

    "native view"_test = [] {
        std::vector<float> data{1.0f, 2.0f, 3.0f};
        nb::ndarray<const float, nb::ndim<1>> array(data.data(), {data.size()}, nb::none());
        expect(eq(array.ndim(), 1u));
        expect(eq(array.shape(0), 3u));
        expect(eq(array.dtype().bits, 32u));
        expect(eq(array.device_type(), nb::device::cpu::value));
    };

    "python buffer"_test = [] {
        nb::module_ mod = nb::module_::import_("nanobind_ndarray");
        nb::module_ array_module = nb::module_::import_("array");
        nb::object python_array = array_module.attr("array")(
            nb::str("f"), nb::make_tuple(nb::float_(1.0), nb::float_(2.0), nb::float_(3.0)));
        expect(eq(nb::cast<float>(mod.attr("sum")(python_array)), 6.0f));
        expect(eq(nb::cast<size_t>(mod.attr("shape")(python_array)), 3u));
        const auto roundtrip = nb::cast<nb::ndarray<const float, nb::ndim<1>>>(python_array);
        expect(eq(roundtrip.ndim(), 1u));
        expect(eq(roundtrip.shape(0), 3u));
    };
}};
