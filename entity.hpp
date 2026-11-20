#ifndef PCC_SEMESTRALKA_ENTITY_HPP
#define PCC_SEMESTRALKA_ENTITY_HPP

#include <string>
#include "types.hpp"

class entity {
protected:
    position pos;
    const std::string sprite;
    int fg_color;
    int bg_color;

public:
    entity(position p, const std::string& spr, int fg, int bg)
        : pos(p), sprite(spr), fg_color(fg), bg_color(bg) {}
    virtual ~entity() = default;

    position get_position() const { return pos; }
    const std::string& get_sprite() const { return sprite; }
    int get_width() const { return static_cast<int>(sprite.size()); }
    int get_fg_color() const { return fg_color; }
    int get_bg_color() const { return bg_color; }
};

class chicken : public entity {
public:
    explicit chicken(position start_pos)
        : entity(start_pos, "C", 15, 0) {} // symbol C for development

    void move(int dx, int dy, int max_x, int max_y);
    void set_x(int new_x, int max_x);
    void reset(position start_pos);
};

class obstacle : public entity {
private:
    direction dir;
    float speed;
    float subpixel_x;

public:
    obstacle(position p, const std::string& spr, int fg, int bg, direction d, float spd)
        : entity(p, spr, fg, bg), dir(d), speed(spd), subpixel_x(static_cast<float>(p.x)) {}

    void update(int map_width);
    direction get_direction() const { return dir; }
    float get_speed() const { return speed; }
};

#endif
