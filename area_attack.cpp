#include "area_attack.hpp"
#include "robot.hpp"
#include "game_field.hpp"
#include "overload.hpp"

int AreaAttack::get_energy_cost() const{
    return energy_cost;
}

void AreaAttack::upgrade(){
    radius+=1;
};

bool AreaAttack::activate(Robot& user, GameField& field) {
    bool res = false;
    if (user.get_energy() >= energy_cost) {
        const Position* pos_user = field.get_robot_position(&user);
        if (pos_user) {
            user.spend_energy(energy_cost);
            for (const auto& rob : field.get_robots()) {
                const Position* pos_rob = field.get_robot_position(rob);
                if (pos_rob) {
                    if (pow(pos_user->get_x()-pos_rob->get_x(),2) + pow(pos_user->get_y()-pos_rob->get_y(),2) <= pow(radius,2)) {
                        if (rob != &user && rob->get_team() != user.get_team()) {
                            // rob->add_status(make_unique<Overload>());
                            Overload().apply(*rob);
                            user.interact(rob);
                            if (rob->get_hp() == 0)
                                field.remove_robot(rob);
                        }
                    }
                }
            }
            res = true;
        }
    }
    return res;
}