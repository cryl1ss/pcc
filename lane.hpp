#ifndef PCC_SEMESTRALKA_LANE_HPP
#define PCC_SEMESTRALKA_LANE_HPP

#include <vector>
#include "types.hpp"
#include "entity.hpp"

class lane {
private:
    int y;
    lane_type type;
    direction dir;
    float speed;
    int bg_color;
    std::vector<obstacle> obstacles;

public:
    lane(int y_coord, lane_type t, direction d, float spd, int bg)
        : y(y_coord), type(t), dir(d), speed(spd), bg_color(bg) {}

    void add_obstacle(int start_x, const std::string& sprite, int fg_color, int custom_bg = -1);
    void update(int map_width);

    bool check_collision(const chicken& player, float& log_drift) const;

    int get_y() const { return y; }
    lane_type get_type() const { return type; }
    int get_bg_color() const { return bg_color; }
    const std::vector<obstacle>& get_obstacles() const { return obstacles; }
};

#endif