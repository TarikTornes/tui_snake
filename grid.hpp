#pragma once
#include "types.hpp"
#include "exceptions.hpp"
#include <vector>

namespace snake {

    template<typename T>
    class Grid {
        int width;
        int height;
        std::vector<T> cells;


    public:

        Grid(int w, int h, T const & fill) : 
            width(w), 
            height(h),
            cells(std::vector<T>(width * height, fill)) {}

        int get_width() const {return width;}
        int get_height() const {return height;}

        bool contains(Pos p) const {
            if (p.x >= width || p.x < 0 || p.y >= height || p.y < 0) {
                return false;
            }
            return true;
        }

        T& at(Pos p) {
            if (this->contains(p)) {
                return cells[p.y * width + p.x];
            } else {
                throw OutOfBounds(p);
            }
        }

        T const & at(Pos p) const {
            if (this->contains(p)) {
                return cells[p.y * width + p.x];
            } else {
                throw OutOfBounds(p);
            }
        }


        void fill(const T& value) {

            for (auto &c : cells) {
                c = value;
            }
        }
    };
}
