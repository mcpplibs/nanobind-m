// Embedded-Python start-up shared by this package's tests.
//
// These two includes are the hard requirement: the embedded interpreter uses
// the CPython C API (PyConfig, Py_InitializeFromConfig, PyRun_SimpleString,
// Py_Finalize), which nanobind does not re-export, and <python_sdk.h> is the
// header build.mcpp writes for the selected SDK's home. Everything else comes
// from import std in the test.
#pragma once
#include <Python.h>
#include <python_sdk.h>

namespace nanobind_test {

inline const char* start_error = nullptr;

inline bool start() {
    PyConfig config;
    PyConfig_InitPythonConfig(&config);
#if defined(_WIN32)
    // PyConfig_SetString takes wchar_t*, so decode the UTF-8 macro first.
    wchar_t* wide = Py_DecodeLocale(MCPP_PYTHON_HOME, nullptr);
    PyStatus status = wide ? PyConfig_SetString(&config, &config.home, wide)
                           : PyStatus_Error("cannot decode MCPP_PYTHON_HOME");
    PyMem_RawFree(wide);
#else
    PyStatus status = PyConfig_SetBytesString(&config, &config.home, MCPP_PYTHON_HOME);
#endif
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
