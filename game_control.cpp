#include "game_control.hpp"

// GameController::GameController(int width, int height) : field(width,height) {
//     generate_game(width,height);
// }

GameController::GameController(int width, int height)
    : field(width, height) {

    RandomLevelGenerator generator(field, gen);
    player = generator.generate(width, height);
}

Direction GameController::get_direction_x(int dx) {
    return dx >= 0 ? Direction::RIGHT : Direction::LEFT;
};

Direction GameController::get_direction_y(int dy) {
    return dy >= 0 ? Direction::DOWN : Direction::UP;
};

Direction GameController::choose_direction(int dx, int dy) {
    if (abs(dx) > abs(dy))
        return get_direction_x(dx);
    else
        return get_direction_y(dy);
};


void GameController::restore_energy() {
    for (const auto& rob : field.get_robots()) {
        rob->update_energy();
    }
}

bool GameController::has_enemies() {
    bool res = false;
    for (const auto& rob : field.get_robots()) {
        if (rob->get_team() == Team::ENEMY)
            res = true;
    } 
    return res;
}

// юююю
// void GameController::generate_game(int width, int height){
//     // random_device rd;
//     // mt19937 gen(rd());

//     int total_cells = width * height;

//     uniform_int_distribution<int> enemy_percent_dist(7,13);
//     int enemy_count = total_cells * enemy_percent_dist(gen) / 100;
//     enemy_count = max(1, enemy_count);
//     int robot_count = enemy_count + 1;

//     int max_factory_count = min(3, max(1, total_cells / 40));
//     uniform_int_distribution<int> factory_dist(1, max_factory_count);
//     int factory_count = factory_dist(gen);

//     int max_blocks = min(total_cells / 4, total_cells - robot_count - factory_count * 4);
    
//     uniform_int_distribution<int> block_dist(0, max_blocks);
//     int block_count = block_dist(gen);

//     vector<Position> positions = generate_positions(width, height, gen);
//     place_factories(factory_count, positions);
//     place_walls(block_count, positions);
//     place_player(positions);
//     place_enemies(enemy_count, positions);

//     // 2
//     populate_cells(positions, gen);

// };

// vector<Position> GameController::generate_positions(int width, int height,mt19937 gen){
//     vector<Position> positions;

//     for (int y = 0; y < height; y++)
//     {
//         for (int x = 0; x < width; x++)
//             positions.emplace_back(x, y);
//     }
//     // Перемешивает эти координаты случайным образом.
//     shuffle(positions.begin(), positions.end(), gen);
//     return positions;
// };

// void GameController::place_factories(int factory_count, const vector<Position>& positions){
//     int creat = 0;
//     for (const auto& pos : positions) {
//         Factory* fac = field.create_factory(150,100,25,100,Team::ENEMY,pos);
//         if (fac){
//             creat++;
//             if (creat == factory_count)
//                 break;
//         }
//     }
// };

// void GameController::place_walls(int block_count, const vector<Position>& positions){
//     int creat = 0;
//     for (const auto& pos : positions) {
//         if (creat == block_count)
//             break;

//         if (field.is_free_cell(pos)) {
//             Cell* cell = field.get_cell(pos);
//             cell->wall();
//             creat++;
//         }
//     }
// };

// void GameController::place_player(const vector<Position>& positions){
//     for (const auto& pos : positions) {
//         if (field.is_free_cell(pos)) {
//             // player = field.create_robot(100,50,20,5,1,100,5, Team::FRIEND,pos);
//             player = field.create_robot(100,200,20,5,1,100,5, Team::FRIEND,pos);
//             if (player){
//                 player->init_inventory();
//                 break;
//             }
//         }
//     }
// };

