#include <csignal>
#include <iostream>

#include "Game/Input.h"
#include "Game/Map.h"
#include "Game/Renderer.h"
#include "Menu/Menu.h"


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


    struct winsize ws {};
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws);

    Menu menu = Menu(
        {1, 1},
        {ws.ws_col, ws.ws_row},
        ColorManager::colors.SURFACE
    );
    menu.addItem(MenuItem(
        menu,
        {ws.ws_col/4, ws.ws_row/2-5},
        {ws.ws_col/2, 3},
        ColorManager::colors.BASE,
        ColorManager::colors.BLUE,
        ColorManager::colors.BLUE,
        ColorManager::colors.BLACK,
        "Play",
        'C',
        [&menu]() {
            menu.close();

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

            menu.open();
        }
    ));
    menu.addItem(MenuItem(
    menu,
    {ws.ws_col/4, ws.ws_row/2},
    {ws.ws_col/2, 3},
        ColorManager::colors.BASE,
        ColorManager::colors.BLUE,
        ColorManager::colors.CRIMSON,
        ColorManager::colors.WHITE,
        "Exit",
        'C',
        [&menu]() {
            menu.close();

            restoreTerminal();
            std::_Exit(0);
        }
    ));
    menu.open();

    return 0;
}
