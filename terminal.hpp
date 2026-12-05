#pragma once
#include <termios.h>


namespace snake {

    class Terminal {
        termios old;
        // we add this to avoid that someone can create 2 terminals
        Terminal(Terminal const &);
        Terminal& operator=(Terminal const &);


    public:
        Terminal();
        ~Terminal();
        TermSize get_size() const;
        int read_key() const;
    }
}
