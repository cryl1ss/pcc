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

#endif
