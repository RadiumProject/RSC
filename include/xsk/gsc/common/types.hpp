// Copyright 2026 xensik. All rights reserved.
//
// Use of this source code is governed by a GNU GPLv3 license
// that can be found in the LICENSE file.

#pragma once

#include "xsk/gsc/common/asset.hpp"
#include "xsk/gsc/common/scope.hpp"
#include "xsk/gsc/common/buffer.hpp"
#include "xsk/gsc/common/assembly.hpp"
#include "xsk/gsc/common/location.hpp"
#include "xsk/gsc/common/exception.hpp"
#include "xsk/gsc/common/lookahead.hpp"
#include "xsk/gsc/common/directive.hpp"
#include "xsk/gsc/common/space.hpp"
#include "xsk/gsc/common/token.hpp"
#include "xsk/gsc/common/define.hpp"
#include "xsk/gsc/common/ast.hpp"

namespace xsk::gsc
{

enum class instance : u8
{
    server,
    client,
};

enum class build : u8
{
    prod        = 0,
    dev_blocks  = 1 << 0, // '/# #/' blocks, developer_script 1
    dev_maps    = 1 << 1,
    dev_blocks2 = 1 << 2, // '/$ $/' blocks, developer_script 2
    dev         = dev_blocks | dev_maps,
    dev2        = dev | dev_blocks2,
};

inline auto operator&(build lhs, build rhs) -> build
{
    return static_cast<build>(static_cast<std::underlying_type_t<build>>(lhs) & static_cast<std::underlying_type_t<build>>(rhs));
}

enum class switch_type
{
    none,
    integer,
    string,
};

struct context;

} // namespace xsk::gsc
