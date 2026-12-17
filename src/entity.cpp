#include "entity.hpp"
#include "types.hpp"
#include <string>




namespace snake {

    Entity::Entity(char symbol) : symbol(symbol) {}
    Entity::~Entity() {}

    char Entity::get_symbol() const {return symbol;}







    Wall::Wall(int w, int h) : Entity('#') {

        for (int r = 0; r < h; r++) {
            for (int c = 0; c < w; c++) {
                if( r < 2 || r > h-3) { 
                    cells.push_back(Pos{c,r});
                    continue;
                }

                if (c < 2 || c > w-3) {
                    cells.push_back(Pos{c,r});
                    continue;
                }
            }
        }
    }

    std::string Wall::get_name() const {return "Wall";}

    void Wall::draw(Grid<char>& g) const {

        for (Pos p : cells) {
            g.at(p) = this->get_symbol();
        }
    }

    bool Wall::occupies(Pos p) const {

        for(auto wall : cells) {
            if (wall == p) {
                return true;
            }
        }
        return false;

    }


    Apple::Apple(Pos p, char glyph) : Entity(glyph), pos(p) {}

    int Apple::value() const { return 1; }

    Pos Apple::get_pos() const { return pos; }

    std::string Apple::get_name() const {return "Apple";}

    void Apple::draw(Grid<char> & g) const { g.at(pos) = this->get_symbol();}

    bool Apple::occupies(Pos p) const { return p == pos; }




    GoldenApple::GoldenApple(Pos p) : Apple(p, '$') {}

    int GoldenApple::value() const { return 5;}

    std::string GoldenApple::get_name() const { return "GoldenApple";}




}





