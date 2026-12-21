#include "status_factory.hpp"

unique_ptr<IStatus> StatusFactory::create_status(StatusType type, int parameter) const {
    if (type == StatusType::OVERLOAD ? parameter != 0 : parameter <= 0)
        throw runtime_error("Error! Incorrect status parameter.");

    switch (type) {
        case StatusType::SHIELD:
            return make_unique<Shield>(parameter);
        case StatusType::BURNING:
            return make_unique<Burning>(parameter);
        case StatusType::SLOWDOWN:
            return make_unique<Slowdown>(parameter);
        case StatusType::OVERLOAD:
            return make_unique<Overload>();
        case StatusType::HEALTH_PICKUP:
            return make_unique<ItemPickup>(Item(ItemType::HEALTH, parameter));
        case StatusType::ENERGY_PICKUP:
            return make_unique<ItemPickup>(Item(ItemType::ENERGY, parameter));
        case StatusType::ATTACK_PICKUP:
            return make_unique<ItemPickup>(Item(ItemType::ATTACK, parameter));
        default:
            throw runtime_error("Error! Unknown status type.");
    }
}