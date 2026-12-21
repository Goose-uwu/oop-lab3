#include "renderer.hpp"

// добавил
template <bool CustomStyle>
Renderer<CustomStyle>::Renderer() {
    init_default_style();

    if constexpr (CustomStyle) {
        if (!load_style("visualization.txt"))
            render_message("Ошибка загрузки визуализации. Используется стандартная.");
    }
}

template <bool CustomStyle>
string Renderer<CustomStyle>::render_cell_content(GameField& field, Position position, Robot* player, int line){
    string res = "   ";
    Cell* cell = field.get_cell(position);
    if (cell->is_blocked() && !cell->is_occupied()) {
        // res = "###";
        res = get_symbol(RenderEntity::WALL, 3);
        remember_wall(position);
    } else if (line == 0) {
        res = to_string(cell->get_difficulty())+"  ";
    } else if (line == 1) {
        if (cell->is_occupied()) {
            Robot* r = field.get_robot_at(position);
            if (r) {
                res =" ";
                if (r->get_team() == Team::FRIEND) {
                    if (r == player)
                            // res += colors.blue + "P" + colors.reset + " ";
                            res += get_symbol(RenderEntity::PLAYER) + " ";
                    else
                        // res += "R ";
                        res += get_symbol(RenderEntity::ALLY) + " ";
                } else
                    // res +=  colors.red + "E" + colors.reset + " ";
                    res += get_symbol(RenderEntity::ENEMY) + " ";
            } else
                // res = " " + colors.green + "F" + colors.reset + " ";
                res = " " + get_symbol(RenderEntity::FACTORY) + " ";
        }
    } else if (line == 2) {
        res = "";
        // const string symbols[] = {"H","B","S","O",colors.green + "h" + colors.reset,colors.green + "e" + colors.reset,colors.green + "a" + colors.reset};
        int count = cell->get_status_count();
        for (int i = 0; i < count; i++) {
            const IStatus* status = cell->get_status(i);
            if (status) {
                int type = (int)status->get_type();
                if (type >= 0 && type < (int)StatusType::COUNT)
                    // res += symbols[type];
                    res += get_symbol((RenderEntity)((int)RenderEntity::SHIELD + type));
                else
                    res += " ";
            } else 
                res += " ";
        }

        for (int i = count; i < 3; i++)
            res += " ";
    
    }
    return res;
};

template <bool CustomStyle>
void Renderer<CustomStyle>::boundary(GameField& field){
    for (int i = 0; i < field.get_width(); i++)
        cout << "+---";
    cout << "+\n";
}

template <bool CustomStyle>
void Renderer<CustomStyle>::clear_screen() {
    cout << "\033[2J\033[H";
}

template <bool CustomStyle>
void Renderer<CustomStyle>::boundary_subtitle(){
    cout << "=============================\n";
}


// расширил
template <bool CustomStyle>
void Renderer<CustomStyle>::info_subtitle(Robot* player, const map<Command, char>& bindings) {
    if (player){
        if (player->get_speed() > 0) {
            cout << "UP[" << bindings.at(Command::UP) << "]  LEFT[" << bindings.at(Command::LEFT) << "]  DOWN[" << bindings.at(Command::DOWN) << "]  RIGHT[" << bindings.at(Command::RIGHT) << "]\n";
        }

        if (player->get_ability(AbilityType::HEAL))
            cout << "HEAL[H] ";

        if (player->get_ability(AbilityType::AREA_ATTACK))
            cout << "AREA ATTACK[F] ";

        if (player->get_ability(AbilityType::RANGED_ATTACK))
            cout << "RANGED ATTACK[R] ";

        if (player->get_ability(AbilityType::TELEPORT))
            cout << "TELEPORT[T] ";
        cout << "\n";
    }
    cout << "INVENTORY[I] END TURN[E]\n\n";

    cout << "SAVE[" << bindings.at(Command::SAVE) << "]  LOAD[" << bindings.at(Command::LOAD) << "]  EXIT[" << bindings.at(Command::EXIT_TO_MENU) << "]\n";

    cout << "VIEW[V]: ";

    switch (mode) {
        case RenderMode::NORMAL:
            cout << "NORMAL";
            break;
        case RenderMode::ENEMIES:
            cout << "ENEMIES";
            break;
        case RenderMode::WALLS:
            cout << "WALLS";
            break;
        case RenderMode::STATUSES:
            cout << "STATUSES";
            break;
        default:
            break;
    }

    cout << '\n';
}

