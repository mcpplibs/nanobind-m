// Embedded-Python start-up shared by this package's tests. build.mcpp writes
// <python_sdk.h> only for the `tests` test feature; it names the payload's
// home so the interpreter finds its standard library after relocation.
#pragma once
#include <Python.h>
#include <python_sdk.h>

#include <cstdio>
#if defined(_WIN32)
#include <filesystem>
#endif

namespace nanobind_test {

inline bool start() {
    PyConfig config;
    PyConfig_InitPythonConfig(&config);
#if defined(_WIN32)
    const auto wide = std::filesystem::path(MCPP_PYTHON_HOME).wstring();
    PyStatus status = PyConfig_SetString(&config, &config.home, wide.c_str());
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
        std::fprintf(stderr, "cannot initialize Python: %s\n",
                     status.err_msg ? status.err_msg : "unknown PyStatus");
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
