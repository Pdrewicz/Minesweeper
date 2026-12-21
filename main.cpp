#include <csignal>
#include <iostream>

#include "Game/Input.h"
#include "Game/Map.h"
#include "Game/Renderer.h"


termios oldt{};


void restoreTerminal() {
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    cout << "\033[2J\033[3J\033[H" << "\033[0m" << "\033[?25h";
    rlutil::cls();
    cout << flush;
}

void handleSigint(int) {
    restoreTerminal();
    std::_Exit(0);
}

int main() {
    if (tcgetattr(STDIN_FILENO, &oldt) == 0) {
        termios raw = oldt;
        raw.c_lflag &= ~ECHO;
        tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    }

    rlutil::hidecursor();
    std::atexit(restoreTerminal);
    std::signal(SIGINT, handleSigint);
    rlutil::cls();


    int w = 20;
    int h = 20;
    int bombCount = 15;

    Map *map = new Map(w, h);
    map->generate(bombCount);
    map->calcFinal();

    Renderer *renderer = new Renderer();
    renderer->updateWindowSize();
    renderer->drawBg();

    map->setRenderer(renderer);

    Input *input = new Input(map, renderer);
    vector<int> cursorPos = vector<int>();
    cursorPos.push_back(w/2);
    cursorPos.push_back(h/2);
    input->setCursorPos(cursorPos);
    input->inputLoop();


    delete map;
    delete renderer;
    delete input;

    restoreTerminal();

    return 0;
}
