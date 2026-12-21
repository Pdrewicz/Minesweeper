//
// Created by Pd on 27/11/2026.
//

#ifndef MINESWEEPER_INPUT_H
#define MINESWEEPER_INPUT_H

#include "Map.h"
#include "Renderer.h"
#include "../Shared/rlutil.h"

using namespace std;

class Input {
    int cursorX, cursorY;
    Map *map;
    Renderer *renderer;

    void updateCursor();

    public:
    void inputLoop();

    Input(Map *map, Renderer *renderer);

    vector<int> getCursorPos();
    void setCursorPos(vector<int>);
};

#endif //MINESWEEPER_INPUT_H
