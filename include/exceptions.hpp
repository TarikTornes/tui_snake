#pragma once

#include <stdexcept>
#include <string>
#include "types.hpp"
#include "terminal.hpp"

namespace snake {

    class GameError : public std::runtime_error {
        public:
            explicit GameError(std::string const & msg) : std::runtime_error(msg) {};
    };


    class TerminalError : public GameError {
        public:
            explicit TerminalError(std::string const & msg) : GameError(msg) {};
    };


    class TerminalTooSmall : public TerminalError {
        TermSize expected, received;

        public:
            TerminalTooSmall(TermSize expected, TermSize received) :
                TerminalError("Terminal is too small to play snake!"),
                expected(expected),
                received(received) {};
            TermSize get_expected() const {return expected;}
            TermSize get_received() const {return received;}
    };


    class InvalidBoard : public GameError {
        int width, height;

        public:
            InvalidBoard(int w, int h) :
                GameError("invalid board size " + std::to_string(w) + "x" + std::to_string(h)),
                width(w),
                height(h) {};
            int get_width() const {return width;}
            int get_height() const {return height;}
    };


    class OutOfBounds : public GameError {
        Pos pos;
        public:
            explicit OutOfBounds(Pos p) : GameError("Out of bounds!"), pos(p) {}
            Pos get_pos() const { return pos;}
    };


    class GameOver : public GameError {
        int score;
        public:
            GameOver(std::string const & reason, int score) :
                GameError(reason),
                score(score) {}
            int get_score() const {return score;}
    };

}
