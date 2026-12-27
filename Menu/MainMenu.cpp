//
// Created by Pd on 27/12/2026.
//

#include "MainMenu.h"

Menu createMainMenu(const function<void()>& restoreTerminal) {
    int w = 25;
    int h = 25;
    int bombCount = 60;

    struct winsize ws {};
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws);

    Menu menu = Menu(
        {1, 1},
        {ws.ws_col, ws.ws_row},
        ColorManager::colors.SURFACE
    );

    // Game settings: [0] = width, [1] = height, [2] = mine count.
    menu.storage.resize(3);
    menu.storage[0] = w;
    menu.storage[1] = h;
    menu.storage[2] = bombCount;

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

            int w = menu.storage[0];
            int h = menu.storage[1];
            int bombCount = menu.storage[2];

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
        {ws.ws_col/4+ws.ws_col/2+ws.ws_col/32, ws.ws_row/2-5},
        {ws.ws_col/8, 3},
        ColorManager::colors.BASE,
        (menu.storage[2]==10) ? ColorManager::colors.GREEN :
        (menu.storage[2]==60) ? ColorManager::colors.PEACH :
        ColorManager::colors.DARK_RED,
        (menu.storage[2]==10) ? "Easy" :
        (menu.storage[2]==60) ? "Normal" :
        "Hard",
        'C'
    ));


    menu.addItem(MenuItem(
        menu,
        {ws.ws_col/4, ws.ws_row/2},
        {ws.ws_col/2, 3},
        ColorManager::colors.BASE,
        ColorManager::colors.BLUE,
        ColorManager::colors.BLUE,
        ColorManager::colors.BLACK,
        "Settings",
        'C',
        [&menu, ws]() {
            menu.close();

            createSettingsMenu(menu.storage).open();

            // After returning from settings, refresh the difficulty label (item 1).
            menu.replaceItem(1,
                MenuItem(
                    menu,
                    {ws.ws_col/4+ws.ws_col/2+ws.ws_col/32, ws.ws_row/2-5},
                    {ws.ws_col/8, 3},
                    ColorManager::colors.BASE,
                    (menu.storage[2]==10) ? ColorManager::colors.GREEN :
                    (menu.storage[2]==60) ? ColorManager::colors.PEACH :
                    ColorManager::colors.DARK_RED,
                    (menu.storage[2]==10) ? "Easy" :
                    (menu.storage[2]==60) ? "Normal" :
                    "Hard",
                    'C'
                )
            );

            menu.open();
        }
    ));

    menu.addItem(MenuItem(
    menu,
    {ws.ws_col/4, ws.ws_row/2+5},
    {ws.ws_col/2, 3},
        ColorManager::colors.BASE,
        ColorManager::colors.BLUE,
        ColorManager::colors.CRIMSON,
        ColorManager::colors.WHITE,
        "Exit",
        'C',
        [&menu, &restoreTerminal]() {
            menu.close();

            restoreTerminal();
            std::_Exit(0);
        }
    ));

    return menu;
}
