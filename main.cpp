#include "grid.hpp"
#include "renderer.hpp"
#include "helper.hpp"
#include "terminal.hpp"
#include "types.hpp"
#include "game.hpp"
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

        snake::Game game(w,h,rnd_seed);

        snake::Renderer renderer(ts);

        while (1) {

            // handle key
            //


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
    } catch (snake::TerminalTooSmall& e) {
        // print that terminal needs to be resized to a bigger one
    } catch (snake::GameError& e) {
        // print the message
    } catch (std::exception& e) {
        // print msg
        return 1;
    }




    return 0;
}