// void GameController::place_enemies(int enemy_count, const vector<Position>& positions){
//     int creat = 0;
//     for (const auto& pos : positions) {
//         if (field.is_free_cell(pos)) {
//             Robot* robot = field.create_robot(60,30,10,3,1,50,0, Team::ENEMY,pos);
//             if (robot) {
//                 give_random_enemy_ability(robot);
//                 creat++;
//             }
//             if (creat == enemy_count)
//                 break;
//         }
//     }
// };

// bool GameController::is_game_over() {
//     bool res = false;

//     if (!field.has_robot(player))
//         res = true;
//     else if (!has_enemies())
//         res = true;

//     return res;
// };

// void GameController::collect_player_item(){
//     if (player) {
//         const Position* pos = field.get_robot_position(player);
//         if (pos) {
//             Cell* cell_player = field.get_cell(*pos);
//             if (cell_player) {
//                 const Item* item = cell_player->get_item();
//                 if (item && player->add_item(*item)) {
//                     // inventory.add_item(*item);
//                     // cell_player->remove_item();
//                     cell_player->remove_item();
//                 }
//             }
//         }
//     }
// };

// ..

// 2
bool GameController::process_command(Command com) {
    if (com == Command::END_TURN)
        return true;

    if (com == Command::HEAL || com == Command::AREA_ATTACK) {
        use_player_ability(com);
        return false;
    }

    MoveResult res = MoveResult::NOTHING;

    switch (com) {
        case Command::UP:
            res = field.move_robot(player, Direction::UP);
            break;
        case Command::DOWN:
            res = field.move_robot(player, Direction::DOWN);
            break;
        case Command::LEFT:
            res = field.move_robot(player, Direction::LEFT);
            break;
        case Command::RIGHT:
            res = field.move_robot(player, Direction::RIGHT);
            break;
        default:
            break;
    }

    // доп
    // if (res == MoveResult::MOVED)
    //     collect_player_item();
 
    return res == MoveResult::INTERACTED;
}

void GameController::factory_turn() {
    vector<Factory*> factories = field.get_factorys();
    for (Factory* factory : factories) {
        factory->update_energy();
        if (factory->spawn_possible()) {
            const Position* pos = field.get_factory_position(factory);
            if (pos) {
                Position res = *pos;
                if (field.find_free_pos_around(*pos,2,2,res)) {
                    Robot* robot = field.create_robot(60, 30, 10, 3, 1, 50,0,factory->get_team(),res);
                    if (robot){
                        if (robot->get_team() == Team::ENEMY)
                            give_random_enemy_ability(robot);

                        // give_random_enemy_ability(robot);
                        factory->spawn_done();
                    }
                }
            }
        }
    }
};

void GameController::enemy_turn() {
    for (const auto& rob : field.get_robots()) {
        if (rob->get_team() == Team::ENEMY) {
            rob->speed_update();
            MoveResult res = MoveResult::NOTHING;

            int dx, dy;
            while (rob->get_speed() > 0 && res != MoveResult::INTERACTED) {
                const Position* r_p = field.get_robot_position(player);
                const Position* e_p = field.get_robot_position(rob);

                dx = r_p->get_x() - e_p->get_x();
                dy = r_p->get_y() - e_p->get_y();

                Direction main_dir = choose_direction(dx, dy);

                res = field.move_robot(rob, main_dir);
                // ..
                if (!field.has_robot(player))
                    return;

                if (res == MoveResult::NOTHING) {
                    Direction alt_dir;

                    if (main_dir == Direction::LEFT || main_dir == Direction::RIGHT)
                        alt_dir = get_direction_y(dy);
                    else 
                        alt_dir = get_direction_x(dx);

                    res = field.move_robot(rob, alt_dir);
                    // ..
                    if (!field.has_robot(player))
                        return;

                    if (res == MoveResult::NOTHING)
                        break;
                }
            }
            // 2
            rob->process_slowdown();
        }
    }
};

