#include "grid.hpp"
#include "helper.hpp"
#include <thread>

int main() {


    TermSize ts = get_termsize();
    World w = World(ts);


    while(1) {
        w.draw();
        std::this_thread::sleep_for(std::chrono::milliseconds(5000));
        std::cout << std::flush;

    }


    return 0;
}
