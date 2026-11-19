#ifndef PCC_SEMESTRALKA_TERMINAL_HPP
#define PCC_SEMESTRALKA_TERMINAL_HPP

#include <string>

class terminal {
public:
    static void enable_raw_mode();
    static void disable_raw_mode();

    static std::string clear_screen();
    static std::string move_cursor(int x, int y);
    static std::string hide_cursor();
    static std::string show_cursor();
    static std::string set_color(int fg, int bg);
    static std::string reset_color();
};

#endif