void GameController::finish_player_turn(){
    game_over = is_game_over();
    if (!game_over) {
        // 2
        player->process_slowdown();
        enemy_turn();
        game_over = is_game_over();
    }

    if (!game_over) {
        factory_turn();
        field.process_burning_all();
        game_over = is_game_over();
    }

    if (!game_over)
        restore_energy();

};

void GameController::begin_player_turn(){
    player->speed_update();
}

GameField& GameController::get_field(){
    return field;
};

Robot* GameController::get_player() const{
    return player;
};

// 2
// void GameController::populate_cells(const vector<Position>& positions, mt19937& gen) {
//     int res;
//     int value;
//     for (const auto& pos : positions) {
//         if (field.is_free_cell(pos)) {
//             uniform_int_distribution<int> dist(1, 100);
//             value = dist(gen);
//             if (value <= 70)
//                 res = 0;
//             else if (value <= 95)
//                 res = 1;
//             else
//                 res = 2;

//             Cell* cell = field.get_cell(pos);
//             for (int i = 0; i < res; i++) {
                
//                 uniform_int_distribution<int> status_dist(0, 3);
//                 int status_type = status_dist(gen);

//                 unique_ptr<IStatus> status;
//                 if (status_type == 0)
//                     status = make_unique<Shield>(20);
//                 else if (status_type == 1)
//                     status = make_unique<Burning>(3);
//                 else if (status_type == 2)
//                     status = make_unique<Slowdown>(1);
//                 else if (status_type == 3)
//                     status = make_unique<Overload>();
//                 cell->add_status(move(status));
//             }

//             if (dist(gen) <= 15) {
//                 uniform_int_distribution<int> item_dist(0, (int)ItemType::COUNT - 1);
//                 ItemType type = (ItemType)item_dist(gen);
//                 int values[] = {20, 50, 10};
//                 // cell->add_item(Item(type, values[(int)type]));
//                 cell->add_status(make_unique<ItemPickup>(Item(type, values[(int)type])));
//             }
//         }
//     }
// }

// 2
bool GameController::has_available_actions(){
    bool res = false;
    if (player->get_speed() > 0)
        res = true;

    if (!res) {
        for (int i = 0; i < (int)AbilityType::COUNT && !res; i++) {
            AbilityType type = (AbilityType)i;
            res = player->can_use_ability(type);
        }
    }

    if (!res) {
        for (int i = 0; i < (int)ItemType::COUNT && !res; i++) {
            ItemType type = (ItemType)i;
            res = player->can_use_item(type);
        }
    }
    return res;
}

bool GameController::use_player_ability(Command com, const Position* target){
    AbilityType type;
    switch (com) {
        case Command::HEAL:
            type = AbilityType::HEAL;
            break;

        case Command::AREA_ATTACK:
            type = AbilityType::AREA_ATTACK;
            break;

        case Command::TELEPORT:
            type = AbilityType::TELEPORT;
            break;

        case Command::RANGED_ATTACK:
            type = AbilityType::RANGED_ATTACK;
            break;
        default:
            return false;
    }

    return player && player->use_ability(type, field, target);
};


bool GameController::teleport_player(int dx, int dy){
    bool res = false;
    const Position* pos = field.get_robot_position(player);
    if (pos) {
        Position target = {pos->get_x()+dx,pos->get_y()-dy};
        res = use_player_ability(Command::TELEPORT, &target);
    }

    // // доп
    // if (res)
    //     collect_player_item();
    
    return res;
};

vector<Robot*> GameController::get_ranged_targets() {
    vector<Robot*> res;

    // RangedAttack* ability = dynamic_cast<RangedAttack*>(player->get_ability(AbilityType::RANGED_ATTACK));
    if (player->can_use_ability(AbilityType::RANGED_ATTACK)){
        int range = player->get_ranged_range();
        const Position* pos = field.get_robot_position(player);
        if (pos) {
            for (const auto& r : field.get_robots()) {
                if (r != player && r->get_team() != player->get_team()) {
                    const Position* pos_r = field.get_robot_position(r);
                    if (pos_r && r->get_hp() > 0) {
                        if (pow(pos->get_x()-pos_r->get_x(),2) + pow(pos->get_y()-pos_r->get_y(),2) <= pow(range,2)) {
                            res.push_back(r);
                        }
                    }
                }
            }
        }
    }
    return res;
}

