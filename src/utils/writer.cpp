// Copyright 2026 xensik. All rights reserved.
//
// Use of this source code is governed by a GNU GPLv3 license
// that can be found in the LICENSE file.

#include "xsk/stdinc.hpp"
#include "xsk/utils/writer.hpp"

namespace xsk::utils
{

writer::writer() : data_{ new u8[capacity]() }
{
}

writer::~writer()
{
    delete[] data_;
}

auto writer::clear() -> void
{
    std::memset(data_, 0, capacity);
    pos_ = 0;
}

template <typename T>
auto writer::write(T data) -> void
{
    if (pos_ + sizeof(T) > capacity)
        throw error("writer: out of bounds");

    std::memcpy(data_ + pos_, &data, sizeof(T));
    pos_ += sizeof(T);
}

template auto writer::write(u8 data) -> void;
template auto writer::write(i16 data) -> void;
template auto writer::write(u16 data) -> void;
template auto writer::write(i32 data) -> void;
template auto writer::write(u32 data) -> void;
template auto writer::write(u64 data) -> void;
template auto writer::write(f32 data) -> void;

auto writer::write_i24(const i32 data) -> void
{
    if (pos_ + 3 > capacity)
        throw error("writer: out of bounds");

    std::memcpy(data_ + pos_, &data, 3);
    pos_ += 3;
}

auto writer::write_cstr(std::string const& data) -> void
{
    if (pos_ + data.size() >= capacity)
        throw error("writer: out of bounds");

    std::memcpy(reinterpret_cast<void*>(data_ + pos_), data.data(), data.size());
    pos_ += data.size() + 1;
}

auto writer::seek(const usize size) -> void
{
    if (pos_ + size <= capacity) pos_ += size;
}

auto writer::align(const usize size) -> usize
{
    auto const pos = pos_;

    pos_ = (pos_ + (size - 1)) & ~(size - 1);

    return pos_ - pos;
}

auto writer::data() const -> const u8*
{
    return data_;
}

auto writer::pos() const -> usize
{
    return pos_;
}

auto writer::pos(const usize pos) -> void
{
    if (pos <= capacity) pos_ = pos;
}

} // namespace xsk::utils
