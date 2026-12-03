#undef NDEBUG
#include <cassert>
#include <iostream>
#include <unordered_set>
#include "types.hpp"

using snake::Pos;

int main() {
    Pos p = {5, 5};

    assert(p == (Pos{5, 5}));
    assert(p != (Pos{5, 6}));

    assert(p + snake::Up == (Pos{5, 4}));
    assert(p + snake::Down == (Pos{5, 6}));
    assert(p + snake::Left == (Pos{4, 5}));
    assert(p + snake::Right == (Pos{6, 5}));

    assert(snake::opposite(snake::Up) == snake::Down);
    assert(snake::opposite(snake::Left) == snake::Right);

    std::unordered_set<Pos> set;
    set.insert(Pos{1, 2});
    set.insert(Pos{1, 2});
    set.insert(Pos{2, 1});
    assert(set.size() == 2);

    std::cout << "test_types OK\n";
    return 0;
}
