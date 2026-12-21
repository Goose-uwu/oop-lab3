#include "application.hpp"

void Application::run() {
    int choice;
    bool running = true;
    if (!input.get_config_loaded())
        renderer.render_message("Ошибка загрузки управления. Используются стандартные клавиши.");

    while (running) {
        renderer.render_main_menu();

        if (!input.read_choice(choice))
            return;

        try {
            unique_ptr<Session> session;
            bool fresh = choice != 4;

            if (choice == 0) {
                running = false;

            } else if (choice == 1) {
                FixedLevels strategy("levels.txt");
                Game<FixedLevels> game(strategy.get_width(), strategy.get_height(), strategy);
                session = make_unique<Session>(move(game));
                // run_game(session);
            } else if (choice == 2 || choice == 3) {
                int width, height;
                renderer.render_message("Введите ширину поля:");
                if (input.read_choice(width)){
                    renderer.render_message("Введите высоту поля:");
                    if (input.read_choice(height)) {
                        if (choice == 2) {
                            Game<RandomLevels<5>> game(width, height);
                            session = make_unique<Session>(move(game));
                        } else {
                            Game<EndlessLevels> game(width, height);
                            session = make_unique<Session>(move(game));
                        }
                    } else
                        return;
                } else
                    return;

            } else if (choice == 4) {
                session = load_game();
            } else {
                renderer.render_message("Некорректный выбор");
            }
            while (session) {
                unique_ptr<Session> next_session;
                int mode = (int)session->index() + 1;

                visit([&](auto& game) {
                    run_game(game, mode, fresh, next_session);
                }, *session);

                session = move(next_session);
                fresh = false;
            }
        } catch (const exception& error) {
            renderer.render_message(error.what());
        }
    }
}

unique_ptr<Application::Session> Application::load_game() {
    auto loaded = save_manager.load("save.txt");
    unique_ptr<Session> session;

    switch (loaded.mode) {
        case 1: {
            FixedLevels strategy("levels.txt");
            GameField& field = loaded.controller->get_field();
            if (field.get_width() != strategy.get_width() || field.get_height() != strategy.get_height())
                throw runtime_error("Error! Incorrect field size.");
            Game<FixedLevels> game(strategy, loaded.level, move(loaded.controller));
            session = make_unique<Session>(move(game));
            break;
        }
        case 2: {
            Game<RandomLevels<5>> game(RandomLevels<5>{}, loaded.level, move(loaded.controller));
            session = make_unique<Session>(move(game));
            break;
        }
        case 3: {
            Game<EndlessLevels> game(EndlessLevels{}, loaded.level, move(loaded.controller));
            session = make_unique<Session>(move(game));
            break;
        }
        default:
            throw runtime_error("Error! Unknown game mode.");
    }

    return session;
}

template <typename LevelStrategy>
bool Application::run_level(Game<LevelStrategy>& session, int mode, unique_ptr<Session>& next_session) {
    GameController& game = session.get_controller();

    int choice;
    // bool end;
    // AbilityType type;

    renderer.render_visit(game.get_field(), game.get_player());
    renderer.subtitle(game.get_player(), input.get_bindings());

    
    while (!game.is_game_over()) {
        // game.begin_player_turn();
        bool end = false;
        if (session.can_player_act()) {
            // while (!end && !game.is_game_over() && game.has_available_actions()) {
            Command com = input.read_command();
            if (com == Command::EXIT_TO_MENU)
                return false;
                
            if (com == Command::TELEPORT) {
                renderer.render_offset_prompt();

                int dx, dy;
                if (input.read_offset(dx, dy)) {
                    game.teleport_player(dx, dy);
                }
            } else if (com == Command::RANGED_ATTACK) {
                auto targets = game.get_ranged_targets();

                if (!targets.empty()) {
                    renderer.render_ranged_targets(targets, game.get_field(), game.get_player());

                    if (input.read_choice(choice)) {
                        game.ranged_attack_player(choice);
                    }
                }

            } else if (com == Command::INVENTORY) {
                // renderer.render_inventory(game.get_inventory());
                const Inventory* inventory = game.get_inventory();
                if (inventory)
                    renderer.render_inventory(*inventory);

                if (input.read_choice(choice)) {
                    if (choice >= 1 && choice <= (int)ItemType::COUNT) {
                        ItemType type = (ItemType)(choice - 1);
                        game.use_player_item(type);
                    }
                }
            } else if (com == Command::CHANGE_VIEW) {
                renderer.next_mode();
            // добавил
            } else if (com == Command::SAVE) {
                try {
                    save_manager.save("save.txt", mode, session.get_level(), game);
                    renderer.render_message("Игра сохранена.");
                } catch (const std::exception& error) {
                    renderer.render_message(error.what());
                }
            } else if (com == Command::LOAD) {
                try {
                    next_session = load_game();
                    return false;
                } catch (const exception& error) {
                    renderer.render_message(error.what());
                }
            } else {
                end = game.process_command(com);
            }

            while (game.is_player_alive() && game.get_player()->get_count_ability_upgrades() > 0) {
                renderer.render_ability_upgrade_menu(game.get_player());
                if (!input.read_choice(choice))
                    return false;
                if (choice >= 1 && choice <= (int)AbilityType::COUNT) {
                    AbilityType type = (AbilityType)(choice - 1);
                    game.upgrade_robot_ability(game.get_player(), type);
                }
            }
        }
        session.update_turn(end);
        if (!game.is_game_over()) {
            renderer.render_visit(game.get_field(), game.get_player());
            renderer.subtitle(game.get_player(), input.get_bindings());
        }
    }
    return true;
}

template <typename LevelStrategy>
void Application::run_game(Game<LevelStrategy>& session, int mode,bool fresh, unique_ptr<Session>& next_session) {
    int choice;
    bool selected = !fresh;
    if (fresh)
        renderer.render_ability_menu();
    while (!selected && input.read_choice(choice)) {
        if (choice >= 1 && choice <= (int)AbilityType::COUNT) {
            selected = session.get_controller().set_starting_ability((AbilityType)(choice - 1));
        }
    }

    if (selected){
        bool running = true;
        while (running) {
            if (!run_level(session, mode, next_session))
                return;
            running = session.next_level();
        }
        renderer.game_over(session.get_controller().is_player_alive());
    }
}

