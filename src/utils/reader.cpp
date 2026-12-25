// Copyright 2026 xensik. All rights reserved.
//
// Use of this source code is governed by a GNU GPLv3 license
// that can be found in the LICENSE file.

#include "xsk/stdinc.hpp"
#include "xsk/utils/reader.hpp"

namespace xsk::utils
{

reader::reader(std::vector<u8> const& data) : data_{ data.data() }, size_{ data.size() }
{
}

reader::reader(u8 const* data, const usize size) : data_{ data }, size_{ size }
{
}

template <typename T>
auto reader::read() -> T
{
    if (pos_ + sizeof(T) > size_)
        throw error("reader: out of bounds");

    auto value = T{};
    std::memcpy(&value, data_ + pos_, sizeof(T));
    pos_ += sizeof(T);
    return value;
}

template auto reader::read() -> u8;
template auto reader::read() -> i16;
template auto reader::read() -> u16;
template auto reader::read() -> i32;
template auto reader::read() -> u32;
template auto reader::read() -> u64;
template auto reader::read() -> f32;

auto reader::read_i24() -> i32
{
    if (pos_ + 3 > size_)
        throw error("reader: out of bounds");

    auto value = i32{ 0 };
    std::memcpy(&value, data_ + pos_, 3);
    pos_ += 3;
    return value;
}

auto reader::read_cstr() -> std::string
{
    auto ret = std::string{ reinterpret_cast<char const*>(data_ + pos_) };
    pos_ += static_cast<u32>(ret.size() + 1);
    return ret;
}

auto reader::is_avail() const -> bool
{
    return pos_ < size_;
}

auto reader::seek(const usize size) -> void
{
    if (pos_ + size <= size_) pos_ += size;
}

auto reader::align(const usize size) -> usize
{
    auto const pos = pos_;

    pos_ = (pos_ + (size - 1)) & ~(size - 1);

    return pos_ - pos;
}

auto reader::pos() const -> usize
{
    return pos_;
}

auto reader::pos(const usize pos) -> void
{
    if (pos <= size_) pos_ = pos;
}

} // namespace xsk::utils