template <bool CustomStyle>
void Renderer<CustomStyle>::subtitle(Robot* player, const map<Command, char>& bindings){
    boundary_subtitle();
    info_subtitle(player, bindings);
    boundary_subtitle();
    cout << "Введите ход: ";
}

template <bool CustomStyle>
void Renderer<CustomStyle>::game_over(bool win) {
    clear_screen();
    boundary_subtitle();
    if (win)
        cout << "          YOU WIN!\n";
    else
        cout << "         GAME OVER\n";
    boundary_subtitle();
};

template <bool CustomStyle>
bool Renderer<CustomStyle>::is_known_wall(Position position) {
    bool res = false;

    for (const auto& wall : known_walls) {
        if (wall.get_x() == position.get_x() &&
            wall.get_y() == position.get_y()) {
            res = true;
            break;
        }
    }

    return res;
}

template <bool CustomStyle>
void Renderer<CustomStyle>::remember_wall(Position position) {
    if (!is_known_wall(position))
        known_walls.push_back(position);
}

// ..
// 2
template <bool CustomStyle>
void Renderer<CustomStyle>::render_visit(GameField& field, Robot* player){
    clear_screen();

    boundary(field);
    const Position* pos_r = field.get_robot_position(player);
    for (int y = 0; y < field.get_height(); y++)
    {   
        for (int line = 0; line < 3; line++) {
            for (int x = 0; x < field.get_width(); x++){
                Position pos(x,y);
                if (pow(pos_r->get_x() - x, 2) + pow(pos_r->get_y() - y, 2) <= pow(player->get_visibility(), 2)) {
                    // cout << "|" << render_cell_content(field, pos, player, line);
                    Cell* cell = field.get_cell(pos);

                    cout << "|";

                    switch (mode) {
                        case RenderMode::ENEMIES: {
                            Robot* robot = field.get_robot_at(pos);
                            if (robot && robot->get_team() == Team::ENEMY)
                                cout << colors.bg_red;
                            break;
                        }

                        case RenderMode::WALLS:
                            if (cell->is_blocked() && !cell->is_occupied())
                                cout << colors.bg_yellow;
                            break;

                        case RenderMode::STATUSES:
                            if (cell->get_status_count() > 0)
                                cout << colors.bg_cyan;
                            break;

                        case RenderMode::NORMAL:
                        default:
                            break;
                    }

                    cout << render_cell_content(field, pos, player, line);
                    cout << colors.reset;
                }
                else if (is_known_wall(pos)) {
                    // cout << "|" << "###";
                    cout << "|" << get_symbol(RenderEntity::WALL, 3);
                }
                else {
                    if (line==0 || line==2) {
                        cout << "|" << "   ";
                    } else if (line==1) {
                        // cout << "|" << " ? ";
                        cout << "| " << get_symbol(RenderEntity::UNKNOWN) << " ";
                    }
                } 
            }
            cout << "|\n";
        }
        boundary(field);
    }
    stats_player(player);
}

// добавил
template <bool CustomStyle>
void Renderer<CustomStyle>::stats_player(const Robot* player) {
    if (player) {

        boundary_subtitle();
        cout << "HP: " << player->get_hp() << "/" << player->get_max_hp()
            << " | Shield: " << player->get_shield()
            << " | Energy: " << player->get_energy() << "/" << player->get_max_energy()
            << " | Speed: " << player->get_speed()
            << " | Attack: " << player->get_attack()
            << " | Rank: " << player->get_rank()
            << '\n';
    }
}

// 2
template <bool CustomStyle>
void Renderer<CustomStyle>::render_offset_prompt() {
    cout << "Введите смещение (X Y): ";
}

template <bool CustomStyle>
void Renderer<CustomStyle>::render_ranged_targets(const vector<Robot*>& targets,const GameField& field,Robot* player){
    boundary_subtitle();

    const Position* player_pos = field.get_robot_position(player);
    int i = 1;
    for (const auto& robot : targets) {
        const Position* robot_pos = field.get_robot_position(robot);

        if (player_pos && robot_pos) {
            int dx = robot_pos->get_x() - player_pos->get_x();
            int dy = robot_pos->get_y() - player_pos->get_y();

            // 
            cout << i <<". HP: "<< robot->get_hp() <<" | X: "<< showpos << dx <<", Y: "<< dy << noshowpos << '\n';
            i++;
        }
    }
    cout << "0. Отмена\n";
    boundary_subtitle();
}

