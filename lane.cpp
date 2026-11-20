#include "lane.hpp"

void lane::add_obstacle(int start_x, const std::string& sprite, int fg_color, int custom_bg) {
    // Default value means lane.bg_color is used
    int obs_bg = (custom_bg == -1) ? bg_color : custom_bg;
    obstacles.emplace_back(position{start_x, y}, sprite, fg_color, obs_bg, dir, speed);
}

void lane::update(int map_width) {
    for (auto& obs : obstacles) {
        obs.update(map_width);
    }
}

bool lane::check_collision(const chicken& player, float& log_drift) const {
    log_drift = 0.0f;
    if (player.get_position().y != y || type == lane_type::Grass) {
        return false;
    }

    int p_left = player.get_position().x;
    int p_right = p_left + player.get_width();

    bool overlaps_any = false;
    for (const auto& obs : obstacles) {
        int o_left = obs.get_position().x;
        int o_right = o_left + obs.get_width();

        if (p_left < o_right && p_right > o_left) {
            overlaps_any = true;
            if (type == lane_type::River) {
                log_drift = (dir == direction::Right) ? speed : -speed;
            }
            break;
        }
    }

    if (type == lane_type::Road) {
        return overlaps_any;
    }
    return !overlaps_any;
}
