#include "grid.hpp"
#include "helper.hpp"
#include <algorithm>



World::World(TermSize ts) :
    ts(ts),
    width(static_cast<int>(ts.width * MAP_RATIO)),
    height(static_cast<int>(ts.height * MAP_RATIO)),
    apples(),
    score(0)
{
    this->map = make_map(this->height, this->width);
    this->padding_width = (ts.width - width) / 2;
    this->padding_height = (ts.height - height) / 2;
    this->wall_thickness = std::min(std::min(padding_width, padding_height), 2);

}


Frame World::make_map(int height, int width) {

    Frame map = Frame(height, std::vector<char>(width, ' '));

    return map;
}


void World::next_state(Action action) {

}


std::unordered_set<pos> const * World::get_apples() {
    return &apples;
}





void World::draw() {
    std::cout << "\033[2J";

    std::string upper_boarder = std::string(padding_width - wall_thickness, ' ') + std::string(2*wall_thickness + width, '#');


    std::string left_side = std::string(padding_width - wall_thickness, ' ') + std::string(wall_thickness, '#');

    std::string right_side = std::string(wall_thickness, '#');


    /* --------------- UPPER PART OF SCREEEN -----------------------*/

    for (int i = 0; i < padding_height - wall_thickness; i++) {
        std::cout << "\n";
    }

    for (int i = 0; i < wall_thickness; i++) {
        std::cout << upper_boarder << '\n';
    }

    /* --------------- MIDDLE PART OF SCREEEN -----------------------*/


    for (auto r : map) {
        std::cout << left_side;
        for (auto c : r) std::cout << c;
        std::cout << right_side << "\n";
    }


    /* --------------- LOWER PART OF SCREEEN -----------------------*/

    for (int i = 0; i < wall_thickness; i++) {
        std::cout << upper_boarder << '\n';
    }

    for (int i = 0; i < ts.height - padding_height - wall_thickness - height; i++) {
        std::cout << "\n";
    }
}








