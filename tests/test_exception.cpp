#undef NDEBUG
#include <cassert>
#include <iostream>
#include <string>
#include "exceptions.hpp"

using namespace snake;

static void test_game_over() {
    bool caught = false;
    try {
        throw GameOver("you hit the wall", 42);
    } catch (GameOver& e) {
        caught = true;
        assert(e.get_score() == 42);
        assert(std::string(e.what()) == "you hit the wall");
    }
    assert(caught);
}

static void test_terminal_too_small() {
    bool caught = false;
    try {
        throw TerminalTooSmall(TermSize{10, 20}, TermSize{5, 8});
    } catch (TerminalTooSmall& e) {
        caught = true;
        assert(e.get_expected().width == 20);
        assert(e.get_received().height == 5);
    }
    assert(caught);
}

static void test_invalid_board() {
    bool caught = false;
    try {
        throw InvalidBoard(3, 4);
    } catch (InvalidBoard& e) {
        caught = true;
        assert(e.get_width() == 3);
        assert(e.get_height() == 4);
    }
    assert(caught);
}

static void test_out_of_bounds() {
    bool caught = false;
    try {
        throw OutOfBounds(Pos{-1, 0});
    } catch (GameError&) {
        caught = true;
    }
    assert(caught);
}

int main() {
    test_game_over();
    test_terminal_too_small();
    test_invalid_board();
    test_out_of_bounds();
    std::cout << "test_exception OK\n";
    return 0;
}
