#include "types.hpp"




bool snake::Pos::operator==(snake::Pos const & other_pos) const {
    return this->x == other_pos.x && this->y == other_pos.y;
}

bool snake::Pos::operator!=(snake::Pos const & other_pos) const {
    return this->x != other_pos.x || this->y != other_pos.y;
}



std::size_t std::hash<snake::Pos>::operator()(snake::Pos const & p) const noexcept {
        std::size_t h1 = static_cast<std::uint32_t>(p.x);
        std::size_t h2 = static_cast<std::uint32_t>(p.y);
        auto res = std::hash<std::size_t>{} ((h1 << 32) | h2);
        return res;
};


snake::Pos snake::operator+(snake::Pos const & p, snake::Direction d) {
    switch (d) {
        case snake::Up:
            return snake::Pos{p.x, p.y - 1};
        case snake::Down:
            return snake::Pos{p.x, p.y + 1};
        case snake::Right:
            return snake::Pos{p.x + 1, p.y};
        case snake::Left:
            return snake::Pos{p.x - 1, p.y};
    }
};

snake::Direction snake::opposite(snake::Direction d) {
    switch (d) {
        case snake::Up:
            return snake::Down;
        case snake::Down:
            return snake::Up;
        case snake::Right:
            return snake::Left;
        case snake::Left:
            return snake::Right;
    }
}




