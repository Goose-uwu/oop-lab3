#pragma once

#include <vector>
using std::vector;
using std::pair;

#include <array>
using std::array;

#include "item.hpp"

class Inventory {
private:
    vector<pair<Item, int>> items;
public:
    Inventory();

    void add_item(const Item& item);
    bool spend_item(ItemType type);

    int get_count(ItemType type) const;
    bool is_empty() const;

    const Item* get_item(ItemType type) const;

    // 3
    using State = array<int, (int)ItemType::COUNT>;
    State get_state() const;
    void restore_state(const State& state);
};