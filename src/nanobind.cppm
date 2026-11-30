// mcpplibs.mwrap.nanobind — nanobind 3.1.0 as a C++ module.
//
// The public root re-exports the core API, the version constants, the STL
// casters and ndarray support. The operators module is separate: on GCC 16 a
// translation unit that both uses a class_ and expands one of its operator
// templates currently trips a debug-info ICE, so a user of the core API does
// not import it implicitly.
export module mcpplibs.mwrap.nanobind;

export import mcpplibs.mwrap.nanobind._core;
export import mcpplibs.mwrap.nanobind.macros;
export import mcpplibs.mwrap.nanobind.stl;
export import mcpplibs.mwrap.nanobind.ndarray;
