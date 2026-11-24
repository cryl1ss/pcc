#ifndef PCC_SEMESTRALKA_GAME_ENGINE_HPP
#define PCC_SEMESTRALKA_GAME_ENGINE_HPP

#include "game_state.hpp"

class game_engine {
private:
    game_state state;

    void init_level();
    void input_loop();
    void logic_loop();
    void render_loop();
    void reset_game();

public:
    game_engine();
    ~game_engine();

    void run();
};

#endif