template <bool CustomStyle>
void Renderer<CustomStyle>::render_ability_menu() {
    boundary_subtitle();

    cout << "Выбор способности:\n"
         << "1. Лечение\n"
         << "2. Удар вокруг\n"
         << "3. Дальний удар\n"
         << "4. Телепортация\n"
         << "\nВыберите способность: ";
}

template <bool CustomStyle>
void Renderer<CustomStyle>::render_ability_upgrade_menu(Robot* player) {
    if (player){
        boundary_subtitle();
        cout << "Выбор улучшения способности:\n";
        const char* names[] = {"Лечение","Удар вокруг","Дальний удар","Телепортация"};
        const char* upgrade_effects[] = {"Увеличение лечения","Увеличение радиуса","Урон +15","Стоимость энергии -10"};

        for (int i = 0; i < (int)AbilityType::COUNT; i++) {
            AbilityType type = (AbilityType)i;
            cout << i + 1 << ". " << names[i];
            if (player->get_ability(type))
                cout << " [" << upgrade_effects[i] <<"]";
            else
                cout << " [Получить]";
            cout << '\n';
        }
        cout << "\nВыберите способность: ";
    }
}

template <bool CustomStyle>
void Renderer<CustomStyle>::render_inventory(const Inventory& inventory) {
    boundary_subtitle();
    cout << "ИНВЕНТАРЬ\n\n";
    const char* names[] = {"Лечение", "Энергия", "Усиление атаки"};
    const char* effects[] = {" HP", " энергии", " урона"};

    for (int i = 0; i < (int)ItemType::COUNT; i++) {
        ItemType type = (ItemType)i;
        const Item* item = inventory.get_item(type);

        if (item) {
            cout << i + 1 << ". " << names[i]
                 << " (+" << item->get_value() << effects[i] << ")"
                 << " x" << inventory.get_count(type) << '\n';
        }
    }

    cout << "\n0. Назад\n\n";
    cout << "Выберите предмет: ";
}

template <bool CustomStyle>
void Renderer<CustomStyle>::next_mode() {
    int next = ((int)mode + 1) % (int)RenderMode::COUNT;
    mode = (RenderMode)next;
}

template <bool CustomStyle>
void Renderer<CustomStyle>::render_main_menu() {
    boundary_subtitle();

    cout << "ГЛАВНОЕ МЕНЮ\n\n";
    cout << "1. Фиксированные уровни\n";
    cout << "2. Случайные уровни\n";
    cout << "3. Бесконечный режим\n";
    cout << "4. Загрузить игру\n";
    cout << "0. Выход\n\n";
    cout << "Ваш выбор: ";
}

template <bool CustomStyle>
void Renderer<CustomStyle>::render_message(const std::string& message) {
    cout << message << '\n';
}


template <bool CustomStyle>
void Renderer<CustomStyle>::init_default_style() {
    // стандартный ANSI
    const array<Symbol, (int)RenderEntity::COUNT> defaults = {{{'P', 34},{'R', 39},{'E', 31},{'F', 32},{'#', 39},{'?', 39},{'H', 39},{'B', 39},{'S', 39},{'O', 39},{'h', 32},{'e', 32},{'a', 32}}};
    for (auto& style : symbols)
        style = defaults;
}

template <bool CustomStyle>
string Renderer<CustomStyle>::get_symbol(RenderEntity entity, int count) const {
    const Symbol& symbol = symbols[(int)mode][(int)entity];

    return "\033[" + to_string(symbol.color) + "m" +
        string(count, symbol.value) + "\033[39m";
}

template <bool CustomStyle>
bool Renderer<CustomStyle>::load_style(const string& filename) {
    ifstream file(filename);
    auto loaded = symbols;
    bool res = true;
    for (auto& style : loaded) {
        for (auto& symbol : style) {
            string value;
            int color;
            if (!(file >> value >> color) || value.size() != 1 || value[0] < '!' || value[0] > '~' || !((color >= 30 && color <= 37) || color == 39)) {
                res = false;
                break;
            }
            symbol = {value[0], color};
        }
        if (!res)
            break;
    }

    string extra;
    if (res && (file >> extra || file.bad() || !file.eof()))
        res = false;

    if (res)
        symbols = loaded;

    return res;
}


template class Renderer<false>;
template class Renderer<true>;