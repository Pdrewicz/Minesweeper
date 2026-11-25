//
// Created by Pd on 25/11/2026.
//

#ifndef MINESWEEPER_RENDERER_H
#define MINESWEEPER_RENDERER_H
#include <string>
#include <vector>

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

class Renderer {
    const string COLOR_RESET = "\033[0m";

    const Colors colors = {
        "255;255;255", // WHITE     #FFFFFF
        "1;1;1",       // BLACK     #010101
        "36;36;36",    // DARK_GRAY #242424
        "30;30;46",    // BASE      #1e1e2e
        "49;50;68",    // SURFACE   #313244
        "166;227;161", // GREEN     #a6e3a1 (1)
        "137;180;250", // BLUE      #89b4fa (2)
        "249;226;175", // YELLOW    #f9e2af (3)
        "250;179;135", // PEACH     #fab387 (4)
        "235;160;172", // MAROON    #eba0ac (5)
        "243;139;168", // RED       #f38ba8 (6)
        "230;69;83",   // CRIMSON   #e64553 (7)
        "210;15;57",   // DARK_RED  #d20f39 (8)
        "148;226;213"  // TEAL      #94e2d5
    };

    string textColor(const string& color);

    string bgColor(const string& color);

    public:
    Renderer();

    void render(const vector<vector<int>>& map);
};

#endif //MINESWEEPER_RENDERER_H
