// Copyright 2026 xensik. All rights reserved.
//
// Use of this source code is governed by a GNU GPLv3 license
// that can be found in the LICENSE file.

#pragma once

namespace xsk::utils
{

struct writer
{
    using error = std::runtime_error;

private:
    static constexpr usize capacity = 0x100000;
    u8* data_;
    usize pos_ = 0;

public:
    writer(writer const&) = delete;
    writer(writer&&) = delete;
    auto operator=(writer const&) -> writer& = delete;
    auto operator=(writer&&) -> writer& = delete;
    writer();
    ~writer();
    auto clear() -> void;
    template <typename T>
    auto write(T data) -> void;
    auto write_i24(i32 data) -> void;
    auto write_cstr(std::string const& data) -> void;
    auto seek(usize size) -> void;
    auto align(usize size) -> usize;
    auto data() const -> u8 const*;
    auto pos() const -> usize;
    auto pos(usize pos) -> void;
};

} // namespace xsk::utils
