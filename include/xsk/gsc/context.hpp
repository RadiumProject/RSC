// Copyright 2026 xensik. All rights reserved.
//
// Use of this source code is governed by a GNU GPLv3 license
// that can be found in the LICENSE file.

#pragma once

#include "xsk/lazy_table.hpp"
#include "xsk/gsc/common/types.hpp"
#include "xsk/gsc/include_cache.hpp"
#include "xsk/gsc/parser.hpp"
#include "xsk/gsc/assembler.hpp"
#include "xsk/gsc/disassembler.hpp"
#include "xsk/gsc/compiler.hpp"

namespace xsk::gsc
{

struct context
{
public:
    using fs_callback = std::function<std::pair<buffer, std::vector<u8>>(context const*, std::string const&)>;

    context(instance inst, u32 string_count);

    auto build() const -> build { return build_; }
    auto instance() const -> instance { return instance_; }
    auto string_count() const -> u32 { return string_count_; }
    auto parser() -> parser& { return parser_; }
    auto assembler() -> assembler& { return assembler_; }
    auto disassembler() -> disassembler& { return disassembler_; }
    auto compiler() -> compiler& { return compiler_; }
    auto defines() const -> std::string const& { return defines_; }
    auto defines_name() const -> std::string const& { return defines_name_; }
    auto func_map() const -> std::unordered_map<std::string_view, u16> const& { return func_map_rev_; }
    auto meth_map() const -> std::unordered_map<std::string_view, u16> const& { return meth_map_rev_; }

    auto init(gsc::build build, fs_callback callback, std::vector<std::string> const& defines = {}) -> void;
    auto cleanup() -> void;
    auto engine_name() const -> std::string_view { return "S1"; }

    auto opcode_size(opcode op) const -> usize;
    auto opcode_id(opcode op) const -> u8;
    auto opcode_name(opcode op) const -> std::string;
    auto opcode_enum(std::string const& name) const -> opcode;
    auto opcode_enum(u8 id) const -> opcode;
    auto func_id(std::string const& name) const -> u16;
    auto func_name(u16 id) const -> std::string;
    auto func_exists(std::string const& name) const -> bool;
    auto func_add(std::string const& name, u16 id) -> void;
    auto meth_id(std::string const& name) const -> u16;
    auto meth_name(u16 id) const -> std::string;
    auto meth_exists(std::string const& name) const -> bool;
    auto meth_add(std::string const& name, u16 id) -> void;
    auto token_id(std::string const& name) const -> u32;
    auto token_name(u32 id) const -> std::string;
    auto make_token(std::string_view str) const -> std::string;
    auto load_header(std::string const& name) -> std::tuple<std::string const*, char const*, usize>;
    auto load_include(std::string const& name) -> void;
    auto include_functions(std::string const& name) const -> std::unordered_set<std::string> const&;
    // Contexts that read the same scripts with the same build and callback can pool what
    // their includes define, one context per thread. cleanup() goes back to a private one.
    auto share_includes(std::shared_ptr<include_cache> cache) -> void;

private:
    auto read_include(std::string const& name, std::unordered_set<std::string>& funcs) -> void;

protected:
    gsc::build build_{};
    gsc::instance instance_;
    u32 string_count_;
    // Command line macros as '#define' lines, and the file name their tokens point
    // at. Declared before the stages because the parser builds a preprocessor, which
    // reads them, while the context is still being constructed.
    std::string defines_;
    std::string defines_name_{ "<command line>" };
    gsc::parser parser_;
    gsc::assembler assembler_;
    gsc::disassembler disassembler_;
    gsc::compiler compiler_;
    fs_callback fs_callback_;
    std::unordered_map<opcode, std::string_view> opcode_map_;
    std::unordered_map<std::string_view, opcode> opcode_map_rev_;
    std::unordered_map<u8, opcode> code_map_;
    std::unordered_map<opcode, u8> code_map_rev_;
    std::unordered_map<u16, std::string_view> func_map_;
    std::unordered_map<std::string_view, u16> func_map_rev_;
    std::unordered_map<u16, std::string_view> meth_map_;
    std::unordered_map<std::string_view, u16> meth_map_rev_;
    lazy_table<u32, std::string_view> token_map_;
    lazy_table<std::string_view, u32> token_map_rev_;
    std::unordered_map<std::string, std::vector<u8>> header_files_;
    // Survives the program that asked for it: the same include is parsed once and
    // reused by every later file. What each program includes is the compiler's.
    std::shared_ptr<include_cache> include_cache_{ std::make_shared<include_cache>() };
    // what this context already took from the cache, so a repeat needs no lock
    std::unordered_map<std::string, std::unordered_set<std::string> const*> include_funcs_;
    std::unordered_set<std::string> new_func_map_;
    std::unordered_set<std::string> new_meth_map_;
};

} // namespace xsk::gsc
