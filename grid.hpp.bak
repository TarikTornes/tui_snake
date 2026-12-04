#pragma once
#include "helper.hpp"
#include <unordered_set>
#include <iostream>

#define MAP_RATIO 0.8 // in percent of the current terminal size

// (N)orth, (E)ast, (S)outh, (W)est
enum Action {
    N, E, S, W
};

enum GameState {
    Running, Finished
};


class World {

    Frame map;
    TermSize ts;
    int width;
    int height;
    int padding_width;
    int padding_height;
    std::unordered_set<pos> apples;
    int score;
    int wall_thickness;

    static Frame make_map(int, int);


public:

    explicit World(TermSize);

    void draw();

    void next_state(Action);

    std::unordered_set<pos> const * get_apples();

};
