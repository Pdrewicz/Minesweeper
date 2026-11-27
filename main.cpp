#include <csignal>
#include <iostream>

#include "Input.h"
#include "Map.h"
#include "Renderer.h"
static termios origTermios;

void restoreTerminal() {
    tcsetattr(STDIN_FILENO, TCSANOW, &origTermios);
    rlutil::showcursor();
}

void handleSigint(int) {
    restoreTerminal();
    std::_Exit(0);
}

int main() {
    tcgetattr(STDIN_FILENO, &origTermios);
    std::atexit(restoreTerminal);
    std::signal(SIGINT, handleSigint);

    termios raw = origTermios;
    raw.c_lflag &= ~(ECHO | ICANON);
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    rlutil::cls();


    int w = 10;
    int h = 5;
    int bombCount = 4;

    Map *map = new Map(w, h);
    map->generate(bombCount);
    map->calcFinal();

    Renderer *renderer = new Renderer();

    Input *input = new Input(map, renderer);
    vector<int> cursorPos = vector<int>();
    cursorPos.push_back(w/2);
    cursorPos.push_back(h/2);
    input->setCursorPos(cursorPos);
    input->inputLoop();


    delete map;
    delete renderer;
    delete input;

    return 0;
}
