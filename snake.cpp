#include "snake.hpp"
#include "entity.hpp"
#include "types.hpp"
#include "exceptions.hpp"
#include <deque>




namespace snake {

    Snake::Snake(Pos start, int len, Direction dir)
        : heading(dir),
        next_heading(dir),
        remaining_growth(0),
        Entity('o') {

            if(dir == Right) {
                if (len > start.x) throw GameError("Snake too long");

                for (int i = 0; i < len; i++) {
                    body.push_back(Pos{start.x - i, start.y});
                }
            }

            if(dir == Left) {
                if (len > MIN_WIDTH - start.x) throw GameError("Snake too long");

                for (int i = 0; i < len; i++) {
                    body.push_back(Pos{start.x + i, start.y});
                }
            }
            if(dir == Down) {
                if (len > start.y) throw GameError("Snake too long");

                for (int i = 0; i < len; i++) {
                    body.push_back(Pos{start.x, start.y - i});
                }
            }
            if(dir == Up) {
                if (len > MIN_HEIGHT - start.y) throw GameError("Snake too long");

                for (int i = 0; i < len; i++) {
                    body.push_back(Pos{start.x, start.y + i});
                }
            }
        }

    void Snake::set_dir(Direction d) {
        if (d != opposite(heading)) next_heading = d;
    }

    Pos Snake::head() const {
        return body.front();
    }

    Pos Snake::next_head() const {
        return head() + next_heading;
    }

    int Snake::get_len() const {
        return body.size();
    }

    bool Snake::eats_itself() const {
        Pos h = head();
        for (int i = 1; i< body.size(); i++) {
            if (body[i] == h) return true;
        }
        return false;
    }

    std::string Snake::get_name() const { return "Snake"; }

    void Snake::draw(Grid<char>& g) const {
        for (Pos p : body) g.at(p) = this->get_symbol();
    }

    bool Snake::occupies(Pos p) const {
        for (Pos b : body) {
            if (p==b) return true;
        }
        return false;
    }

    void Snake::grow(int n) {
        this->remaining_growth += n;
    }

    void Snake::advance() {
        heading = next_heading;
        body.push_front(head() + heading);
        if (remaining_growth > 0) --remaining_growth;
        else body.pop_back();
    }





}
