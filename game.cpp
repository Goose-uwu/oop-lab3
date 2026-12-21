#include "game.hpp"

template <typename LevelStrategy>
Game<LevelStrategy>::Game(int width, int height, LevelStrategy strategy): strategy(move(strategy)), width(width), height(height) {
    controller = make_unique<GameController>(width, height, this->strategy, level);
    controller->begin_player_turn();
}

template <typename LevelStrategy>
Game<LevelStrategy>::Game(LevelStrategy strategy, int level, unique_ptr<GameController> restored_controller): strategy(move(strategy)), level(level), controller(move(restored_controller)) {
    if (!controller || !this->strategy.has_level(level))
        throw runtime_error("Error! Incorrect saved game.");
    
    width = controller->get_field().get_width();
    height = controller->get_field().get_height();
}

template <typename LevelStrategy>
GameController& Game<LevelStrategy>::get_controller() {
    return *controller;
}

template <typename LevelStrategy>
int Game<LevelStrategy>::get_level() const {
    return level;
}

template <typename LevelStrategy>
bool Game<LevelStrategy>::has_next_level() const {
    return strategy.has_level(level + 1);
}

template <typename LevelStrategy>
bool Game<LevelStrategy>::next_level() {
    bool res = false;
    if (controller->is_level_completed() && has_next_level()) {
        auto new_controller = make_unique<GameController>(
            width, height, strategy, level + 1);
        
        *new_controller->get_player() = *controller->get_player();
        new_controller->get_player()->prepare_next_level();
        new_controller->begin_player_turn();
        
        controller = move(new_controller);
        level++;
        res = true;
    }

    return res;
}

template <typename LevelStrategy>
bool Game<LevelStrategy>::can_player_act() {
    return !controller->is_game_over() && controller->has_available_actions();
}

template <typename LevelStrategy>
void Game<LevelStrategy>::update_turn(bool end_requested) {
    if (!controller->is_game_over()) {
        if (end_requested || !controller->has_available_actions()) {
            controller->finish_player_turn();

            if (!controller->is_game_over())
                controller->begin_player_turn();
        }
    }
}

template class Game<FixedLevels>;
template class Game<RandomLevels<5>>;
template class Game<EndlessLevels>;