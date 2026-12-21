//
// Created by Pd on 21/12/2026.
//

#ifndef MINESWEEPER_COLORS_H
#define MINESWEEPER_COLORS_H
#include <string>

using namespace std;

struct Colors {
    string WHITE;
    string BLACK;
    string DARK_GRAY;
    string BASE;
    string SURFACE;
    string GREEN;
    string BLUE;
    string YELLOW;
    string PEACH;
    string MAROON;
    string RED;
    string CRIMSON;
    string DARK_RED;
    string TEAL;
};

class ColorManager {
    public:

    static inline const string COLOR_RESET = "\033[0m";

    static inline const Colors colors = {
        "255;255;255", // WHITE
        "1;1;1",       // BLACK
        "36;36;36",    // DARK_GRAY
        "30;30;46",    // BASE
        "49;50;68",    // SURFACE
        "166;227;161", // GREEN     (1)
        "137;180;250",  // TEAL     (2)
        "249;226;175", // YELLOW    (3)
        "250;179;135", // PEACH     (4)
        "235;160;172", // MAROON    (5)
        "243;139;168", // RED       (6)
        "230;69;83",   // CRIMSON   (7)
        "210;15;57",   // DARK_RED  (8)
        "148;226;213", // BLUE      (cursor)
    };


    static string textColor(const string& color);

    static string bgColor(const string& color);
};

#endif //MINESWEEPER_COLORS_H
