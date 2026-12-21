#include "inventory.hpp"

Inventory::Inventory(){
    items.emplace_back(Item(ItemType::HEALTH, 20), 0);
    items.emplace_back(Item(ItemType::ENERGY, 50), 0);
    items.emplace_back(Item(ItemType::ATTACK, 10), 0);
};

void Inventory::add_item(const Item& item){
    ItemType type = item.get_type();
    int ty = (int)type;
    if (ty>=0 && ty<(int)items.size()){
        items[ty].second++;
    }
};

bool Inventory::spend_item(ItemType type) {
    bool res = false;
    int ty = (int)type;
    if (ty>=0 && ty<(int)items.size()){
        if (items[ty].second > 0) {
            items[ty].second--;
            res = true;
        }
    }
    return res;
};

int Inventory::get_count(ItemType type) const {
    int res = 0;
    int ty = (int)type;
    if (ty>=0 && ty<(int)items.size()){
        res = items[ty].second;
    }
    return res;
};

bool Inventory::is_empty() const {
    bool res = true;
    for (int i = 0; i < (int)items.size() && res; i++) {
        if (items[i].second > 0)
            res = false;
    }

    return res;
}

const Item* Inventory::get_item(ItemType type) const {
    const Item* res = nullptr;
    int ty = (int)type;
    if (ty>=0 && ty<(int)items.size()){
        res = &items[ty].first;
    }
    return res;
};

Inventory::State Inventory::get_state() const {
    State state{};
    for (int i = 0; i < (int)items.size(); i++)
        state[i] = items[i].second;
    return state;
}

void Inventory::restore_state(const State& state) {
    for (int i = 0; i < (int)items.size(); i++)
        items[i].second = state[i];
}