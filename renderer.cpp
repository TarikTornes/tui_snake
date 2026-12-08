#include "renderer.hpp"
#include "terminal.hpp"
#include "exceptions.hpp"

#include <iostream>
#include <string>


namespace snake {

    Renderer::Renderer(TermSize t_size) : ts(t_size) {}

    void Renderer::render(const Grid<char> &board, int score) {

        int width = board.get_width();
        int height = board.get_height();

        if (width > ts.width || height + 1 > ts.height) {
            throw TerminalTooSmall(TermSize{height + 1, width}, ts);
        }

        int padding_width = (ts.width - width) / 2;
        int padding_height = (ts.height - height) / 2;
        if (padding_height < 1) {
            padding_height = 1;
        }

        std::string score_text = "Score: " + std::to_string(score);
        int padding_score = (ts.width - static_cast<int>(score_text.size())) / 2;
        if (padding_score < 0) {
            padding_score = 0;
        }

        // "\033[H" moves the cursor home, "\033[K" clears the rest of a line
        std::string frame = "\033[H";

        /* --------------- UPPER PART OF SCREEN -----------------------*/

        for (int i = 0; i < padding_height - 1; i++) {
            frame += "\033[K\n";
        }

        frame += std::string(padding_score, ' ') + score_text + "\033[K\n";

        /* --------------- BOARD --------*/

        std::string left_side(padding_width, ' ');

        for (int y = 0; y < height; y++) {
            frame += left_side;
            for (int x = 0; x < width; x++) {
                frame += board.at(Pos{x, y});
            }
            frame += "\033[K";
            if (y < height - 1) {
                frame += '\n';
            }
        }

        std::cout << frame << std::flush;
    }

}
