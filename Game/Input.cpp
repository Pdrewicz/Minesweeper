//
// Created by Pd on 27/11/2026.
//

#include "Input.h"

#include "Renderer.h"

Input::Input(Map* map, Renderer* renderer) {
    this->map = map;
    this->renderer = renderer;
    this->cursorX = 0;
    this->cursorY = 0;
}

void Input::updateCursor() {
    if (map->isDead()) return;

    if (cursorX < 0) cursorX = 0;
    if (cursorY < 0) cursorY = 0;
    vector<int> dims = this->map->getDims();
    if (cursorX > dims.at(0)-1) cursorX = dims.at(0)-1;
    if (cursorY > dims.at(1)-1) cursorY = dims.at(1)-1;

    renderer->onCursorMoved(map->getFinal(), this->getCursorPos());
}

void Input::inputLoop() {
    while (true) {
        if (kbhit()) {
            int key = rlutil::getkey();

            if (key == rlutil::KEY_ESCAPE) {
                // A lone ESC returns to the menu. If more characters are buffered,
                // they belong to an escape sequence, so stay in the game.
                if (!kbhit()) break;
            }
            if (key == rlutil::KEY_UP || key == 'w') {cursorY--; updateCursor();}
            if (key == rlutil::KEY_DOWN || key == 's') {cursorY++; updateCursor();}
            if (key == rlutil::KEY_LEFT || key == 'a') {cursorX--; updateCursor();}
            if (key == rlutil::KEY_RIGHT || key == 'd') {cursorX++; updateCursor();}

            if (key == rlutil::KEY_ENTER || key == 10 || key == 13 || key == rlutil::KEY_SPACE) {
                map->reveal(cursorX, cursorY);
                map->calcFinal();
                renderer->render(map->getFinal());
            }

            if (key == 'f') {
                map->flag(cursorX, cursorY);
                map->calcFinal();
                renderer->render(map->getFinal());
            }
        }
        rlutil::msleep(16);
    }
}

vector<int> Input::getCursorPos() {
    vector<int> pos = vector<int>();
    pos.push_back(this->cursorX);
    pos.push_back(this->cursorY);
    return pos;
}

void Input::setCursorPos(vector<int> pos) {
    this->cursorX = pos.at(0);
    this->cursorY = pos.at(1);

    renderer->onCursorMoved(this->map->getFinal(), pos);
}