#pragma once

#include <stdexcept>
#include <string>
#include "types.hpp"


class GameError : public std::runtime_error {
    public:
        explicit GameError(std::string const & msg) : std::runtime_error(msg) {};
};


class TerminalError : public GameError {
    public:
        explicit TerminalError(std::string const & msg) : GameError(msg) {};
};


class TerminalTooSmall : public TerminalError {
    snake::TermSize expected_, received_;

    public:
        TerminalTooSmall(snake::TermSize expected, snake::TermSize received) :
            TerminalError("Terminal is too small to play snake!"), 
            expected_(expected),
            received_(received) {};
        snake::TermSize expected() const {return expected_;} 
        snake::TermSize received() const {return received_;}
};


class InvalidBoard : public GameError {
    int width_, height_;

    public:
        InvalidBoard(int w, int h) : 
            GameError("invalid board size " + std::to_string(w) + "x" + std::to_string(h)), 
            width_(w), 
            height_(h) {};
        int width() const {return width_;}
        int height() const {return height_;}
};


class OutOfBounds : public GameError {
    snake::Pos pos_;
    public:
        explicit OutOfBounds(snake::Pos p) : GameError("Out of bounds!"), pos_(p) {}
        snake::Pos pos() const { return pos_;}
};

class GameOver : public GameError {
    int score_;
    public:
        GameOver(std::string const & reason, int score) : 
            GameError(reason), 
            score_(score) {}
        int score() const {return score_;}
};






