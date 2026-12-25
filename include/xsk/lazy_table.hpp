// Copyright 2026 xensik. All rights reserved.
//
// Use of this source code is governed by a GNU GPLv3 license
// that can be found in the LICENSE file.

#pragma once

namespace xsk
{

// Read only lookup over one of the engine name lists. The map is filled by the first
// lookup and shared by every context in the process, so a context costs nothing for a
// table it never reads and a second one does not build it again.
template <typename Key, typename Val>
struct lazy_table
{
    using map = std::unordered_map<Key, Val>;

    template <auto const& List, bool Reverse>
    auto bind() -> void
    {
        get_ = [] () -> map const& {
            // Leaked on purpose: a destructor would run after main.
            static map const* const table = [] {
                auto* data = new map;
                data->reserve(List.size());

                for (auto const& entry : List)
                {
                    if constexpr (Reverse)
                        data->insert({ entry.second, entry.first });
                    else
                        data->insert({ entry.first, entry.second });
                }

                return data;
            }();

            return *table;
        };
    }

    auto find(Key const& key) const { return get_().find(key); }
    auto end() const { return get_().end(); }

private:
    map const& (*get_)(){ nullptr };
};

} // namespace xsk
