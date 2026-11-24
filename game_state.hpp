#ifndef PCC_SEMESTRALKA_GAME_STATE_HPP
#define PCC_SEMESTRALKA_GAME_STATE_HPP

#include <vector>
#include <atomic>
#include <mutex>
#include "entity.hpp"
#include "lane.hpp"

struct game_state {
    int width{50};
    int height{18};
    chicken player;
    float player_subpixel_x{25.0f};
    std::vector<lane> lanes;
    bool game_over{false};

    int score{0};
    int lives{3};
    // Decide whether to do multiple levels;
    int level{1};

    std::atomic<bool> is_running{true}; // That's because this will be shared across multiple threads
    mutable std::mutex state_mutex;

    game_state() : player(position{25, 17}) {}
};

#endif