bool GameController::ranged_attack_player(int choice){
    bool res = false;
    vector<Robot*> robots = get_ranged_targets();
    if (choice >=1 && choice <= (int)robots.size()) {
        Robot* rB = robots[choice-1];
        const Position* pos_rB = field.get_robot_position(rB);
        if (pos_rB) {
            res = use_player_ability(Command::RANGED_ATTACK, pos_rB);
        }
    }
    return res;
};

// void GameController::give_ability(Robot* robot, AbilityType type){
//     if (robot) {
//         IAbility* abil = robot->get_ability(type);
//         if (abil) {
//             abil->upgrade();
//         } else {
//             switch (type) {
//                 case AbilityType::HEAL:
//                     robot->add_ability(type, make_unique<Heal>());
//                     break;

//                 case AbilityType::AREA_ATTACK:
//                     robot->add_ability(type, make_unique<AreaAttack>());
//                     break;

//                 case AbilityType::TELEPORT:
//                     robot->add_ability(type, make_unique<Teleport>());
//                     break;

//                 case AbilityType::RANGED_ATTACK:
//                     robot->add_ability(type, make_unique<RangedAttack>());
//                     break;
//                 default:
//                     break;
//             }
//         }
//     }
// };

// лб2-3
void GameController::give_ability(Robot* robot, AbilityType type) {
    if (robot)
        robot->give_ability(type);
}


void GameController::give_random_enemy_ability(Robot* robot){
    uniform_int_distribution<int> dist(0, 1);
    AbilityType type = dist(gen) == 0 ? AbilityType::HEAL : AbilityType::TELEPORT;
    give_ability(robot, type);
};

bool GameController::set_starting_ability(AbilityType type){
    bool res = false;
    bool end = false;
    if (player) {
        if (type >= AbilityType::HEAL && type < AbilityType::COUNT) {
            for (int i = 0; i < (int)AbilityType::COUNT && !end; i++) {
                AbilityType ability_type = (AbilityType)(i);

                if (player->get_ability(ability_type))
                    end = true;
            }
            if (!end) {
                give_ability(player, type);
                res = true;
            }
            
        }
    }
    return res;
};

bool GameController::upgrade_robot_ability(Robot* robot, AbilityType type){
    bool res = false;
    if (robot) {
        if (type >= AbilityType::HEAL && type < AbilityType::COUNT) {
            give_ability(robot, type);
            res = robot->spend_ability_upgrade();
        }
    }
    return res;
};

bool GameController::use_player_item(ItemType type) {
    return player && player->use_item(type);
}

const Inventory* GameController::get_inventory() const {
    const Inventory* res = nullptr;
    if (player)
        res = player->get_inventory();
    return res;
}

template <typename LevelStrategy>
GameController::GameController(int width, int height, LevelStrategy& strategy, int level): field(width, height){
    player = strategy.generate(field, gen, width, height, level);
    if (!player)
        throw runtime_error("Failed to create player");
}

bool GameController::is_player_alive() {
    return player && field.has_robot(player);
}

bool GameController::is_level_completed() {
    return is_player_alive() && !has_enemies();
}

// уростил
bool GameController::is_game_over() {
    return !is_player_alive() || is_level_completed();
}

// 3
GameController::GameController(GameField&& restored_field, Position player_pos) : field(move(restored_field)) {
    player = field.get_robot_at(player_pos);
}

template GameController::GameController(int, int, FixedLevels&, int);
template GameController::GameController(int, int, RandomLevels<5>&, int);
template GameController::GameController(int, int, EndlessLevels&, int);