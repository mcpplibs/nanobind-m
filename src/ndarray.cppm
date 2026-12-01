// mcpplibs.mwrap.nanobind.ndarray — <nanobind/ndarray.h>: ndarray, DLPack
// types, contiguity/device/framework tags and the dtype() query, under their
// upstream names.
module;
#include <nanobind/nanobind.h>
// <nanobind/ndarray.h> is included inside the export block below. Its own
// <initializer_list> must already belong to the global module, or the standard
// declaration would attach to this module and conflict with import std; keep
// this include here for that reason.
#include <initializer_list>
#include <nanobind/ndarray.h>

export module mcpplibs.mwrap.nanobind.ndarray;

export import mcpplibs.mwrap.nanobind._core;

export namespace nanobind {

using ::nanobind::ndarray;
using ::nanobind::ndarray_view;
using ::nanobind::ndarray_check;
using ::nanobind::ro;
using ::nanobind::shape;
using ::nanobind::ndim;
using ::nanobind::dtype;

using ::nanobind::c_contig;
using ::nanobind::f_contig;
using ::nanobind::any_contig;

using ::nanobind::no_framework;
using ::nanobind::numpy;
using ::nanobind::pytorch;
using ::nanobind::tensorflow;
using ::nanobind::jax;
using ::nanobind::cupy;
using ::nanobind::memview;
using ::nanobind::array_api;
using ::nanobind::mlx;

namespace dlpack {
using ::nanobind::dlpack::dtype_code;
using ::nanobind::dlpack::device;
using ::nanobind::dlpack::dtype;
using ::nanobind::dlpack::dltensor;
}  // namespace dlpack

namespace device {
using ::nanobind::device::none;
using ::nanobind::device::cpu;
using ::nanobind::device::cuda;
using ::nanobind::device::cuda_host;
using ::nanobind::device::opencl;
using ::nanobind::device::vulkan;
using ::nanobind::device::metal;
using ::nanobind::device::rocm;
using ::nanobind::device::rocm_host;
using ::nanobind::device::cuda_managed;
using ::nanobind::device::oneapi;
}  // namespace device

}  // namespace nanobind
