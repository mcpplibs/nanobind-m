// The core module surface, the STL casters, exceptions and literals in one
// embedded interpreter. Python is initialized once, before the first case of
// this UTest and finalized by the guard when its last case ends.
#include <mwrap/nanobind/macros.hpp>  // NB_MODULE cannot come from a module
#include "python_embed.hpp"

import std;
import mcpplibs.mtest;
import mcpplibs.mwrap.nanobind;
import mcpplibs.mwrap.nanobind.stl;

using namespace mcpplibs::mtest;

namespace nb = nanobind;

namespace {

struct Point {
    double x = 0, y = 0;
    double norm() const { return std::sqrt(x * x + y * y); }
};

bool raise_boom() {
    throw nb::value_error("boom");
    return false;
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
    m.def("fail", &raise_boom);
    m.def("with_args", [](int a, int b) { return a - b; }, nb::arg("a"), nb::arg("b") = 1);
    nb::class_<Point>(m, "Point")
        .def(nb::init<>())
        .def(nb::init<double, double>(), nb::arg("x"), nb::arg("y"))
        .def_rw("x", &Point::x)
        .def_rw("y", &Point::y)
        .def("norm", &Point::norm);
}

UTest behavior{"behavior", [] {
    PyImport_AppendInittab("nanobind_behavior", PyInit_nanobind_behavior);
    expect(fatal(nanobind_test::start())) << nanobind_test::start_error;
    struct Guard {
        ~Guard() { nanobind_test::finish(); }
    } guard;

    "python assertions"_test = [] {
        expect(eq(nanobind_test::run(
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
                      "    raise AssertionError('no exception')\n"),
                  0));
    };

    "cpp casts and stl"_test = [] {
        nb::module_ mod = nb::module_::import_("nanobind_behavior");
        expect(eq(nb::cast<int>(mod.attr("twice")(nb::int_(21))), 42));
        int parsed = 0;
        expect(nb::try_cast<int>(nb::int_(7), parsed));
        expect(eq(parsed, 7));
        expect(!nb::try_cast<int>(nb::str("no"), parsed));
        nb::list values;
        values.append(nb::int_(1));
        values.append(nb::int_(2));
        expect(eq(nb::cast<std::vector<int>>(values), std::vector<int>{1, 2}));
        expect(eq(nb::len(values), 2u));
        expect(eq(std::string(nb::repr(nb::str("x")).c_str()), std::string("'x'")));
        expect(nb::isinstance(values, nb::list().type()));
        expect(throws<nb::cast_error>([] { (void) nb::cast<int>(nb::str("not an int")); }));
    };

    "cpp exceptions"_test = [] {
        nb::module_ mod = nb::module_::import_("nanobind_behavior");
        bool matched = false;
        try {
            mod.attr("fail")();
        } catch (nb::python_error& error) {
            matched = error.matches(PyExc_ValueError);
            error.restore();
            PyErr_Clear();
        }
        expect(matched);
    };
}};
