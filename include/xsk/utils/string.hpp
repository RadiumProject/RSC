// Copyright 2026 xensik. All rights reserved.
//
// Use of this source code is governed by a GNU GPLv3 license
// that can be found in the LICENSE file.

#pragma once

namespace xsk::utils
{

struct string
{
    using error = std::runtime_error;

    static auto oct_to_dec(char const* str) -> std::string;
    static auto bin_to_dec(char const* str) -> std::string;
    static auto hex_to_dec(char const* str) -> std::string;
    static auto to_lower(std::string const& str) -> std::string;
    static auto fordslash(std::string const& str) -> std::string;
    static auto float_string(float value, bool toint = false) -> std::string;
    static auto make_defines(std::vector<std::string> const& args) -> std::string;
};

} // namespace xsk::utils
