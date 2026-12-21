#include "ranged_attack.hpp"
#include "robot.hpp"
#include "game_field.hpp"
#include "burning.hpp"
#include "position.hpp"

int RangedAttack::get_energy_cost() const{
    return energy_cost;
}

void RangedAttack::upgrade(){
    damage+=15;
};

bool RangedAttack::activate(Robot& user, GameField& field, const Position& target) {
    bool res = false;
  
    Robot* rB = field.get_robot_at(target);
    if (rB) {
        if (user.get_energy() >= energy_cost) {
            const Position* pos_user = field.get_robot_position(&user);
            if (pos_user) {
                if (rB != &user && rB->get_team() != user.get_team()) {
                    if (pow(pos_user->get_x()-target.get_x(),2) + pow(pos_user->get_y()-target.get_y(),2) <= pow(range,2)) {
                        user.spend_energy(energy_cost);
                        // rB->add_status(make_unique<Burning>(2));
                        Burning(2).apply(*rB);
                        user.damage(rB,damage);
                        if (rB->get_hp() == 0)
                            field.remove_robot(rB);
                        res = true;
                    }
                }
            }
        }   
    }
    
    return res;
};

int RangedAttack::get_range() const {
    return range;
}