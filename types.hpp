#pragma once
#include <functional>

namespace snake {

    struct Pos {
        int x;
        int y;
        bool operator==(const Pos&) const;
        bool operator!=(const Pos&) const;
    };

    enum Direction {Up , Right, Down, Left};

    Pos operator+(const Pos& p, Direction d);
    Direction opposite(Direction);

    struct TermSize { 
        int height;
        int width; 
    };

    const double MAP_RATIO = 0.8;
    const int MIN_WIDTH = 20;
    const int MIN_HEIGHT = 10;

}

template<>
struct std::hash<snake::Pos> {
    std::size_t operator() (const snake::Pos&) const noexcept;
};
