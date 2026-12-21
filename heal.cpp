#include "heal.hpp"
#include "robot.hpp"
#include "shield.hpp"

int Heal::get_energy_cost() const{
    return energy_cost;
}

void Heal::upgrade(){
    heal_value+=10;
};

//лб2-3
bool Heal::activate(Robot& user) {
    bool res = false;
    int healed = 0;
    if (user.get_hp() != 0 && user.get_energy() >= energy_cost) {
        healed = user.restore_hp(heal_value);
        int overflow = heal_value - healed;
        user.spend_energy(energy_cost);
        if (overflow > 0)
            Shield(overflow).apply(user);

        res = true;
    }

    return res;
}

bool Heal::can_activate(const Robot& user) const {
    return user.get_hp() > 0;
}