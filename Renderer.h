//
// Created by Pd on 25/11/2026.
//

#ifndef MINESWEEPER_RENDERER_H
#define MINESWEEPER_RENDERER_H
#include <string>
#include <vector>
#include <sys/ioctl.h>
#include <unistd.h>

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
    vector<int> cursorPos;
    int cellPadding = 1;

    const string COLOR_RESET = "\033[0m";

    string textColor(const string& color);

    string bgColor(const string& color);

    string writeWithPadding(string str);
    string writeWithPadding(int num);

    public:
    struct winsize ws {};

    const Colors colors = {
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


    Renderer();

    void onCursorMoved(const vector<vector<int>>& map, vector<int> cursorPos);
    void render(const vector<vector<int>>& map);

    void updateWindowSize();
    void drawBg();
    void drawBg(const string& color);

    void setDrawingPosition(int x, int y);

    void drawText(int x, int y, string text, string bg, string color);
};

#endif //MINESWEEPER_RENDERER_H
