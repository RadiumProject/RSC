// Copyright 2026 xensik. All rights reserved.
//
// Use of this source code is governed by a GNU GPLv3 license
// that can be found in the LICENSE file.

#pragma once

namespace xsk::gsc
{

// The function names each included script defines. Safe to share between contexts on
// different threads: whoever asks for a script first reads it, the rest wait for it.
struct include_cache
{
    struct entry
    {
        std::once_flag once;
        std::unordered_set<std::string> funcs;
    };

    auto get(std::string const& name) -> entry&
    {
        auto const guard = std::lock_guard{ lock_ };
        auto& item = map_[name];

        if (item == nullptr)
            item = std::make_unique<entry>();

        return *item;
    }

private:
    std::mutex lock_;
    std::unordered_map<std::string, std::unique_ptr<entry>> map_;
};

} // namespace xsk::gsc
