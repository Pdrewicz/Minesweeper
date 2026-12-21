//
// Created by Pd on 25/11/2026.
//

#ifndef MINESWEEPER_RENDERER_H
#define MINESWEEPER_RENDERER_H
#include <string>
#include <vector>
#include <sys/ioctl.h>
#include <unistd.h>
#include "../Shared/ColorManager.h"

using namespace std;


class Renderer {
    vector<int> cursorPos;
    int cellPadding = 1;

    string writeWithPadding(string str);
    string writeWithPadding(int num);

    public:
    struct winsize ws {};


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
