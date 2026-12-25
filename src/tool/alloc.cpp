// Copyright 2026 xensik. All rights reserved.
//
// Use of this source code is governed by a GNU GPLv3 license
// that can be found in the LICENSE file.

// Replaces the global allocator of the command line tool. A compile is a flood of small,
// short lived strings and nodes on several threads at once, and going to the system heap
// for each was a fifth of the run time.
//
// Only the tool gets this. The libraries end up inside other programs, and those keep
// whatever allocator they chose.

#include <cstddef>
#include <cstdlib>
#include <new>

namespace
{

constexpr std::size_t step = 16;               // block sizes are multiples of this, and so is alignment
constexpr std::size_t class_count = 64;        // blocks up to 1008 bytes are pooled
constexpr std::size_t chunk_size = 256 * 1024; // taken from the system heap at once

// Sits in front of every block and says where it goes back to.
struct header
{
    std::size_t size_class; // class_count when the block came straight from the system heap
    std::size_t unused[step / sizeof(std::size_t) - 1];
};

struct free_block
{
    free_block* next;
};

// ponytail: a block goes on the list of the thread that frees it and chunks are never
// given back, which is fine for a process that lives for one build. A long running one
// would need the lists drained when a thread ends.
thread_local free_block* free_lists[class_count];
thread_local char* chunk;
thread_local std::size_t chunk_left;

auto system_block(std::size_t size) -> void*
{
    if (auto* const data = std::malloc(size))
        return data;

    throw std::bad_alloc{};
}

} // namespace

void* operator new(std::size_t size)
{
    if (size > (class_count - 1) * step)
    {
        if (size > static_cast<std::size_t>(-1) - sizeof(header))
            throw std::bad_alloc{};

        auto* const head = static_cast<header*>(system_block(size + sizeof(header)));
        head->size_class = class_count;
        return head + 1;
    }

    auto const size_class = (size + step - 1) / step;

    if (auto* const block = free_lists[size_class])
    {
        free_lists[size_class] = block->next;
        return block;
    }

    // an empty request still needs room for the free list link
    auto const total = sizeof(header) + (size_class == 0 ? step : size_class * step);

    if (chunk_left < total)
    {
        chunk = static_cast<char*>(system_block(chunk_size));
        chunk_left = chunk_size;
    }

    auto* const head = reinterpret_cast<header*>(chunk);
    chunk += total;
    chunk_left -= total;
    head->size_class = size_class;
    return head + 1;
}

void operator delete(void* data) noexcept
{
    if (data == nullptr)
        return;

    auto* const head = static_cast<header*>(data) - 1;

    if (head->size_class == class_count)
    {
        std::free(head);
        return;
    }

    auto* const block = static_cast<free_block*>(data);
    block->next = free_lists[head->size_class];
    free_lists[head->size_class] = block;
}

void operator delete(void* data, std::size_t /*size*/) noexcept
{
    operator delete(data);
}
