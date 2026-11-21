#include "helper.hpp"
#include <cstddef>



bool pos::operator==(const pos& other_pos) const {
    return this->x == other_pos.x && this->y == other_pos.y;
}


std::size_t std::hash<pos>::operator()(const pos& p) const noexcept {
        std::size_t h1 = static_cast<std::uint32_t>(p.x);
        std::size_t h2 = static_cast<std::uint32_t>(p.y);
        auto res = std::hash<std::size_t>{} ((h1 << 32) | h2);
        return res;
};





TermSize get_termsize() {
    winsize ws;
    TermSize ts;

    ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws);

    ts.height = ws.ws_row;
    ts.width= ws.ws_col;

    return ts;
}
