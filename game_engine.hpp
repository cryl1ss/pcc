#ifndef PCC_SEMESTRALKA_GAME_ENGINE_HPP
#define PCC_SEMESTRALKA_GAME_ENGINE_HPP

#include "game_state.hpp"
#include "arg_parser.hpp"

class game_engine {
private:
    game_config config;
    game_state state;

    void init_level();
    void input_loop();
    void logic_loop();
    void render_loop();
    void reset_game();

public:
    explicit game_engine(const game_config& config = game_config());
    ~game_engine();

    void run();
};

#endif