// Copyright 2026 xensik. All rights reserved.
//
// Use of this source code is governed by a GNU GPLv3 license
// that can be found in the LICENSE file.

#pragma once

#include "xsk/stdinc.hpp"
#include "xsk/gsc/engine/s1_pc.hpp"

namespace xsk::test
{

using context = gsc::s1_pc::context;

inline auto make_ctx() -> std::unique_ptr<context>
{
    return std::make_unique<context>(gsc::instance::server);
}

// ponytail: deliberate leak, in both helpers below. There is nothing worth releasing
// at exit, and a static with a destructor would also trip -Wexit-time-destructors,
// which debug builds warn about.
inline auto ctx() -> context*
{
    static context* instance = [] {
        auto* c = make_ctx().release();
        c->init(gsc::build::prod, nullptr);
        return c;
    }();

    return instance;
}

// Context with dev blocks enabled: '/#' and '#/' are only tokens under build::dev.
inline auto ctx_dev() -> context*
{
    static context* instance = [] {
        auto* c = make_ctx().release();
        c->init(gsc::build::dev, nullptr);
        return c;
    }();

    return instance;
}

// The lexer keeps a pointer to the file name and tokens dereference it when
// printing their location, so it must outlive every token. A function-local
// static, not a namespace-scope one: the latter needs a global constructor,
// which debug builds warn about.
inline auto test_file() -> std::string const&
{
    static auto const* name = new std::string{ "test.gsc" };
    return *name;
}

inline auto lex_all(std::string_view src, context* c = ctx()) -> std::vector<gsc::token>
{
    auto lex = gsc::lexer{ c, test_file(), src.data(), src.size() };
    auto out = std::vector<gsc::token>{};

    while (true)
    {
        auto tok = lex.lex();
        auto const end = tok.type == gsc::token::EOS;
        out.push_back(std::move(tok));

        if (end)
            return out;
    }
}

// The kinds in order and by name, without the NEWLINEs or the trailing EOS.
// Compared as text so a failure reads "expected '+' got 'integer'" instead of
// dumping two vectors of integers.
inline auto lex_names(std::string_view src, context* c = ctx()) -> std::string
{
    auto out = std::string{};

    for (auto const& tok : lex_all(src, c))
    {
        if (tok.type == gsc::token::NEWLINE || tok.type == gsc::token::EOS)
            continue;

        if (!out.empty())
            out.append(" ");

        out.append(gsc::token::name(tok.type));
    }

    return out;
}

inline auto ppr_all(std::string_view src, context* c = ctx()) -> std::vector<gsc::token>
{
    auto ppr = gsc::preprocessor{ c, test_file(), reinterpret_cast<u8 const*>(src.data()), src.size() };
    auto out = std::vector<gsc::token>{};

    while (true)
    {
        auto tok = ppr.process();

        if (tok.type == gsc::token::EOS)
            return out;

        out.push_back(std::move(tok));
    }
}

// The expansion as text, one space between tokens. This is the convenient way to
// compare against what a C preprocessor produces.
inline auto ppr_text(std::string_view src, context* c = ctx()) -> std::string
{
    auto out = std::string{};

    for (auto const& tok : ppr_all(src, c))
    {
        if (!out.empty())
            out.append(" ");

        out.append(tok.to_string());
    }

    return out;
}

} // namespace xsk::test
