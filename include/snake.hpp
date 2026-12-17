#pragma once

#include "entity.hpp"
#include "types.hpp"

#include <deque>

namespace snake {

    class Snake : public Entity {

        std::deque<Pos> body;
        Direction heading;
        Direction next_heading;
        int remaining_growth;


    public:
        Snake(Pos start, int len, Direction dir);
        void set_dir(Direction d);
        Pos head() const;
        Pos next_head() const;
        int get_len() const;
        bool eats_itself() const;
        std::string get_name() const;
        void draw(Grid<char>& g) const;
        bool occupies(Pos p) const;
        void grow(int n);
        void advance();
    };

}
