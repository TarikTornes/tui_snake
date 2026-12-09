#include "helper.hpp"

namespace snake {

    int wait_for_key(snake::Terminal& term) {
        while (term.read_key() != -1) {}        // 1. throw away old keys
        while (true) {
            int k = term.read_key();
            if (k == '\n' || k == '\r' || k == 'q')
                return k;
            std::this_thread::sleep_for(std::chrono::milliseconds(20));
        }
    }
}


