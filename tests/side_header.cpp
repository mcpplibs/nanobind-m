// The side header and the import in one translation unit: every include comes
// first, then the named-module imports (the order GCC requires), and the
// macros NB_MODULE, NB_TRAMPOLINE, NB_OVERRIDE and NB_MAKE_OPAQUE work beside
// the imported entities.
#include <mwrap/nanobind/macros.hpp>
#include "python_embed.hpp"

#include <cstdio>
#include <string>

import std;
import mcpplibs.mwrap.nanobind;
import mcpplibs.mwrap.nanobind.stl;

namespace nb = nanobind;

namespace {

struct Animal {
    virtual ~Animal() = default;
    virtual std::string speak() const { return "animal"; }
};

struct PyAnimal : Animal {
    NB_TRAMPOLINE(Animal);
    std::string speak() const override {
        NB_OVERRIDE(speak);
    }
};

}  // namespace

struct Opaque {
    int value = 7;
};
NB_MAKE_OPAQUE(Opaque);

namespace {
int failures = 0;

void check(bool condition, const char* what) {
    if (!condition) {
        std::fprintf(stderr, "FAILED: %s\n", what);
        ++failures;
    }
}

}  // namespace

NB_MODULE(nanobind_side_header, m) {
    nb::class_<Animal, PyAnimal>(m, "Animal")
        .def(nb::init<>())
        .def("speak", &Animal::speak);
    m.def("speak_of", [](const Animal& animal) { return animal.speak(); });
    m.def("name", [] { return std::string("side-header"); });
}

int main() {
    PyImport_AppendInittab("nanobind_side_header", PyInit_nanobind_side_header);
    if (!nanobind_test::start())
        return 1;

    const int py = nanobind_test::run(
        "import nanobind_side_header as s\n"
        "assert s.name() == 'side-header'\n"
        "assert s.Animal().speak() == 'animal'\n"
        "class Dog(s.Animal):\n"
        "    def speak(self): return 'woof'\n"
        "d = Dog()\n"
        "assert d.speak() == 'woof'\n"
        "assert s.speak_of(d) == 'woof'\n");
    check(py == 0, "Python trampoline assertions");

    nanobind_test::finish();
    return failures == 0 ? 0 : 1;
}
