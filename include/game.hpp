#pragma once
#include "types.hpp"
#include "entity.hpp"
#include "grid.hpp"
#include "snake.hpp"
#include <random>
#include <vector>

#define PROB_GOLDEN_APPLE 0.2


namespace snake {


    class Game {

        int width, height;
        Grid<char> frame;
        Wall wall;
        Snake snake;
        std::vector<Apple*> apples_;

        std::mt19937 rng;
        int score;
        int golden_eaten;

        Game(Game const &);
        Game& operator=(Game const &);

        void spawn_apple();

        std::vector<Entity*> objects(); // Walls and apples


    public:
        Game(int w, int h, unsigned seed);
        ~Game();

        void handle_key(int key);
        void step();
        const Grid<char>& draw();
        int get_score() const;
        int get_goldenApple_score() const;
        void test_placing_apple(Apple* a);
    };

}
