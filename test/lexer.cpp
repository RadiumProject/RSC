// Copyright 2026 xensik. All rights reserved.
//
// Use of this source code is governed by a GNU GPLv3 license
// that can be found in the LICENSE file.

#include "common.hpp"
#include <catch_amalgamated.hpp>

namespace xsk::test
{

using gsc::token;

TEST_CASE("lexer: end of input", "[lexer]")
{
    SECTION("empty input")
    {
        auto const toks = lex_all("");
        REQUIRE(toks.size() == 2);
        REQUIRE(toks[0].type == token::NEWLINE);
        REQUIRE(toks[1].type == token::EOS);
    }

    SECTION("a missing trailing newline is synthesized")
    {
        auto const toks = lex_all("a");
        REQUIRE(toks.size() == 3);
        REQUIRE(toks[0].type == token::NAME);
        REQUIRE(toks[1].type == token::NEWLINE);
        REQUIRE(toks[2].type == token::EOS);
    }

    SECTION("a present trailing newline is not duplicated")
    {
        auto const toks = lex_all("a\n");
        REQUIRE(toks.size() == 3);
        REQUIRE(toks[1].type == token::NEWLINE);
        REQUIRE(toks[2].type == token::EOS);
    }
}

TEST_CASE("lexer: operators and punctuation", "[lexer]")
{
    REQUIRE(lex_names("+ - * / %") == "+ - * / %");
    REQUIRE(lex_names("++ -- += -= *= /= %=") == "++ -- += -= *= /= %=");
    REQUIRE(lex_names("| & ^ << >>") == "| & ^ << >>");
    REQUIRE(lex_names("|= &= ^= <<= >>=") == "|= &= ^= <<= >>=");
    REQUIRE(lex_names("< > <= >= != ==") == "< > <= >= != ==");
    REQUIRE(lex_names("|| && ! ~ ?") == "|| && ! ~ ?");
    REQUIRE(lex_names("( ) [ ] { }") == "( ) [ ] { }");
    REQUIRE(lex_names(", ; : :: . .. ...") == ", ; : :: . .. ...");
    REQUIRE(lex_names("=") == "=");
    REQUIRE(lex_names("#") == "#");

    SECTION("maximal munch, no spaces")
    {
        REQUIRE(lex_names("a+=b") == "identifier += identifier");
        REQUIRE(lex_names("a<<=b") == "identifier <<= identifier");
        REQUIRE(lex_names("a>>b") == "identifier >> identifier");
    }
}

TEST_CASE("lexer: identifiers", "[lexer]")
{
    SECTION("keywords come out as identifiers")
    {
        // turning NAME into IF/WHILE/... is the parser's job, not the lexer's
        REQUIRE(lex_names("if while for return") == "identifier identifier identifier identifier");
    }

    SECTION("underscore and digits")
    {
        auto const toks = lex_all("_a1 b_2");
        REQUIRE(toks[0].type == token::NAME);
        REQUIRE(toks[0].data == "_a1");
        REQUIRE(toks[1].data == "b_2");
    }

    SECTION("the lexer does not lowercase, the parser does")
    {
        auto const toks = lex_all("FooBar");
        REQUIRE(toks[0].data == "FooBar");
    }
}

TEST_CASE("lexer: backslash paths", "[lexer]")
{
    SECTION("normalized to forward slash and run through make_token")
    {
        auto const toks = lex_all("maps\\mp\\Gametypes");
        REQUIRE(toks[0].type == token::PATH);
        REQUIRE(toks[0].data == "maps/mp/gametypes");
    }

    SECTION("double backslash and trailing backslash are errors")
    {
        REQUIRE_THROWS_AS(lex_all("a\\\\b"), gsc::comp_error);
        REQUIRE_THROWS_AS(lex_all("a\\ "), gsc::comp_error);
    }
}

TEST_CASE("lexer: numbers", "[lexer]")
{
    auto data = [](auto const& toks, usize i) { return toks[i].data; };

    SECTION("non-decimal bases are converted to decimal")
    {
        auto const toks = lex_all("0x1F 0b101 0o17");
        REQUIRE(toks[0].type == token::INT);
        REQUIRE(data(toks, 0) == "31");
        REQUIRE(data(toks, 1) == "5");
        REQUIRE(data(toks, 2) == "15");
    }

    SECTION("single quote as digit separator")
    {
        auto const toks = lex_all("1'000'000");
        REQUIRE(toks[0].type == token::INT);
        REQUIRE(data(toks, 0) == "1000000");
    }

    SECTION("floats")
    {
        auto const toks = lex_all("1.5 1.5f .5 1. 1e3 1E-3");
        for (auto i = 0u; i < 6; i++)
            REQUIRE(toks[i].type == token::FLT);

        REQUIRE(data(toks, 0) == "1.5");
        REQUIRE(data(toks, 2) == ".5");
        // an exponent always yields FLT, even when the value is integral
        REQUIRE(data(toks, 4) == "1e3");
    }

    SECTION("exponents")
    {
        for (auto const* src : { "1e5", "1E-3", "1e5f", "1.10272e-005", ".5e2" })
        {
            auto const toks = lex_all(src);
            REQUIRE(toks[0].type == token::FLT);
            REQUIRE(toks[0].data == src);
        }

        // an exponent with no digits used to be accepted and produce a float
        // whose data could not be parsed back
        for (auto const* src : { "1e", "1e+", "1e-", "1e+f", "1E" })
            REQUIRE_THROWS_AS(lex_all(src), gsc::comp_error);
    }

    SECTION("invalid literals")
    {
        REQUIRE_THROWS_AS(lex_all("0x"), gsc::comp_error);
        REQUIRE_THROWS_AS(lex_all("0b"), gsc::comp_error);
        REQUIRE_THROWS_AS(lex_all("1.2.3"), gsc::comp_error);
        REQUIRE_THROWS_AS(lex_all("1''0"), gsc::comp_error);
    }
}

TEST_CASE("lexer: strings", "[lexer]")
{
    SECTION("quotes and escapes")
    {
        auto const toks = lex_all("\"a\\tb\\nc\\\"d\\\\e\"");
        REQUIRE(toks[0].type == token::STRING);
        REQUIRE(toks[0].data == "a\tb\nc\"d\\e");
    }

    SECTION("an unknown escape keeps the character as-is")
    {
        auto const toks = lex_all("\"a\\qb\"");
        REQUIRE(toks[0].data == "aqb");
    }

    SECTION("localized string with &")
    {
        auto const toks = lex_all("&\"MENU_OK\"");
        REQUIRE(toks[0].type == token::ISTRING);
        REQUIRE(toks[0].data == "MENU_OK");
    }

    SECTION("unterminated")
    {
        REQUIRE_THROWS_AS(lex_all("\"abc"), gsc::comp_error);
        REQUIRE_THROWS_AS(lex_all("\"abc\ndef\""), gsc::comp_error);
    }
}

TEST_CASE("lexer: comments", "[lexer]")
{
    SECTION("line comment")
    {
        REQUIRE(lex_names("a // b c\nd") == "identifier identifier");
    }

    SECTION("block comment, multiline included")
    {
        REQUIRE(lex_names("a /* b\nc */ d") == "identifier identifier");
        REQUIRE(lex_names("a/**/b") == "identifier identifier");
    }

    SECTION("doc comment /@ @/")
    {
        REQUIRE(lex_names("a /@ doc @/ b") == "identifier identifier");
    }

    SECTION("unterminated, and a stray closer")
    {
        REQUIRE_THROWS_AS(lex_all("a /* b"), gsc::comp_error);
        REQUIRE_THROWS_AS(lex_all("a /@ b"), gsc::comp_error);
        REQUIRE_THROWS_AS(lex_all("a */ b"), gsc::comp_error);
    }
}

TEST_CASE("lexer: spacing between tokens", "[lexer]")
{
    using spacing = gsc::spacing;

    // the preprocessor relies on this: '#' only opens a directive at the start of a
    // line, and '#' glued to a parameter is stringize
    SECTION("first of line, glued, and after a space")
    {
        auto const toks = lex_all("a+b c");
        REQUIRE(toks[0].space == spacing::null);
        REQUIRE(toks[1].space == spacing::none);
        REQUIRE(toks[2].space == spacing::none);
        REQUIRE(toks[3].space == spacing::back);
    }

    SECTION("new line with indentation, whatever its width")
    {
        // the preprocessor checks null/empty to decide whether a '#' opens a
        // directive, so indentation must not degrade 'empty' into 'back'
        for (auto const* src : { "a\n b", "a\n  b", "a\n\t b", "a\n    b" })
        {
            auto const toks = lex_all(src);
            auto const it = std::find_if(toks.begin(), toks.end(), [](auto const& t) { return t.type == token::NAME && t.data == "b"; });
            REQUIRE(it != toks.end());
            REQUIRE(it->space == spacing::empty);
        }
    }
}

TEST_CASE("lexer: location", "[lexer]")
{
    SECTION("line and column")
    {
        auto const toks = lex_all("ab cd\n  ef");
        REQUIRE(toks[0].pos.begin.line == 1);
        REQUIRE(toks[0].pos.begin.column == 1);
        REQUIRE(toks[1].pos.begin.line == 1);
        REQUIRE(toks[1].pos.begin.column == 4);

        auto const it = std::find_if(toks.begin(), toks.end(), [](auto const& t) { return t.type == token::NAME && t.data == "ef"; });
        REQUIRE(it != toks.end());
        REQUIRE(it->pos.begin.line == 2);
        REQUIRE(it->pos.begin.column == 3);
    }

    SECTION("a block comment counts the lines it spans")
    {
        auto const toks = lex_all("/*\n\n*/ a");
        REQUIRE(toks[0].pos.begin.line == 3);
    }

    SECTION("the file name reaches the token")
    {
        auto const toks = lex_all("a");
        REQUIRE(toks[0].pos.begin.filename == &test_file());
    }
}

TEST_CASE("lexer: line continuation", "[lexer]")
{
    SECTION("a backslash before the newline joins both sides into one token")
    {
        auto const toks = lex_all("a\\\nb");
        REQUIRE(toks[0].type == token::NAME);
        REQUIRE(toks[0].data == "ab");
    }

    SECTION("with a space after the newline they stay two tokens")
    {
        REQUIRE(lex_names("a\\\n b") == "identifier identifier");
    }

    SECTION("the newline may be a crlf pair")
    {
        auto const toks = lex_all("a\\\r\nb");
        REQUIRE(toks[0].type == token::NAME);
        REQUIRE(toks[0].data == "ab");
    }

    // The crlf branch used to fall through into the lf one, which consumed the blank
    // line's ending too and joined 'a' to 'b' across it.
    SECTION("a crlf continuation does not swallow the line after it")
    {
        auto const toks = lex_all("a\\\r\n\r\nb");
        REQUIRE(toks[0].type == token::NAME);
        REQUIRE(toks[0].data == "a");
    }

    SECTION("a stray backslash is an error")
    {
        REQUIRE_THROWS_AS(lex_all("a \\ b"), gsc::comp_error);
    }
}

TEST_CASE("lexer: unknown token", "[lexer]")
{
    REQUIRE_THROWS_AS(lex_all("@"), gsc::comp_error);
    REQUIRE_THROWS_AS(lex_all("$"), gsc::comp_error);
}

TEST_CASE("lexer: dev blocks", "[lexer]")
{
    // The lexer tokenises '/#' and '#/' in both builds and what is inside them is lexed
    // as ordinary code; dropping the block in a prod build is the compiler's job. Skipping
    // the text here instead used to end a block at a '#/' written inside a comment.
    SECTION("they are tokens under either build")
    {
        for (auto* c : { ctx(), ctx_dev() })
        {
            auto const toks = lex_all("/# a #/", c);
            REQUIRE(toks[0].type == token::DEVBEGIN);
            REQUIRE(toks[1].type == token::NAME);
            REQUIRE(toks[2].type == token::DEVEND);
        }
    }

    SECTION("a '#/' inside a comment does not end the block")
    {
        REQUIRE(lex_names("/# a // ends with #/ here\n b #/") == "/# identifier identifier #/");
    }

    SECTION("they cannot nest nor be left open")
    {
        REQUIRE_THROWS_AS(lex_all("/# /# #/", ctx_dev()), gsc::comp_error);
        REQUIRE_THROWS_AS(lex_all("/# a", ctx_dev()), gsc::comp_error);
        REQUIRE_THROWS_AS(lex_all("a #/", ctx_dev()), gsc::comp_error);
    }
}

// blocks of developer_script 2
TEST_CASE("lexer: '/$' dev blocks", "[lexer]")
{
    SECTION("they are dev blocks of their own kind")
    {
        REQUIRE(lex_names("/$ a $/") == "/$ identifier $/");
        REQUIRE(lex_names("a /$b$/") == "identifier /$ identifier $/");
        REQUIRE(lex_names("/# a #/ /$ b $/") == "/# identifier #/ /$ identifier $/");
    }

    SECTION("mixed or nested sigils are rejected")
    {
        REQUIRE_THROWS_AS(lex_all("/# a $/"), gsc::comp_error);
        REQUIRE_THROWS_AS(lex_all("/$ a #/"), gsc::comp_error);
        REQUIRE_THROWS_AS(lex_all("/$ /# #/ $/"), gsc::comp_error);
        REQUIRE_THROWS_AS(lex_all("/$ a"), gsc::comp_error);
    }
}

} // namespace xsk::test
