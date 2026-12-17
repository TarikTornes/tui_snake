#include "game.hpp"
#include "entity.hpp"
#include "grid.hpp"
#include "exceptions.hpp"
#include <algorithm>
#include <exception>
#include <random>
#include <typeinfo>




namespace snake {

    Game::Game(int w, int h, unsigned seed) 
        : width(w), 
        height(h), 
        frame(w,h,' '),
        wall(w, h),
        snake(Pos{w/2, h/2}, 3, Right),
        rng(seed),
        score(0),
        golden_eaten(0)
    {
        spawn_apple();
    }

    Game::~Game() {
        for(auto a : apples_) {
            delete a;
        }
    }

    void Game::spawn_apple() {

        Pos rp;

        std::uniform_real_distribution<double> prob_gold(0,1);
        std::uniform_int_distribution<int> rx(0,width-1);
        std::uniform_int_distribution<int> ry(0,height-1);

        while (1) {
            rp = Pos{rx(rng), ry(rng)};

            if (!wall.occupies(rp) && !snake.occupies(rp)) {

                if (prob_gold(rng) <= PROB_GOLDEN_APPLE) {
                    GoldenApple * new_apple = new GoldenApple(rp);
                    apples_.push_back(new_apple);
                } else {
                    Apple * new_apple = new Apple(rp);
                    apples_.push_back(new_apple);
                }
                return;
            }
        }
    }

    std::vector<Entity*> Game::objects() {

        std::vector<Entity*> obj = {};

        obj.push_back(&wall);

        for (Apple* a : apples_) {
            obj.push_back(a);
        }
        return obj;
    }


    void Game::step() {

        Pos next = snake.next_head();
        bool eaten = false;

        std::vector<Entity*> obstacles = objects();

        for (int i = 0; i < obstacles.size(); ++i) {
            Entity* e = obstacles[i];

            if (!e->occupies(next)) continue;

            Apple* a = dynamic_cast<Apple*>(e);

            // we check oif we ahve eaten an apple
            if (a == nullptr) {
                throw GameOver("You hit the " + e->get_name() + "!", score);
            }

            score += a->value();
            snake.grow(1);
            if (typeid(*a) == typeid(GoldenApple)) {
                ++golden_eaten;
            }

            apples_.erase(std::find(apples_.begin(), apples_.end(), a));
            eaten = true;
            delete a;
            break;
        }

        snake.advance();

        if (eaten) {
            spawn_apple();
        }


        if (snake.eats_itself()) {
            throw GameOver("You bit yourself!", score);
        }
    }

    int Game::get_score() const {
        return score;
    }

    int Game::get_goldenApple_score() const {
        return golden_eaten;
    }


    void Game::handle_key(int key) {
        switch (key) {
            case 'w': snake.set_dir(Up);    break;
            case 's': snake.set_dir(Down);  break;
            case 'a': snake.set_dir(Left);  break;
            case 'd': snake.set_dir(Right); break;
            case 'q': throw std::exception();
            default: break;
        }
    }

    void Game::test_placing_apple(Apple *a) {
        apples_.push_back(a);
    }


    Grid<char> const & Game::draw() {
        frame.fill(' ');

        wall.draw(frame);

        for (Apple* a : apples_) {
            a->draw(frame);
        }

        snake.draw(frame);

        return frame;

    }


}

