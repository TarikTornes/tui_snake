#pragma once
#include <termios.h>



namespace snake {


    struct TermSize {
        int height;
        int width;
    };

    class Terminal {
        termios og_termios;
        // we add this to avoid that someone can create 2 terminals
        Terminal(Terminal const &);
        Terminal& operator=(Terminal const &);


    public:
        Terminal();
        ~Terminal();
        TermSize get_size() const;
        int read_key() const;
    };
}
