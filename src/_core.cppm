// mcpplibs.mwrap.nanobind._core — the root API unit behind the public root.
//
// Every exported name is the upstream entity of <nanobind/nanobind.h>,
// unchanged, in the nanobind namespace where upstream declares it. The
// implementation is compat.nanobind 3.1.0; this package compiles the runtime
// unit from the forwarder that package generates. Macros are in
// mcpplibs.mwrap.nanobind.macros and <mwrap/nanobind/macros.hpp>.
module;
#include <nanobind/nanobind.h>

export module mcpplibs.mwrap.nanobind._core;

export namespace nanobind {

// ── objects and handles ──────────────────────────────────────────────────
using ::nanobind::handle;
using ::nanobind::object;
using ::nanobind::borrow;
using ::nanobind::steal;

using ::nanobind::none;
using ::nanobind::ellipsis;
using ::nanobind::not_implemented;
using ::nanobind::bool_;
using ::nanobind::int_;
using ::nanobind::float_;
using ::nanobind::str;
using ::nanobind::bytes;
using ::nanobind::bytearray;
using ::nanobind::tuple;
using ::nanobind::list;
using ::nanobind::dict;
using ::nanobind::set;
using ::nanobind::frozenset;
using ::nanobind::slice;
using ::nanobind::capsule;
using ::nanobind::type_object;
using ::nanobind::type_object_t;
using ::nanobind::callable;
using ::nanobind::iterable;
using ::nanobind::iterator;
using ::nanobind::sequence;
using ::nanobind::mapping;
using ::nanobind::module_;
using ::nanobind::weakref;
using ::nanobind::memoryview;
using ::nanobind::args;
using ::nanobind::kwargs;
using ::nanobind::fallback;
using ::nanobind::typed;
using ::nanobind::pointer_and_handle;
using ::nanobind::builder;
using ::nanobind::tuple_builder;
using ::nanobind::list_builder;

// ── binding, classes and functions ───────────────────────────────────────
using ::nanobind::class_;
using ::nanobind::enum_;
using ::nanobind::init;
using ::nanobind::init_implicit;
using ::nanobind::new_;
using ::nanobind::cpp_function;
using ::nanobind::cpp_function_def;
using ::nanobind::def_visitor;
using ::nanobind::for_getter;
using ::nanobind::for_setter;

using ::nanobind::arg;
using ::nanobind::arg_t;
using ::nanobind::arg_v;
using ::nanobind::arg_v_t;
using ::nanobind::arg_locked;
using ::nanobind::arg_locked_v;
using ::nanobind::scope;
using ::nanobind::name;
using ::nanobind::sig;
using ::nanobind::call_guard;
using ::nanobind::call_policy;
using ::nanobind::dynamic_attr;
using ::nanobind::is_weak_referenceable;
using ::nanobind::is_method;
using ::nanobind::is_implicit;
using ::nanobind::is_operator;
using ::nanobind::is_arithmetic;
using ::nanobind::is_flag;
using ::nanobind::is_str;
using ::nanobind::is_final;
using ::nanobind::is_generic;
using ::nanobind::kw_only;
using ::nanobind::lock_self;
using ::nanobind::never_destruct;
using ::nanobind::pooled;
using ::nanobind::keep_alive;
using ::nanobind::supplement;
using ::nanobind::intrusive_ptr;
using ::nanobind::is_getter;
using ::nanobind::type_slots;
using ::nanobind::type_slots_callback;
using ::nanobind::rv_policy;
using ::nanobind::exception_type;

// ── conversion and utilities ─────────────────────────────────────────────
using ::nanobind::cast;
using ::nanobind::try_cast;
using ::nanobind::find;
using ::nanobind::make_tuple;
using ::nanobind::isinstance;
using ::nanobind::issubclass;
using ::nanobind::hasattr;
using ::nanobind::getattr;
using ::nanobind::setattr;
using ::nanobind::delattr;
using ::nanobind::len;
using ::nanobind::repr;
using ::nanobind::print;
using ::nanobind::iter;
using ::nanobind::hash;
using ::nanobind::type;
using ::nanobind::type_name;
using ::nanobind::is_alive;
using ::nanobind::globals;
using ::nanobind::builtins;
using ::nanobind::register_module;
using ::nanobind::implicitly_convertible;
using ::nanobind::set_leak_warnings;
using ::nanobind::set_implicit_cast_warnings;
using ::nanobind::leak_warnings;
using ::nanobind::implicit_cast_warnings;

using ::nanobind::gil_scoped_acquire;
using ::nanobind::gil_scoped_release;
using ::nanobind::ft_mutex;
using ::nanobind::ft_lock_guard;
using ::nanobind::ft_object_guard;
using ::nanobind::ft_object2_guard;
using ::nanobind::error_scope;

// ── exceptions ───────────────────────────────────────────────────────────
namespace NB_BACKEND_ABI_NS {
using ::nanobind::NB_BACKEND_ABI_NS::python_error;
using ::nanobind::NB_BACKEND_ABI_NS::builtin_exception;
}
using ::nanobind::cast_error;
using ::nanobind::exception;
using ::nanobind::stop_iteration;
using ::nanobind::index_error;
using ::nanobind::key_error;
using ::nanobind::value_error;
using ::nanobind::type_error;
using ::nanobind::buffer_error;
using ::nanobind::import_error;
using ::nanobind::attribute_error;
using ::nanobind::next_overload;
using ::nanobind::raise;
using ::nanobind::raise_from;
using ::nanobind::chain_error;
using ::nanobind::raise_type_error;
using ::nanobind::register_exception_translator;

// ── literals (a named module can export the operator itself) ─────────────
namespace literals {
using ::nanobind::literals::operator""_a;
using ::nanobind::literals::operator""_s;
}

}  // namespace nanobind
