// Copyright 2026 xensik. All rights reserved.
//
// Use of this source code is governed by a GNU GPLv3 license
// that can be found in the LICENSE file.

#include "common.hpp"
#include <catch_amalgamated.hpp>

namespace xsk::test
{

namespace
{

using lines = std::vector<std::string>;

struct binary
{
    std::vector<u8> script;
    std::vector<u8> stack;
};

auto build(std::string_view src, context* c = ctx()) -> binary
{
    auto data = std::vector<u8>{ src.begin(), src.end() };
    auto const out = c->compiler().compile(test_file(), data);
    auto const [script, stack, devmap] = c->assembler().assemble(*out);

    return { { script.data, script.data + script.size }, { stack.data, stack.data + stack.size } };
}

// The first function as 'OP_Name operand operand', read back from the bytecode. A label is
// named after its address, so 'loc' stands for all of them.
auto listing(std::string_view src, context* c = ctx()) -> lines
{
    auto const bin = build(src, c);
    auto const data = c->disassembler().disassemble(bin.script, bin.stack);
    auto out = lines{};

    for (auto const& inst : data->functions.at(0)->instructions)
    {
        auto line = c->opcode_name(inst->opcode);

        for (auto const& entry : inst->data)
            line += entry.starts_with("loc_") ? " loc" : " " + entry;

        out.push_back(std::move(line));
    }

    return out;
}

auto has(lines const& all, std::string const& line) -> bool
{
    return std::ranges::find(all, line) != all.end();
}

} // namespace

// The output for every script of the game was compared with the original gsc-tool, byte by
// byte. These only tell that the stages still fit together.

TEST_CASE("s1: calls and constants", "[compiler][gsc]")
{
    auto const all = listing("main()\n{\n    level thread helper( 1, \"text\" );\n    wait 0.05;\n}\n\nhelper( a, b )\n{\n}\n");

    REQUIRE(has(all, "OP_GetString text"));
    REQUIRE(has(all, "OP_GetByte 1"));
    REQUIRE(has(all, "OP_GetFloat 0.05"));
    REQUIRE(all.back() == "OP_End");
}

TEST_CASE("s1: errors", "[compiler][gsc]")
{
    REQUIRE_THROWS_AS(build("main()\n{\n    x = ;\n}\n"), gsc::comp_error);
    REQUIRE_THROWS_AS(build("main()\n{\n    break;\n}\n"), gsc::comp_error);
    REQUIRE_THROWS_AS(build("main()\n{\n}\n\nmain()\n{\n}\n"), std::runtime_error);
}

TEST_CASE("s1: dev blocks only go in a dev build", "[compiler][gsc]")
{
    auto const* const src = "main()\n{\n    /# x = 77; #/\n}\n";

    REQUIRE_FALSE(has(listing(src), "OP_GetByte 77"));
    REQUIRE(has(listing(src, ctx_dev()), "OP_GetByte 77"));
}

// The same context goes from script to script, and what one leaves behind must not show in
// the next. The assembler once kept its lookup of local functions pointing into the last one.
TEST_CASE("s1: one context compiles many scripts", "[compiler][gsc]")
{
    auto const script = [](i32 count) {
        auto src = std::string{ "main()\n{\n" };

        for (auto i = 0; i < count; i++)
            src += std::format("    function_number_{}();\n", i);

        src += "}\n";

        for (auto i = 0; i < count; i++)
            src += std::format("function_number_{}()\n{{\n    return {};\n}}\n", i, i);

        return src;
    };

    auto const fresh = [](std::string const& src) {
        auto c = make_ctx();
        c->init(gsc::build::prod, nullptr);
        return build(src, c.get());
    };

    for (auto const count : { 40, 3, 200, 1 })
    {
        auto const src = script(count);
        auto const one = build(src);
        auto const two = fresh(src);

        REQUIRE(one.script == two.script);
        REQUIRE(one.stack == two.stack);
    }
}

TEST_CASE("s1: command line defines reach #inline headers", "[compiler][gsc]")
{
    auto c = make_ctx();
    auto const header = std::string{ "f()\n{\n    return VALUE;\n}\n" };
    auto const read = [&header](gsc::context const*, std::string const&) {
        return std::pair{ gsc::buffer{}, std::vector<u8>{ header.begin(), header.end() } };
    };

    c->init(gsc::build::prod, read, { "VALUE=42" });

    REQUIRE(has(listing("#inline foo;\n", c.get()), "OP_GetByte 42"));
}

} // namespace xsk::test
