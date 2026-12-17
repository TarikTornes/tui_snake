#pragma once
#include "grid.hpp"

#include <string>
#include <vector>

namespace snake {

    class Renderer {
        TermSize ts;

        void render_centered(std::vector<std::string> const & lines) const;

    public:
        explicit Renderer(TermSize tsize);
        void render(Grid<char> const & board, int score);
        void render_start() const;
        void render_game_over(std::string const & reason, int score, int golden) const;
    };
}
