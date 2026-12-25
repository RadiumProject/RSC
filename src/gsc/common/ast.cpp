// Copyright 2026 xensik. All rights reserved.
//
// Use of this source code is governed by a GNU GPLv3 license
// that can be found in the LICENSE file.

#include "xsk/stdinc.hpp"
#include "xsk/gsc/common/location.hpp"
#include "xsk/gsc/common/ast.hpp"

namespace xsk::gsc
{

expr::expr(type t, location const& loc) : node{ t, loc } {}

template<typename T>
auto expr::is() const -> bool
{
    static_assert(std::is_same_v<T, expr>, "invalid test");
}

template<typename T>
auto expr::as() const -> T const&
{
    static_assert(std::is_same_v<T, expr>, "invalid cast");
}

template<typename T>
auto expr::as() -> T&
{
    static_assert(std::is_same_v<T, expr>, "invalid cast");
}

call::call(node::type t, location const& loc) : expr{ t, loc } {}

template<typename T>
auto call::is() const -> bool
{
    static_assert(std::is_same_v<T, call>, "invalid test");
}

template<typename T>
auto call::as() const -> T const&
{
    static_assert(std::is_same_v<T, call>, "invalid cast");
}

template<typename T>
auto call::as() -> T&
{
    static_assert(std::is_same_v<T, call>, "invalid cast");
}

stmt::stmt(type t, location const& loc) : node{ t, loc } {}

template<typename T>
auto stmt::is() const -> bool
{
    static_assert(std::is_same_v<T, stmt>, "invalid test");
}

template<typename T>
auto stmt::as() const -> T const&
{
    static_assert(std::is_same_v<T, stmt>, "invalid cast");
}

template<typename T>
auto stmt::as() -> T&
{
    static_assert(std::is_same_v<T, stmt>, "invalid cast");
}

decl::decl(type t, location const& loc) : node{ t, loc } {}

template<typename T>
auto decl::is() const -> bool
{
    static_assert(std::is_same_v<T, decl>, "invalid test");
}

template<typename T>
auto decl::as() const -> T const&
{
    static_assert(std::is_same_v<T, decl>, "invalid cast");
}

template<typename T>
auto decl::as() -> T&
{
    static_assert(std::is_same_v<T, decl>, "invalid cast");
}

#define XSK_GSC_EXPR_IS(expr_type)                                 \
    template<>                                                     \
    auto expr::is<gsc::expr_type>() const -> bool                  \
    {                                                              \
        return kind() == type::expr_type;                          \
    }                                                              \
                                                                   \
    template<>                                                     \
    auto expr::as<gsc::expr_type>() -> gsc::expr_type&             \
    {                                                              \
        return static_cast<gsc::expr_type&>(*this);                \
    }                                                              \
                                                                   \
    template<>                                                     \
    auto expr::as<gsc::expr_type>() const -> gsc::expr_type const& \
    {                                                              \
        return static_cast<gsc::expr_type const&>(*this);          \
    }

#define XSK_GSC_CALL_IS(expr_type)                                 \
    template<>                                                     \
    auto call::is<gsc::expr_type>() const -> bool                  \
    {                                                              \
        return kind() == node::type::expr_type;                    \
    }                                                              \
                                                                   \
    template<>                                                     \
    auto call::as<gsc::expr_type>() -> gsc::expr_type&             \
    {                                                              \
        return static_cast<gsc::expr_type&>(*this);                \
    }                                                              \
                                                                   \
    template<>                                                     \
    auto call::as<gsc::expr_type>() const -> gsc::expr_type const& \
    {                                                              \
        return static_cast<gsc::expr_type const&>(*this);          \
    }

#define XSK_GSC_STMT_IS(expr_type)                                 \
    template<>                                                     \
    auto stmt::is<gsc::expr_type>() const -> bool                  \
    {                                                              \
        return kind() == type::expr_type;                          \
    }                                                              \
                                                                   \
    template<>                                                     \
    auto stmt::as<gsc::expr_type>() -> gsc::expr_type&             \
    {                                                              \
        return static_cast<gsc::expr_type&>(*this);                \
    }                                                              \
                                                                   \
    template<>                                                     \
    auto stmt::as<gsc::expr_type>() const -> gsc::expr_type const& \
    {                                                              \
        return static_cast<gsc::expr_type const&>(*this);          \
    }

#define XSK_GSC_DECL_IS(expr_type)                                 \
    template<>                                                     \
    auto decl::is<gsc::expr_type>() const -> bool                  \
    {                                                              \
        return kind() == type::expr_type;                          \
    }                                                              \
                                                                   \
    template<>                                                     \
    auto decl::as<gsc::expr_type>() -> gsc::expr_type&             \
    {                                                              \
        return static_cast<gsc::expr_type&>(*this);                \
    }                                                              \
                                                                   \
    template<>                                                     \
    auto decl::as<gsc::expr_type>() const -> gsc::expr_type const& \
    {                                                              \
        return static_cast<gsc::expr_type const&>(*this);          \
    }

XSK_GSC_EXPR_IS(expr_empty)
XSK_GSC_EXPR_IS(expr_true)
XSK_GSC_EXPR_IS(expr_false)
XSK_GSC_EXPR_IS(expr_integer)
XSK_GSC_EXPR_IS(expr_float)
XSK_GSC_EXPR_IS(expr_vector)
XSK_GSC_EXPR_IS(expr_string)
XSK_GSC_EXPR_IS(expr_istring)
XSK_GSC_EXPR_IS(expr_path)
XSK_GSC_EXPR_IS(expr_identifier)
XSK_GSC_EXPR_IS(expr_animtree)
XSK_GSC_EXPR_IS(expr_animation)
XSK_GSC_EXPR_IS(expr_level)
XSK_GSC_EXPR_IS(expr_anim)
XSK_GSC_EXPR_IS(expr_self)
XSK_GSC_EXPR_IS(expr_game)
XSK_GSC_EXPR_IS(expr_undefined)
XSK_GSC_EXPR_IS(expr_empty_array)
XSK_GSC_EXPR_IS(expr_thisthread)
XSK_GSC_EXPR_IS(expr_paren)
XSK_GSC_EXPR_IS(expr_size)
XSK_GSC_EXPR_IS(expr_field)
XSK_GSC_EXPR_IS(expr_array)
XSK_GSC_EXPR_IS(expr_tuple)
XSK_GSC_EXPR_IS(expr_reference)
XSK_GSC_EXPR_IS(expr_arguments)
XSK_GSC_EXPR_IS(expr_parameters)
XSK_GSC_EXPR_IS(expr_add_array)
XSK_GSC_EXPR_IS(expr_pointer)
XSK_GSC_EXPR_IS(expr_function)
XSK_GSC_EXPR_IS(expr_method)
XSK_GSC_EXPR_IS(expr_call)
XSK_GSC_EXPR_IS(expr_complement)
XSK_GSC_EXPR_IS(expr_negate)
XSK_GSC_EXPR_IS(expr_not)
XSK_GSC_EXPR_IS(expr_binary)
XSK_GSC_EXPR_IS(expr_ternary)
XSK_GSC_EXPR_IS(expr_increment)
XSK_GSC_EXPR_IS(expr_decrement)
XSK_GSC_EXPR_IS(expr_assign)

XSK_GSC_CALL_IS(expr_pointer)
XSK_GSC_CALL_IS(expr_function)

XSK_GSC_STMT_IS(stmt_list)
XSK_GSC_STMT_IS(stmt_comp)
XSK_GSC_STMT_IS(stmt_dev)
XSK_GSC_STMT_IS(stmt_expr)
XSK_GSC_STMT_IS(stmt_endon)
XSK_GSC_STMT_IS(stmt_notify)
XSK_GSC_STMT_IS(stmt_wait)
XSK_GSC_STMT_IS(stmt_waittill)
XSK_GSC_STMT_IS(stmt_waittillmatch)
XSK_GSC_STMT_IS(stmt_waittillframeend)
XSK_GSC_STMT_IS(stmt_waitframe)
XSK_GSC_STMT_IS(stmt_if)
XSK_GSC_STMT_IS(stmt_ifelse)
XSK_GSC_STMT_IS(stmt_while)
XSK_GSC_STMT_IS(stmt_dowhile)
XSK_GSC_STMT_IS(stmt_for)
XSK_GSC_STMT_IS(stmt_foreach)
XSK_GSC_STMT_IS(stmt_switch)
XSK_GSC_STMT_IS(stmt_case)
XSK_GSC_STMT_IS(stmt_default)
XSK_GSC_STMT_IS(stmt_break)
XSK_GSC_STMT_IS(stmt_continue)
XSK_GSC_STMT_IS(stmt_return)
XSK_GSC_STMT_IS(stmt_breakpoint)
XSK_GSC_STMT_IS(stmt_prof_begin)
XSK_GSC_STMT_IS(stmt_prof_end)
XSK_GSC_STMT_IS(stmt_assert)
XSK_GSC_STMT_IS(stmt_assertex)
XSK_GSC_STMT_IS(stmt_assertmsg)

XSK_GSC_DECL_IS(decl_function)
XSK_GSC_DECL_IS(decl_constant)
XSK_GSC_DECL_IS(decl_usingtree)
XSK_GSC_DECL_IS(decl_dev_begin)
XSK_GSC_DECL_IS(decl_dev_end)

expr_empty::expr_empty(location const& loc) : expr{ type::expr_empty, loc }
{
}

expr_true::expr_true(location const& loc) : expr{ type::expr_true, loc }
{
}

expr_false::expr_false(location const& loc) : expr{ type::expr_false, loc }
{
}

expr_integer::expr_integer(location const& loc, std::string value) : expr{ type::expr_integer, loc }, value{ std::move(value) }
{
}

expr_float::expr_float(location const& loc, std::string value) : expr{ type::expr_float, loc }, value{ std::move(value) }
{
}

expr_vector::expr_vector(location const& loc, expr::ptr x, expr::ptr y, expr::ptr z) : expr{ type::expr_vector, loc }, x{ std::move(x) }, y{ std::move(y) }, z{ std::move(z) }
{
}

expr_string::expr_string(location const& loc, const std::string& value) : expr{ type::expr_string, loc }, value{ value }
{
}

expr_istring::expr_istring(location const& loc, std::string value) : expr{ type::expr_istring, loc }, value{ std::move(value) }
{
}

expr_path::expr_path(location const& loc) : expr{ type::expr_path, loc }
{
}

expr_path::expr_path(location const& loc, std::string const& value) : expr{ type::expr_path, loc }, value{ value }
{
}

expr_identifier::expr_identifier(location const& loc, std::string const& value) : expr{ type::expr_identifier, loc }, value{ value }
{
}

expr_animtree::expr_animtree(location const& loc) : expr{ type::expr_animtree, loc }
{
}

expr_animation::expr_animation(location const& loc, std::string const& value) : expr{ type::expr_animation, loc }, value{ value }
{
}

expr_level::expr_level(location const& loc) : expr{ type::expr_level, loc }
{
}

expr_anim::expr_anim(location const& loc) : expr{ type::expr_anim, loc }
{
}

expr_self::expr_self(location const& loc) : expr{ type::expr_self, loc }
{
}

expr_game::expr_game(location const& loc) : expr{ type::expr_game, loc }
{
}

expr_undefined::expr_undefined(location const& loc) : expr{ type::expr_undefined, loc }
{
}

expr_empty_array::expr_empty_array(location const& loc) : expr{ type::expr_empty_array, loc }
{
}

expr_thisthread::expr_thisthread(location const& loc) : expr{ type::expr_thisthread, loc }
{
}

expr_paren::expr_paren(location const& loc, expr::ptr value) : expr{ type::expr_paren, loc }, value{ std::move(value) }
{
}

expr_size::expr_size(location const& loc, expr::ptr obj) : expr{ type::expr_size, loc }, obj{ std::move(obj) }
{
}

expr_field::expr_field(location const& loc, expr::ptr obj, expr_identifier::ptr field) : expr{ type::expr_field, loc }, obj{ std::move(obj) }, field{ std::move(field) }
{
}

expr_array::expr_array(location const& loc, expr::ptr obj, expr::ptr key) : expr{ type::expr_array, loc }, obj{ std::move(obj) }, key{ std::move(key) }
{
}

expr_tuple::expr_tuple(location const& loc) : expr{ type::expr_tuple, loc }
{
}

expr_reference::expr_reference(location const& loc, expr_path::ptr path, expr_identifier::ptr name) : expr{ type::expr_reference, loc }, path{ std::move(path) }, name{ std::move(name) }
{
}

expr_arguments::expr_arguments(location const& loc) : expr{ type::expr_arguments, loc }
{
}

expr_parameters::expr_parameters(location const& loc) : expr{ type::expr_parameters, loc }
{
}

expr_add_array::expr_add_array(location const& loc, expr_arguments::ptr args) : expr{ type::expr_add_array, loc }, args{ std::move(args) }
{
}

expr_pointer::expr_pointer(location const& loc, expr::ptr func, expr_arguments::ptr args, call::mode mode) : call{ node::type::expr_pointer, loc }, func{ std::move(func) }, args{ std::move(args) }, mode{ mode }
{
}

expr_function::expr_function(location const& loc, expr_path::ptr path, expr_identifier::ptr name, expr_arguments::ptr args, call::mode mode) : call{ node::type::expr_function, loc }, path{ std::move(path) }, name{ std::move(name) }, args{ std::move(args) }, mode{ mode }
{
}

expr_method::expr_method(location const& loc, expr::ptr obj, call::ptr value) : expr{ type::expr_method, loc }, obj{ std::move(obj) }, value{ std::move(value) }
{
}

expr_call::expr_call(location const& loc, call::ptr value) : expr{ type::expr_call, loc }, value{ std::move(value) }
{
}

expr_complement::expr_complement(location const& loc, expr::ptr rvalue) : expr{ type::expr_complement, loc }, rvalue{ std::move(rvalue) }
{
}

expr_negate::expr_negate(location const& loc, expr::ptr rvalue) : expr{ type::expr_negate, loc }, rvalue{ std::move(rvalue) }
{
}

expr_not::expr_not(location const& loc, expr::ptr rvalue) : expr{ type::expr_not, loc }, rvalue{ std::move(rvalue) }
{
}

expr_binary::expr_binary(location const& loc, expr::ptr lvalue, expr::ptr rvalue, op oper) : expr{ type::expr_binary, loc }, lvalue{ std::move(lvalue) }, rvalue{ std::move(rvalue) }, oper{ oper }
{
}

expr_ternary::expr_ternary(location const& loc, expr::ptr test, expr::ptr true_expr, expr::ptr false_expr) : expr{ type::expr_ternary, loc }, test{ std::move(test) }, true_expr{ std::move(true_expr) }, false_expr{ std::move(false_expr) }
{
}

expr_assign::expr_assign(location const& loc, expr::ptr lvalue, expr::ptr rvalue, op oper) : expr{ type::expr_assign, loc }, lvalue{ std::move(lvalue) }, rvalue{ std::move(rvalue) }, oper{ oper }
{
}

expr_increment::expr_increment(location const& loc, expr::ptr lvalue) : expr{ type::expr_increment, loc }, lvalue{ std::move(lvalue) }
{
}

expr_decrement::expr_decrement(location const& loc, expr::ptr lvalue) : expr{ type::expr_decrement, loc }, lvalue{ std::move(lvalue) }
{
}

stmt_list::stmt_list(location const& loc) : stmt{ type::stmt_list, loc }
{
}

stmt_comp::stmt_comp(location const& loc, stmt_list::ptr block) : stmt{ type::stmt_comp, loc }, block{ std::move(block) }
{
}

stmt_dev::stmt_dev(location const& loc, stmt_list::ptr block, u8 level) : stmt{ type::stmt_dev, loc }, block{ std::move(block) }, level{ level }
{
}

stmt_expr::stmt_expr(location const& loc, expr::ptr value) : stmt{ type::stmt_expr, loc }, value{ std::move(value) }
{
}

stmt_endon::stmt_endon(location const& loc, expr::ptr obj, expr::ptr event) : stmt{ type::stmt_endon, loc }, obj{ std::move(obj) }, event{ std::move(event) }
{
}

stmt_notify::stmt_notify(location const& loc, expr::ptr obj, expr::ptr event, expr_arguments::ptr args) : stmt{ type::stmt_notify, loc }, obj{ std::move(obj) }, event{ std::move(event) }, args{ std::move(args) }
{
}

stmt_wait::stmt_wait(location const& loc, expr::ptr time) : stmt{ type::stmt_wait, loc }, time{ std::move(time) }
{
}

stmt_waittill::stmt_waittill(location const& loc, expr::ptr obj, expr::ptr event, expr_arguments::ptr args) : stmt{ type::stmt_waittill, loc }, obj{ std::move(obj) }, event{ std::move(event) }, args{ std::move(args) }
{
}

stmt_waittillmatch::stmt_waittillmatch(location const& loc, expr::ptr obj, expr::ptr event, expr_arguments::ptr args) : stmt{ type::stmt_waittillmatch, loc }, obj{ std::move(obj) }, event{ std::move(event) }, args{ std::move(args) }
{
}

stmt_waittillframeend::stmt_waittillframeend(location const& loc) : stmt{ type::stmt_waittillframeend, loc }
{
}

stmt_waitframe::stmt_waitframe(location const& loc) : stmt{ type::stmt_waitframe, loc }
{
}

stmt_if::stmt_if(location const& loc, expr::ptr test, stmt::ptr body) : stmt{ type::stmt_if, loc }, test{ std::move(test) }, body{ std::move(body) }
{
}

stmt_ifelse::stmt_ifelse(location const& loc, expr::ptr test, stmt::ptr stmt_if, stmt::ptr stmt_else) : stmt{ type::stmt_ifelse, loc }, test{ std::move(test) }, stmt_if{ std::move(stmt_if) }, stmt_else{ std::move(stmt_else) }
{
}

stmt_while::stmt_while(location const& loc, expr::ptr test, stmt::ptr body) : stmt{ type::stmt_while, loc }, test{ std::move(test) }, body{ std::move(body) }
{
}

stmt_dowhile::stmt_dowhile(location const& loc, expr::ptr test, stmt::ptr body) : stmt{ type::stmt_dowhile, loc }, test{ std::move(test) }, body{ std::move(body) }
{
}

stmt_for::stmt_for(location const& loc, stmt::ptr init, expr::ptr test, stmt::ptr iter, stmt::ptr body) : stmt{ type::stmt_for, loc }, init{ std::move(init) }, test{ std::move(test) }, iter{ std::move(iter) }, body{ std::move(body) }
{
}

stmt_foreach::stmt_foreach(location const& loc, expr::ptr container, expr::ptr value, expr::ptr array, expr::ptr key, stmt::ptr body, bool use_key) : stmt{ type::stmt_foreach, loc }, container{ std::move(container) }, value{ std::move(value) }, array{ std::move(array) }, key{ std::move(key) }, body{ std::move(body) }, use_key{ use_key }
{
}

stmt_switch::stmt_switch(location const& loc, expr::ptr test, stmt_comp::ptr body) : stmt{ type::stmt_switch, loc }, test{ std::move(test) }, body{ std::move(body) }
{
}

stmt_case::stmt_case(location const& loc, expr::ptr value, stmt_list::ptr body) : stmt{ type::stmt_case, loc }, value{ std::move(value) }, body{ std::move(body) }
{
}

stmt_default::stmt_default(location const& loc, stmt_list::ptr body) : stmt{ type::stmt_default, loc }, body{ std::move(body) }
{
}

stmt_break::stmt_break(location const& loc) : stmt{ type::stmt_break, loc }
{
}

stmt_continue::stmt_continue(location const& loc) : stmt{ type::stmt_continue, loc }
{
}

stmt_return::stmt_return(location const& loc, expr::ptr value) : stmt{ type::stmt_return, loc }, value{ std::move(value) }
{
}

stmt_breakpoint::stmt_breakpoint(location const& loc) : stmt{ type::stmt_breakpoint, loc }
{
}

stmt_prof_begin::stmt_prof_begin(location const& loc, expr_arguments::ptr args) : stmt{ type::stmt_prof_begin, loc }, args{ std::move(args) }
{
}

stmt_prof_end::stmt_prof_end(location const& loc, expr_arguments::ptr args) : stmt{ type::stmt_prof_end, loc }, args{ std::move(args) }
{
}

stmt_assert::stmt_assert(location const& loc, expr_arguments::ptr args) : stmt{ type::stmt_assert, loc }, args{ std::move(args) }
{
}

stmt_assertex::stmt_assertex(location const& loc, expr_arguments::ptr args) : stmt{ type::stmt_assertex, loc }, args{ std::move(args) }
{
}

stmt_assertmsg::stmt_assertmsg(location const& loc, expr_arguments::ptr args) : stmt{ type::stmt_assertmsg, loc }, args{ std::move(args) }
{
}

decl_function::decl_function(location const& loc, expr_identifier::ptr name, expr_parameters::ptr params, stmt_comp::ptr body) : decl{ type::decl_function, loc }, name{ std::move(name) }, params{ std::move(params) }, body{ std::move(body) }
{
}

decl_constant::decl_constant(location const& loc, expr_identifier::ptr name, expr::ptr value) : decl{ type::decl_constant, loc }, name{ std::move(name) }, value{ std::move(value) }
{
}

decl_usingtree::decl_usingtree(location const& loc, expr_string::ptr name) : decl{ type::decl_usingtree, loc }, name{ std::move(name) }
{
}

decl_dev_begin::decl_dev_begin(location const& loc, u8 level) : decl{ type::decl_dev_begin, loc }, level{ level }
{
}

decl_dev_end::decl_dev_end(location const& loc, u8 level) : decl{ type::decl_dev_end, loc }, level{ level }
{
}

include::include(location const& loc, expr_path::ptr path) : node{ type::include, loc }, path{ std::move(path) }
{
}

program::program() : node{ type::program }
{
}

} // namespace xsk::gsc
