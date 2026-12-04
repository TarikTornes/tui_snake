#undef NDEBUG
#include <cassert>
#include <iostream>
#include "grid.hpp"

using namespace snake;

static void test_contains() {
    Grid<char> g(4, 3, ' ');
    assert(g.contains(Pos{0, 0}));
    assert(g.contains(Pos{3, 2}));
    assert(!g.contains(Pos{-1, 0}));
    assert(!g.contains(Pos{4, 0}));
    assert(!g.contains(Pos{0, 3}));
}

static void test_at() {
    Grid<char> g(4, 3, '.');
    g.at(Pos{2, 1}) = '@';
    assert(g.at(Pos{2, 1}) == '@');
    assert(g.at(Pos{1, 2}) == '.');

    const Grid<char>& c = g;
    assert(c.at(Pos{2, 1}) == '@');
}

static void test_at_out_of_bounds() {
    Grid<char> g(4, 3, ' ');
    bool caught = false;
    try {
        g.at(Pos{4, 0});
    } catch (OutOfBounds& e) {
        caught = true;
        assert(e.get_pos() == (Pos{4, 0}));
    }
    assert(caught);
}

static void test_fill() {
    Grid<int> g(2, 2, 0);
    g.fill(7);
    assert(g.at(Pos{0, 0}) == 7);
    assert(g.at(Pos{1, 1}) == 7);
}

int main() {
    test_contains();
    test_at();
    test_at_out_of_bounds();
    test_fill();
    std::cout << "test_grid OK\n";
    return 0;
}
