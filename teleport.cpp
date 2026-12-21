#include "teleport.hpp"
#include "robot.hpp"
#include "game_field.hpp"
#include "position.hpp"

int Teleport::get_energy_cost() const{
    return energy_cost;
}

void Teleport::upgrade(){
    energy_cost-=10;
    if (energy_cost <= 5){
        energy_cost = 5;
    }
};

bool Teleport::activate(Robot& user, GameField& field,const Position& target) {
    bool res = false;
    if (user.get_energy() >= energy_cost) {
        const Position* pos_user = field.get_robot_position(&user);
        if (pos_user) {
            Cell* target_cell = field.get_cell(target);
            if (target_cell) {
                if (pow(pos_user->get_x()-target.get_x(),2) + pow(pos_user->get_y()-target.get_y(),2) <= pow(range,2)) {
                    res = field.teleport_robot(&user, target);
                    if (res) {
                        user.spend_energy(energy_cost);
                    }
                }
            }
        }
    }

    return res;
};