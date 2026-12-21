#include "item_pickup.hpp"
#include "robot.hpp"

ItemPickup::ItemPickup(const Item& item) : item(item) {}

bool ItemPickup::apply(Robot& robot) const {
    return robot.add_item(item);
}

StatusType ItemPickup::get_type() const {
    switch (item.get_type()) {
        case ItemType::HEALTH:
            return StatusType::HEALTH_PICKUP;
        case ItemType::ENERGY:
            return StatusType::ENERGY_PICKUP;
        case ItemType::ATTACK:
            return StatusType::ATTACK_PICKUP;
        default:
            return StatusType::COUNT;
    }
}

int ItemPickup::get_parameter() const {
    return item.get_value();
}