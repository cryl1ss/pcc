#include <iostream>
#include <sstream>
#include <cstdlib>
#include <cstdio>
#include <csignal>
#include "terminal.hpp"

namespace {
    bool raw_enabled = false;

    void handle_exit_signal(int) {
        terminal::disable_raw_mode();
        std::_Exit(0);
    }
}

void terminal::enable_raw_mode() {
    if (raw_enabled) return;

    // turn off cpp buffering
    std::setvbuf(stdin, nullptr, _IONBF, 0);

    // -icanon: doesnt wait for enter, -echo: doesnt print pressed chars,
    // min 0 time 1: non-blocking read with timeout 0.1 s
    int res = std::system("stty -icanon -echo min 0 time 1");
    (void)res; // cast to void to prevent unused variable error

    raw_enabled = true;
    std::atexit(terminal::disable_raw_mode); // gets called at exit
    std::signal(SIGINT, handle_exit_signal); // ctrl c handling

    std::cout << hide_cursor() << clear_screen() << std::flush;
}

void terminal::disable_raw_mode() {
    if (!raw_enabled) return;

    int res = std::system("stty icanon echo min 1 time 0");
    (void)res;

    raw_enabled = false;
    std::cout << reset_color() << show_cursor() << clear_screen() << std::flush;
}

std::string terminal::clear_screen() {
    return "\x1B[2J\x1B[H";
}

std::string terminal::move_cursor(int x, int y) {
    std::ostringstream oss;
    // indexing starts from 1
    oss << "\x1B[" << (y + 1) << ";" << (x + 1) << "H";
    return oss.str();
}

std::string terminal::hide_cursor() {
    return "\x1B[?25l";
}

std::string terminal::show_cursor() {
    return "\x1B[?25h";
}

std::string terminal::set_color(int fg, int bg) {
    std::ostringstream oss;
    oss << "\x1B[38;5;" << fg << "m\x1B[48;5;" << bg << "m";
    return oss.str();
}

std::string terminal::reset_color() {
    return "\x1B[0m";
}
