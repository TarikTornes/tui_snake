#include "grid.hpp"
#include "renderer.hpp"
#include "helper.hpp"
#include "terminal.hpp"
#include "types.hpp"
#include "game.hpp"
#include <iostream>
#include <thread>

int main() {


    try {
        snake::Terminal term;
        snake::TermSize ts = term.get_size();

        int w = static_cast<int>(ts.width * snake::MAP_RATIO);
        int h = static_cast<int>(ts.height * snake::MAP_RATIO);

        if (w < snake::MIN_WIDTH || h < snake::MIN_HEIGHT) {
            throw snake::TerminalTooSmall(snake::TermSize{snake::MIN_HEIGHT,snake::MIN_WIDTH}, ts);
        }

        unsigned rnd_seed = std::random_device()();


        snake::Renderer renderer(ts);

        renderer.render_start();
        if (wait_for_key(term) == 'q') return 0;

        while (1) {
            snake::Game game(w,h,rnd_seed);
            try {
                while (1) {


                    int k;
                    int last = -1;

                    while ((k = term.read_key()) != -1) {
                        last = k;
                        game.handle_key(k);
                    }

                    game.step();
                    renderer.render(game.draw(), game.get_score());
                    std::this_thread::sleep_for(std::chrono::milliseconds(100));
                }
            } catch (snake::GameOver& e) {
                // print GameOver screen with metrics and reset game
                renderer.render_game_over(e.what(), e.get_score(), game.get_goldenApple_score());
            }
            if (wait_for_key(term) == 'q') break;
        }
    } catch (snake::TerminalTooSmall& e) {
        std::cerr << "Terminal is too small! Please make window bigger :)\n" << std::endl;
        return 1;
    } catch (snake::GameError& e) {
        std::cerr << e.what() << '\n';
        return 1;
    } catch (std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }


    return 0;
}
