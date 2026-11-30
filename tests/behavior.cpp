// The core module surface, the STL casters, exceptions and the mapped
// version macros in one embedded interpreter.
#include <mwrap/nanobind/macros.hpp>
#include "python_embed.hpp"

#include <cmath>
#include <cstdio>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

import std;
import mcpplibs.mwrap.nanobind;
import mcpplibs.mwrap.nanobind.macros;
import mcpplibs.mwrap.nanobind.stl;

// The mapped constants below are names of live macros here; set the macros
// aside after NB_MODULE and the header have been read.
#undef NB_VERSION_MAJOR
#undef NB_VERSION_MINOR
#undef NB_VERSION_PATCH
#undef NB_VERSION_DEV

namespace nb = nanobind;
namespace m = mcpplibs::mwrap::nanobind::macros;

static_assert(m::NB_VERSION_MAJOR == 3);
static_assert(m::NB_VERSION_MINOR == 1);
static_assert(m::NB_VERSION_PATCH == 0);
static_assert(m::NB_VERSION_DEV == 0);

namespace {

struct Point {
    double x = 0, y = 0;
    double norm() const { return std::sqrt(x * x + y * y); }
};

bool fail() {
    throw nb::value_error("boom");
    return false;
}

int failures = 0;

void check(bool condition, const char* what) {
    if (!condition) {
        std::fprintf(stderr, "FAILED: %s\n", what);
        ++failures;
    }
}

}  // namespace

NB_MODULE(nanobind_behavior, m) {
    m.def("twice", [](int value) { return value * 2; });
    m.def("greet", [](const std::string& name) { return "hello, " + name; });
    m.def("total", [](const std::vector<int>& values) {
        int sum = 0;
        for (int value : values) sum += value;
        return sum;
    });
    m.def("or_default", [](std::optional<int> value) { return value.value_or(42); });
    m.def("lookup", [](const std::unordered_map<std::string, int>& values) {
        const auto found = values.find("answer");
        return found == values.end() ? -1 : found->second;
    });
    m.def("fail", &fail);
    m.def("with_args", [](int a, int b) { return a - b; }, nb::arg("a"), nb::arg("b") = 1);
    nb::class_<Point>(m, "Point")
        .def(nb::init<>())
        .def(nb::init<double, double>(), nb::arg("x"), nb::arg("y"))
        .def_rw("x", &Point::x)
        .def_rw("y", &Point::y)
        .def("norm", &Point::norm);
}

int main() {
    PyImport_AppendInittab("nanobind_behavior", PyInit_nanobind_behavior);
    if (!nanobind_test::start())
        return 1;

    const int py = nanobind_test::run(
        "import nanobind_behavior as b\n"
        "assert b.twice(21) == 42\n"
        "assert b.greet('world') == 'hello, world'\n"
        "assert b.total([1, 2, 3, 4]) == 10\n"
        "assert b.or_default(None) == 42 and b.or_default(7) == 7\n"
        "assert b.lookup({'answer': 42}) == 42 and b.lookup({}) == -1\n"
        "assert b.with_args(10) == 9 and b.with_args(10, 4) == 6\n"
        "p = b.Point(3, 4)\n"
        "assert abs(p.norm() - 5.0) < 1e-12 and p.x == 3 and p.y == 4\n"
        "try:\n"
        "    b.fail()\n"
        "except ValueError as e:\n"
        "    assert str(e) == 'boom'\n"
        "else:\n"
        "    raise AssertionError('no exception')\n");
    check(py == 0, "Python assertions");

    // C++ side: cast, try_cast, len/repr, and a Python exception reaching C++.
    try {
        nb::module_ mod = nb::module_::import_("nanobind_behavior");
        check(nb::cast<int>(mod.attr("twice")(nb::int_(21))) == 42, "call through nb::object");
        int parsed = 0;
        check(nb::try_cast<int>(nb::int_(7), parsed) && parsed == 7, "try_cast succeeds");
        check(!nb::try_cast<int>(nb::str("no"), parsed), "try_cast refuses a str");
        nb::list values;
        values.append(nb::int_(1));
        values.append(nb::int_(2));
        const auto as_vector = nb::cast<std::vector<int>>(values);
        check(as_vector == std::vector<int>{1, 2}, "stl caster from Python list");
        check(nb::len(values) == 2, "nb::len");
        check(std::string(nb::repr(nb::str("x")).c_str()) == "'x'", "nb::repr");
        check(nb::isinstance(values, nb::list().type()), "nb::isinstance");
        try {
            mod.attr("fail")();
            check(false, "python_error expected");
        } catch (nb::python_error& error) {
            check(error.matches(PyExc_ValueError), "python_error matches ValueError");
            error.restore();
            PyErr_Clear();
        }
        try {
            (void) nb::cast<int>(nb::str("not an int"));
            check(false, "cast_error expected");
        } catch (const nb::cast_error&) {
        }
    } catch (const std::exception& error) {
        std::fprintf(stderr, "C++ check failed: %s\n", error.what());
        ++failures;
    }

    nanobind_test::finish();
    return failures == 0 ? 0 : 1;
}
