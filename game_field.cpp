#include "game_field.hpp"

GameField::GameField(int width, int height): gen(random_device{}()) {
    if (width < 5 || height< 5) 
        throw invalid_argument("Error! Incorrect characteristics GameField.");

    this->width = width;
    this->height = height;
    for (int y = 0; y < height; y++)
    {
        vector<Cell> row;
        for (int x = 0; x < width; x++) 
        {
            int difficulty = generate_difficulty();
            // Cell cell(Position(x,y),false,difficulty);
            // row.push_back(cell);
            row.emplace_back(Position(x,y), false, difficulty);
        }
        cells.push_back(move(row));
    }
};

int GameField::get_width() const{
    return width;
};
int GameField::get_height() const{
    return height;
};

bool GameField::is_inside(Position position) const {
    bool res = false;
    if (position.get_x() >=0 && position.get_x()<width &&\
        position.get_y() >=0 && position.get_y()<height)
            res = true;
    return res;
};

Cell* GameField::get_cell(Position position) {
    Cell* cell =nullptr;
    if (is_inside(position))
        cell = &cells[position.get_y()][position.get_x()];
    
    return cell;
};
// 
// 
int GameField::generate_difficulty() {
    int res;
    uniform_int_distribution<int> dist(1, 100);
    int value = dist(gen);
    if (value <= 70)
        res = 1;
    else if (value <= 90)
        res = 2;
    else
        res = 3;
    return res;
};

bool GameField::add_robot(Robot* robot, Position position) {
    bool res = false;
    if (robot && is_inside(position))
    {
        Cell* cell = get_cell(position);
        if (cell && !cell->is_blocked() && !cell->is_occupied()) {
            if (robot_pos.find(robot) == robot_pos.end()) {
                robot_pos.emplace(robot, position);
                robot->speed_move(cell->get_difficulty());

                cell->occupy();
                res = true;
            }
        }
    }
    return res;
};

Robot* GameField::create_robot(int max_hp,int max_energy, int attack, int max_speed, \
        int rank, int exp_next_rank, int visibility, Team team, Position position) {
    robots.emplace_back(max_hp, max_energy, attack, max_speed, \
        rank, exp_next_rank, team, visibility);
    Robot* robot = &robots.back();
    if (!(add_robot(robot, position))) {
        robots.pop_back();
        robot = nullptr;
    }
    return robot;
}

void GameField::remove_robot(Robot* robot) {
    auto it = robot_pos.find(robot);
    if (it != robot_pos.end()) {
        Cell* cell = get_cell(it->second);
        cell->free();
        robot_pos.erase(it);
        for (auto r = robots.begin(); r != robots.end(); r++) {
            if (&(*r) == robot) {
                robots.erase(r);
                break;
            }
        }
        robot = nullptr;
    }
};

const Position* GameField::get_robot_position(Robot* robot) const {
    const Position* pos = nullptr;
    auto it = robot_pos.find(robot);
    if (it != robot_pos.end()) {
        pos = &it->second;
    }
    return pos;
};

Robot* GameField::get_robot_at(Position position) {
    Robot* r = nullptr;
    for (const auto& entry : robot_pos)
    {
        if (entry.second.get_x() == position.get_x() &&\
            entry.second.get_y() == position.get_y())
            r = entry.first;
        
    }
    return r;
};

Position GameField::get_next_position(Position pos, Direction direction) const {
    int x = pos.get_x();
    int y = pos.get_y();

    if (direction == Direction::UP) 
        y--;
    else if (direction == Direction::DOWN)
        y++;
    else if (direction == Direction::LEFT)
        x--;
    else if (direction == Direction::RIGHT)
        x++;

    return Position(x, y);
}

bool GameField::has_enough_movement(Robot* robot, Cell* cell) {
    return robot->get_speed() - cell->get_difficulty() >=0 ? true : false;
};

// 2 -- переделка
MoveResult GameField::move_robot(Robot* robot, Direction direction) {
    MoveResult res = MoveResult::NOTHING;
    if (robot) {
        const Position* pos = get_robot_position(robot);
        if (pos) {
            Position new_pos = get_next_position(*pos,direction);

            if (is_inside(new_pos)) {
                Cell* cell = get_cell(*pos);
                Cell* cell_new = get_cell(new_pos);

                if (!cell_new->is_blocked()) {
                    if (has_enough_movement(robot,cell_new)) {
                        // -- вынес в отдельные дабы не дублировать с телепортом
                        relocate_robot(robot,cell, cell_new);
                        robot->speed_move(cell_new->get_difficulty());
                        apply_cell_status(robot, cell_new);
                        // 
                        res = MoveResult::MOVED; 
                    }
                } else if (cell_new->is_occupied()) {
                    Robot* rB = get_robot_at(new_pos);
                    if (rB) {
                        robot->interact(rB);
                        if (rB->get_hp() == 0)
                            remove_robot(rB);
                        res = MoveResult::INTERACTED;
                    } else {
                        Factory* fB = get_factory_at(new_pos);
                        if (fB) {
                            if (robot->get_team() != fB->get_team()) {
                                fB->damage(robot->get_attack());
                                if (fB->get_hp() == 0)
                                    remove_factory(fB);

                                res = MoveResult::INTERACTED;
                            }
                        }
                    }
                }
            } 
        }
    }
    return res;
};

vector<Robot*> GameField::get_robots() {
    vector<Robot*> res;
    for (const auto& entry : robot_pos)
        res.push_back(entry.first);
    return res;
}


