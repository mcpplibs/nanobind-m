// Embedded-Python start-up shared by this package's tests.
//
// This module is private to the `tests` feature: it is not in [modules]
// exports and is never part of a default build. The global module fragment
// wraps the CPython C API (PyConfig, Py_InitializeFromConfig,
// PyRun_SimpleString, Py_Finalize), which nanobind does not re-export, and
// <python_sdk.h>, which build.mcpp writes for the selected SDK's home.
module;
#include <Python.h>
#include <python_sdk.h>

export module nanobind_test.embed;

export namespace nanobind_test {

inline const char* start_error = nullptr;

inline bool start() {
    PyConfig config;
    PyConfig_InitPythonConfig(&config);
    PyStatus status = PyConfig_SetBytesString(&config, &config.home, MCPP_PYTHON_HOME);
    if (!PyStatus_Exception(status)) {
        config.parse_argv = 0;
        config.install_signal_handlers = 0;
        status = Py_InitializeFromConfig(&config);
    }
    PyConfig_Clear(&config);
    if (PyStatus_Exception(status)) {
        start_error = status.err_msg ? status.err_msg : "unknown PyStatus";
        return false;
    }
    return true;
}

inline int run(const char* source) {
    return PyRun_SimpleString(source);
}

inline void finish() {
    if (Py_IsInitialized()) {
        if (PyErr_Occurred())
            PyErr_Print();
        Py_Finalize();
    }
}

}  // namespace nanobind_test
