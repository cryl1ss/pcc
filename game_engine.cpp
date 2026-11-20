#include <iostream>
#include <thread>
#include <chrono>
#include <sstream>
#include <cstdio>
#include "game_engine.hpp"
#include "terminal.hpp"

game_engine::game_engine() {
    init_level();
}

game_engine::~game_engine() {
    terminal::disable_raw_mode();
}

void game_engine::init_level() {
    // TODO: fill up lanes and add obstacles into them
}

void game_engine::run() {
    terminal::enable_raw_mode();

    std::thread t_input(&game_engine::input_loop, this);
    std::thread t_logic(&game_engine::logic_loop, this);
    std::thread t_render(&game_engine::render_loop, this);

    if (t_input.joinable()) t_input.join();
    if (t_logic.joinable()) t_logic.join();
    if (t_render.joinable()) t_render.join();

    terminal::disable_raw_mode();
}

void game_engine::input_loop() {
    while (state.is_running) {
        int c = std::getchar();
        if (c == EOF) {
            std::clearerr(stdin);
            continue;
        }

        std::lock_guard<std::mutex> lock(state.state_mutex);
        if (c == 'q' || c == 27) { // 27 is ASCII for ESC
            state.is_running = false;
        }
        // TODO: WASD movement
    }
}

void game_engine::logic_loop() {
    while (state.is_running) {
        {
            std::lock_guard<std::mutex> lock(state.state_mutex);
            // TODO: lane update, collision checking, end checking
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(30));
    }
}

void game_engine::render_loop() {
    while (state.is_running) {
        std::ostringstream frame;
        {
            std::lock_guard<std::mutex> lock(state.state_mutex);
            // TODO: building the frame
        }
        std::cout << frame.str() << std::flush;
        std::this_thread::sleep_for(std::chrono::milliseconds(33));
    }
}