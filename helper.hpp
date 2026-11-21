#pragma once
#include <vector>
#include <sys/ioctl.h>
#include <unistd.h>


using Frame = std::vector<std::vector<char>>;

struct TermSize {
    int height;
    int width;
};


struct pos {
    int x;
    int y;

    bool operator==(const pos&) const;
};


template<>
struct std::hash<pos> {
    std::size_t operator()(const pos&) const noexcept;
};


TermSize get_termsize();




