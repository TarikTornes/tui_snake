#pragma once
#include "grid.hpp"

namespace snake {

    class Renderer {
        TermSize ts;

    public:
        explicit Renderer(TermSize tsize);
        void render(Grid<char> const & board, int score);
    };
}
