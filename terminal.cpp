#include "terminal.hpp"
#include <_stdio.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <iostream>
#include "exceptions.hpp"

namespace snake {

    TermSize Terminal::get_size() const {
        winsize ws;
        ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws);

        return TermSize{ws.ws_row, ws.ws_col};
    }

    Terminal::Terminal() {
        if (tcgetattr(fileno(stdin),&og_termios) == -1) {
            throw TerminalError("Could not get terminal handle from stdin!");
        }

        termios new_term = og_termios;
        new_term.c_lflag &= ~(ICANON | ECHO);    // character mode and not displaying to the screen


        // non-blocking
        new_term.c_cc[VMIN] = 0;
        new_term.c_cc[VTIME] = 0;

        tcsetattr(fileno(stdin), TCSANOW, &new_term);

        std::cout << "\033[?25l" << "\033[2J";
        std::cout.flush();
    }

    Terminal::~Terminal() {
        tcsetattr(fileno(stdin), TCSANOW, &og_termios);
        std::cout << "\033[?25h";
    }


    int Terminal::read_key() const {
        unsigned char c;
        if (read(fileno(stdin), &c, 1) != 1) {
            return -1;
        }
        return c;

    }


}
