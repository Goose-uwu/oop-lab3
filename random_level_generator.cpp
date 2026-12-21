#include "random_level_generator.hpp"

RandomLevelGenerator::RandomLevelGenerator(GameField& field,mt19937& gen) : field(field), gen(gen) {}

Robot* RandomLevelGenerator::generate(int width, int height, int level) {
    int total_cells = width * height;

    uniform_int_distribution<int> enemy_percent_dist(7, 13);
    int enemy_count = total_cells * enemy_percent_dist(gen) / 100;
    enemy_count = max(1, enemy_count);
    int robot_count = enemy_count + 1;

    int max_factory_count = min(3, max(1, total_cells / 40));
    uniform_int_distribution<int> factory_dist(1, max_factory_count);
    int factory_count = factory_dist(gen);

    int max_blocks = max(0, min(total_cells / 4,total_cells - robot_count - factory_count * 4));

    uniform_int_distribution<int> block_dist(0, max_blocks);
    int block_count = block_dist(gen);

    vector<Position> positions = generate_positions(width, height);
    place_factories(factory_count, positions);
    place_walls(block_count, positions);
    Robot* player = place_player(positions);
    place_enemies(enemy_count, positions,level);
    populate_cells(positions, level);
    return player;
}

vector<Position> RandomLevelGenerator::generate_positions(int width, int height){
    vector<Position> positions;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++)
            positions.emplace_back(x, y);
    }
    // Перемешивает эти координаты случайным образом.
    shuffle(positions.begin(), positions.end(), gen);
    return positions;
};

void RandomLevelGenerator::place_factories(int factory_count, const vector<Position>& positions){
    int creat = 0;
    for (const auto& pos : positions) {
        Factory* fac = field.create_factory(150,100,25,100,Team::ENEMY,pos);
        if (fac){
            creat++;
            if (creat == factory_count)
                break;
        }
    }
};

void RandomLevelGenerator::place_walls(int block_count, const vector<Position>& positions){
    int creat = 0;
    for (const auto& pos : positions) {
        if (creat == block_count)
            break;

        if (field.is_free_cell(pos)) {
            Cell* cell = field.get_cell(pos);
            cell->wall();
            creat++;
        }
    }
};

Robot* RandomLevelGenerator::place_player(const vector<Position>& positions) {
    Robot* player = nullptr;
    for (const auto& pos : positions) {
        if (field.is_free_cell(pos)) {
            // player = field.create_robot(100,50,20,5,1,100,5, Team::FRIEND,pos);
            player = field.create_robot(100,200,20,5,1,100,5, Team::FRIEND,pos);
            if (player) {
                player->init_inventory();
                break;
            }
        }
    }

    return player;
}

void RandomLevelGenerator::place_enemies(int enemy_count, const vector<Position>& positions, int level){
    int creat = 0;
    int exp = 0;
    int threshold = 50;
    for (int rank = 1; rank < level; rank++) {
        exp += threshold;
        threshold += rank * 20;
    }
    uniform_int_distribution<int> exp_dist(0, 20);
    uniform_int_distribution<int> dist(0, 1);

    for (const auto& pos : positions) {
        if (field.is_free_cell(pos)) {
            Robot* robot = field.create_robot(60,30,10,3,1,50,0, Team::ENEMY,pos);
            if (robot) {
                robot->add_exp(exp + exp_dist(gen));
                // give_random_enemy_ability(robot);
                robot->give_ability(dist(gen) == 0 ? AbilityType::HEAL : AbilityType::TELEPORT);
                creat++;
            }
            if (creat == enemy_count)
                break;
        }
    }
};

void RandomLevelGenerator::populate_cells(const vector<Position>& positions, int level) {
    int res;
    int value;
    int difficulty = min(max(level - 1, 0), 10);
    for (const auto& pos : positions) {
        if (field.is_free_cell(pos)) {
            uniform_int_distribution<int> dist(1, 100);
            value = dist(gen);
            if (value <= 70 - difficulty * 5)
                res = 0;
            else if (value <= 95 - difficulty * 2)
                res = 1;
            else
                res = 2;

            Cell* cell = field.get_cell(pos);
            for (int i = 0; i < res; i++) {
                
                uniform_int_distribution<int> status_dist(0, 3);
                int status_type = status_dist(gen);

                unique_ptr<IStatus> status;
                if (status_type == 0)
                    status = make_unique<Shield>(20);
                else if (status_type == 1)
                    status = make_unique<Burning>(3);
                else if (status_type == 2)
                    status = make_unique<Slowdown>(1);
                else if (status_type == 3)
                    status = make_unique<Overload>();
                cell->add_status(move(status));
            }

            if (dist(gen) <= 15) {
                uniform_int_distribution<int> item_dist(0, (int)ItemType::COUNT - 1);
                ItemType type = (ItemType)item_dist(gen);
                int values[] = {20, 50, 10};
                // cell->add_item(Item(type, values[(int)type]));
                cell->add_status(make_unique<ItemPickup>(Item(type, values[(int)type])));
            }
        }
    }
}