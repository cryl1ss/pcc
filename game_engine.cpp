#include <iostream>
#include <thread>
#include <chrono>
#include <sstream>
#include <cstdio>
#include <algorithm>
#include "game_engine.hpp"
#include "terminal.hpp"

game_engine::game_engine(const game_config& config) : config(config) {
    state.lives = config.initial_lives;
    init_level();
}

game_engine::~game_engine() {
    terminal::disable_raw_mode();
}

void game_engine::reset_game() {
    state.score = 0;
    state.lives = config.initial_lives;
    state.level = 1;
    state.game_over = false;

    position start{state.width / 2, state.height - 1};
    state.player.reset(start);
    state.player_subpixel_x = static_cast<float>(start.x);

    init_level();
}

void game_engine::init_level() {
    state.lanes.clear();
    float mult = config.speed_multiplier * (1.0f + static_cast<float>(state.level - 1) * 0.15f);

    // y = 0: finish lane
    state.lanes.emplace_back(0, lane_type::Grass, direction::Right, 0.0f, colors::grass_bg);

    // y = 1..5: river
    state.lanes.emplace_back(1, lane_type::River, direction::Right, 0.35f * mult, colors::river_bg);
    state.lanes.back().add_obstacle(4,  "=========", colors::log_fg, colors::log_bg);
    state.lanes.back().add_obstacle(28, "=========", colors::log_fg, colors::log_bg);

    state.lanes.emplace_back(2, lane_type::River, direction::Left,  0.45f * mult, colors::river_bg);
    state.lanes.back().add_obstacle(10, "=======",   colors::log_fg, colors::log_bg);
    state.lanes.back().add_obstacle(34, "=======",   colors::log_fg, colors::log_bg);

    state.lanes.emplace_back(3, lane_type::River, direction::Right, 0.25f * mult, colors::river_bg);
    state.lanes.back().add_obstacle(2,  "===========", colors::log_fg, colors::log_bg);
    state.lanes.back().add_obstacle(26, "===========", colors::log_fg, colors::log_bg);

    state.lanes.emplace_back(4, lane_type::River, direction::Left,  0.40f * mult, colors::river_bg);
    state.lanes.back().add_obstacle(15, "========",  colors::log_fg, colors::log_bg);
    state.lanes.back().add_obstacle(38, "========",  colors::log_fg, colors::log_bg);

    state.lanes.emplace_back(5, lane_type::River, direction::Right, 0.30f * mult, colors::river_bg);
    state.lanes.back().add_obstacle(6,  "=========", colors::log_fg, colors::log_bg);
    state.lanes.back().add_obstacle(30, "=========", colors::log_fg, colors::log_bg);

    // y = 6..7: middle safe lanes
    state.lanes.emplace_back(6, lane_type::Grass, direction::Right, 0.0f, colors::grass_bg);
    state.lanes.emplace_back(7, lane_type::Grass, direction::Right, 0.0f, colors::grass_bg);

    // y = 8..15: road
    state.lanes.emplace_back(8, lane_type::Road, direction::Left,  0.55f * mult, colors::road_bg);
    state.lanes.back().add_obstacle(8,  "<==>", colors::car_pink);
    state.lanes.back().add_obstacle(32, "<==>", colors::car_cyan);

    state.lanes.emplace_back(9, lane_type::Road, direction::Right, 0.30f * mult, colors::road_bg);
    state.lanes.back().add_obstacle(5,  "[======]", colors::car_orange);
    state.lanes.back().add_obstacle(30, "[======]", colors::car_red);

    state.lanes.emplace_back(10, lane_type::Road, direction::Left, 0.45f * mult, colors::road_bg);
    state.lanes.back().add_obstacle(12, "[===]", colors::car_cyan);
    state.lanes.back().add_obstacle(38, "[===]", colors::car_pink);

    state.lanes.emplace_back(11, lane_type::Road, direction::Right, 0.65f * mult, colors::road_bg);
    state.lanes.back().add_obstacle(20, "<==>", colors::car_red);

    state.lanes.emplace_back(12, lane_type::Road, direction::Left,  0.35f * mult, colors::road_bg);
    state.lanes.back().add_obstacle(3,  "[===]", colors::car_orange);
    state.lanes.back().add_obstacle(22, "[===]", colors::car_cyan);
    state.lanes.back().add_obstacle(40, "[===]", colors::car_red);

    state.lanes.emplace_back(13, lane_type::Road, direction::Right, 0.25f * mult, colors::road_bg);
    state.lanes.back().add_obstacle(10, "[======]", colors::car_pink);
    state.lanes.back().add_obstacle(35, "[======]", colors::car_orange);

    state.lanes.emplace_back(14, lane_type::Road, direction::Left,  0.50f * mult, colors::road_bg);
    state.lanes.back().add_obstacle(16, "[===]", colors::car_red);
    state.lanes.back().add_obstacle(42, "[===]", colors::car_cyan);

    state.lanes.emplace_back(15, lane_type::Road, direction::Right, 0.40f * mult, colors::road_bg);
    state.lanes.back().add_obstacle(4,  "[===]", colors::car_orange);
    state.lanes.back().add_obstacle(27, "[===]", colors::car_pink);

    // y = 16..17: start safe lanes
    state.lanes.emplace_back(16, lane_type::Grass, direction::Right, 0.0f, colors::grass_bg);
    state.lanes.emplace_back(17, lane_type::Grass, direction::Right, 0.0f, colors::grass_bg);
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

        int dx = 0;
        int dy = 0;
        bool quit = false;

        if (c == 27) { // ESC or start of arrow sequence
            int next1 = std::getchar();
            if (next1 == EOF) {
                std::clearerr(stdin);
                quit = true; // this was ESC
            } else if (next1 == '[') {
                int next2 = std::getchar();
                if (next2 == EOF) {
                    std::clearerr(stdin);
                } else if (next2 == 'A') {
                    dy = -1; // up arrow
                } else if (next2 == 'B') {
                    dy = 1;  // down arrow
                } else if (next2 == 'C') {
                    dx = 2;  // right arrow
                } else if (next2 == 'D') {
                    dx = -2; // left arrow
                }
            }
        } else if (c == 'q' || c == 'Q') {
            quit = true;
        } else if (c == 'w' || c == 'W') {
            dy = -1;
        } else if (c == 's' || c == 'S') {
            dy = 1;
        } else if (c == 'd' || c == 'D') {
            dx = 2;
        } else if (c == 'a' || c == 'A') {
            dx = -2;
        }
        bool restart = (c == 'r' || c == 'R');

        if (quit || dx != 0 || dy != 0 || restart) {
            std::lock_guard<std::mutex> lock(state.state_mutex);
            if (quit) {
                state.is_running = false;
            } else if (restart && state.game_over) {
                reset_game();
            } else if (!state.game_over && (dx != 0 || dy != 0)) {
                state.player.move(dx, dy, state.width, state.height);
                state.player_subpixel_x = static_cast<float>(state.player.get_position().x);
            }
        }
    }
}

