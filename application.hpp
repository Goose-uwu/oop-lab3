#pragma once
#include <exception>
using std::exception;

#include <variant>
using std::variant;

#include "input.hpp"
#include "game_control.hpp"
#include "renderer.hpp"

#include "heal.hpp"
#include "robot.hpp"

#include "game.hpp"
#include "random_levels.hpp"
#include "fixed_levels.hpp"
#include "endless_levels.hpp"

#include "save_manager.hpp"


class Application
{
private:
    using Session = variant<Game<FixedLevels>,Game<RandomLevels<5>>,Game<EndlessLevels>>;

    Input input;

    template <typename LevelStrategy>
    void run_game(Game<LevelStrategy>& session, int mode,bool fresh, unique_ptr<Session>& next_session);

    Renderer<true> renderer;

    template <typename LevelStrategy>
    bool run_level(Game<LevelStrategy>& session, int mode,unique_ptr<Session>& next_session);
    
    SaveManager save_manager;
    unique_ptr<Session> load_game();

public:
    Application() = default;
    void run();
};


