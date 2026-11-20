#ifndef PCC_SEMESTRALKA_TYPES_HPP
#define PCC_SEMESTRALKA_TYPES_HPP

struct position {
    int x;
    int y;

    bool operator==(const position& other) const {
        return x == other.x && y == other.y;
    }
};

enum class lane_type { Grass, Road, River };
enum class direction { Left, Right };

namespace colors {
    constexpr int black = 16;
    constexpr int white = 231;

    constexpr int grass_bg = 28;
    constexpr int road_bg = 236;
    constexpr int river_bg = 26;

    constexpr int chicken_fg = 226;
    constexpr int log_fg = 94;
    constexpr int log_bg = 130;

    constexpr int car_red = 196;
    constexpr int car_cyan = 51;
    constexpr int car_orange = 208;
    constexpr int car_pink = 199;
}
#endif