// ...
vector<Factory*> GameField::get_factorys() {
    vector<Factory*> res;
    for (const auto& entry : factory_pos)
        res.push_back(entry.first);
    return res;
}

bool GameField::is_free_cell(Position position) {
    Cell* cell = get_cell(position);
    return cell && !cell->is_blocked() && !cell->is_occupied();
}

bool GameField::add_factory(Factory* factory, Position position) {
    bool res = false;
    Position positions[4] = {position, Position(position.get_x() + 1, position.get_y()), \
                            Position(position.get_x(), position.get_y() + 1), \
                            Position(position.get_x() + 1, position.get_y() + 1)};
    bool free = true;
    if (factory && factory_pos.find(factory) == factory_pos.end()) {
        for (int i = 0; i < 4; i++) {
            if (!(is_inside(positions[i]) && is_free_cell(positions[i]))) {
                free = false;
                break;
            }
        }
        if (free) {
            factory_pos.emplace(factory, position);
            for (int i = 0; i < 4; i++) {
                Cell* cell = get_cell(positions[i]);
                cell->occupy();
            }
            res = true;
        }
    }
    return res;
};

Factory* GameField::create_factory(int max_hp,int max_energy,int energy_restore, int spawn_cost, Team team, Position position) {
    factories.emplace_back(max_hp, max_energy, energy_restore, spawn_cost, team);
    Factory* factory = &factories.back();
    if (!(add_factory(factory, position))) {
        factories.pop_back();
        factory = nullptr;
    }
    return factory;
}

void GameField::remove_factory(Factory* factory) {
    auto it = factory_pos.find(factory);
    if (it != factory_pos.end()) {
        Position pos = it->second;
        Position poss[4] = {pos, Position(pos.get_x() + 1, pos.get_y()), \
                            Position(pos.get_x(), pos.get_y() + 1), \
                            Position(pos.get_x() + 1, pos.get_y() + 1)};
        for (int i = 0; i < 4; i++) {
            Cell* cell = get_cell(poss[i]);
            cell->free();
        }
        factory_pos.erase(it);
        for (auto r = factories.begin(); r != factories.end(); r++) {
            if (&(*r) == factory) {
                factories.erase(r);
                break;
            }
        }
    }
};

const Position* GameField::get_factory_position(Factory* factory) const {
    const Position* pos = nullptr;
    auto it = factory_pos.find(factory);
    if (it != factory_pos.end()) {
        pos = &it->second;
    }
    return pos;
};

Factory* GameField::get_factory_at(Position position){
    Factory* res = nullptr;

    for (const auto& entry : factory_pos) {
        Position pos = entry.second;

        if (position.get_x() >= pos.get_x() &&
                position.get_x() <= pos.get_x() + 1 &&
                position.get_y() >= pos.get_y() &&
                position.get_y() <= pos.get_y() + 1) {
            res = entry.first;
            break;
        }
    }
    return res;
};

// 
bool GameField::find_free_pos_around(Position top_left,int object_width,int object_height,Position& result){
    bool res = false;
    for (int y = top_left.get_y()+object_height; y > top_left.get_y() && !res; y--) {
        for (int x = top_left.get_x()+object_width; x > top_left.get_x() && !res; x--) {
            Position pos(x, y);
            if (is_inside(pos) && is_free_cell(pos)) {
                result = pos;
                res = true;
            }
        }
    }
    return res;
};

bool GameField::has_robot(Robot* robot) const {
    return robot_pos.find(robot) != robot_pos.end();
}


// 
void GameField::process_burning_all(){
    for (auto it = robots.begin(); it != robots.end();) {
        Robot* robot = &(*it);
        it++;
        robot->process_burning();
        if (robot->get_hp() == 0)
            remove_robot(robot);
    }

};

// 2
void GameField::relocate_robot(Robot* robot, Cell* old_cell, Cell* new_cell){
    old_cell->free();
    new_cell->occupy();
    robot_pos.at(robot) = new_cell->get_position();;
};

// void GameField::apply_cell_status(Robot* robot, Cell* cell_new){
//     if (cell_new->get_status_count() > 0)
//     {
//         uniform_int_distribution<int> dist(0, cell_new->get_status_count()-1);
//         int value = dist(gen);
//         unique_ptr<IStatus> res = cell_new->take_status(value);
//         // bool is_slowdown = dynamic_cast<Slowdown*>(res.get()) != nullptr;
//         // robot->add_status(move(res));
//         // if (is_slowdown){
//         //     robot->speed_update();
//         // }
//         if (res)
//             res->apply(*robot);
//     }
// };

// 2
bool GameField::teleport_robot(Robot* robot, const Position& target){
    bool res = false;
    if (robot) {
        if (is_inside(target)) {
            const Position* pos = get_robot_position(robot);
            if (pos){
                Cell* cell = get_cell(*pos);
                Cell* cell_new = get_cell(target);
                if (is_free_cell(target)) {
                    relocate_robot(robot,cell, cell_new);
                    apply_cell_status(robot, cell_new);
                    res = true;
                }
            }
        }
    }
    return res;
};


// лб2-3
void GameField::apply_cell_status(Robot* robot, Cell* cell_new) {
    if (cell_new->get_status_count() > 0) {
        uniform_int_distribution<int> dist(0, cell_new->get_status_count() - 1);
        int value = dist(gen);
        cell_new->apply_status(value, *robot);
    }
}