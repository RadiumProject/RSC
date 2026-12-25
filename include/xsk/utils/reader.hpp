// Copyright 2026 xensik. All rights reserved.
//
// Use of this source code is governed by a GNU GPLv3 license
// that can be found in the LICENSE file.

#pragma once

namespace xsk::utils
{

struct reader
{
    using error = std::runtime_error;

private:
    u8 const* data_ = nullptr;
    usize size_ = 0;
    usize pos_ = 0;

public:
    reader() = default;
    reader(std::vector<u8> const& data);
    reader(u8 const* data, usize size);
    template <typename T>
    auto read() -> T;
    auto read_i24() -> i32;
    auto read_cstr() -> std::string;
    auto is_avail() const -> bool;
    auto seek(usize size) -> void;
    auto align(usize size) -> usize;
    auto pos() const -> usize;
    auto pos(usize pos) -> void;
};

} // namespace xsk::utils