void game_engine::logic_loop() {
    while (state.is_running) {
        {
            std::lock_guard<std::mutex> lock(state.state_mutex);
            if (!state.game_over) {
                bool died = false;

                for (auto& ln : state.lanes) {
                    ln.update(state.width);

                    float log_drift = 0.0f;
                    if (ln.check_collision(state.player, log_drift)) {
                        died = true;
                    } else if (log_drift != 0.0f) {
                        state.player_subpixel_x += log_drift;
                        state.player.set_x(static_cast<int>(state.player_subpixel_x), state.width);
                    }
                }

                if (died) {
                    state.lives--;
                    if (state.lives <= 0) {
                        state.game_over = true;
                    } else {
                        position start{state.width / 2, state.height - 1};
                        state.player.reset(start);
                        state.player_subpixel_x = static_cast<float>(start.x);
                    }
                } else if (state.player.get_position().y == 0) {
                    state.score += 100 * state.level;
                    state.level++;
                    position start{state.width / 2, state.height - 1};
                    state.player.reset(start);
                    state.player_subpixel_x = static_cast<float>(start.x);
                    init_level();
                }
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(30));
    }
}

void game_engine::render_loop() {
    bool game_over_drawn = false;

    while (state.is_running) {
        std::ostringstream frame;
        bool should_flush = false;
        {
            std::lock_guard<std::mutex> lock(state.state_mutex);

            if (!state.game_over) {
                game_over_drawn = false;
            }

            if (!game_over_drawn) {
                should_flush = true;

                int player_bg = colors::grass_bg;
                position p_pos = state.player.get_position();
                int p_width = state.player.get_width();

                // rendering of lanes and obstacles
                for (const auto& ln : state.lanes) {
                    int y = ln.get_y();
                    frame << terminal::move_cursor(0, y)
                          << terminal::set_color(colors::white, ln.get_bg_color())
                          << std::string(state.width, ' ');

                    if (y == p_pos.y) {
                        player_bg = ln.get_bg_color();
                    }

                    for (const auto& obs : ln.get_obstacles()) {
                        int obs_x = obs.get_position().x;
                        int obs_w = obs.get_width();

                        // if player is standing on a log, they get it's bg color
                        if (y == p_pos.y && ln.get_type() == lane_type::River) {
                            if (p_pos.x < obs_x + obs_w && p_pos.x + p_width > obs_x) {
                                player_bg = obs.get_bg_color();
                            }
                        }

                        // clipping to the left and right edge of map
                        int vis_start = std::max(0, obs_x);
                        int vis_end = std::min(state.width, obs_x + obs_w);
                        if (vis_start < vis_end) {
                            int offset = vis_start - obs_x;
                            int len = vis_end - vis_start;
                            frame << terminal::move_cursor(vis_start, y)
                                  << terminal::set_color(obs.get_fg_color(), obs.get_bg_color())
                                  << obs.get_sprite().substr(offset, len);
                        }
                    }
                }

                // render player
                frame << terminal::move_cursor(p_pos.x, p_pos.y)
                      << terminal::set_color(state.player.get_fg_color(), player_bg)
                      << state.player.get_sprite();

                // HUD
                frame << terminal::move_cursor(0, state.height)
                      << terminal::reset_color()
                      << "Skore: " << state.score
                      << " | Level: " << state.level
                      << " | Zivoty: " << state.lives
                      << " | Q/ESC: Konec";

                if (state.game_over) {
                    const std::string line1 = "|         GAME OVER!         |";
                    const std::string line2 = "| [R] Restart  [Q/ESC] Konec |";

                    int start_x = (state.width - static_cast<int>(line1.size())) / 2;
                    int start_y = (state.height - 2) / 2;

                    frame << terminal::set_color(colors::white, colors::car_red)
                          << terminal::move_cursor(start_x, start_y)     << line1
                          << terminal::move_cursor(start_x, start_y + 1) << line2;

                    game_over_drawn = true;
                }
            }
        }

        if (should_flush) {
            std::cout << frame.str() << std::flush;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(33)); // 30 FPS
    }
}