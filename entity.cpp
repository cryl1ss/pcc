#include <algorithm>
#include "entity.hpp"

void chicken::move(int dx, int dy, int max_x, int max_y) {
    int max_valid_x = std::max(0, max_x - get_width());
    pos.x = std::max(0, std::min(pos.x + dx, max_valid_x));
    pos.y = std::max(0, std::min(pos.y + dy, max_y - 1));
}

void chicken::set_x(int new_x, int max_x) {
    int max_valid_x = std::max(0, max_x - get_width());
    pos.x = std::max(0, std::min(new_x, max_valid_x));
}

void chicken::reset(position start_pos) {
    pos = start_pos;
}

void obstacle::update(int map_width) {
    if (dir == direction::Right) {
        subpixel_x += speed;
        if (subpixel_x >= static_cast<float>(map_width)) {
            subpixel_x = static_cast<float>(-get_width());
        }
    }
    else {
        subpixel_x -= speed;
        if (subpixel_x + static_cast<float>(get_width()) <= 0.0f) {
            subpixel_x = static_cast<float>(map_width);
        }
    }
    pos.x = static_cast<int>(subpixel_x);
}
