//
// Created by Pd on 27/12/2026.
//

#include "SettingsMenu.h"

Menu createSettingsMenu(vector<int> &mainMenuStorage) {
    struct winsize ws {};
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws);

    Menu menu = Menu(
        {1, 1},
        {ws.ws_col, ws.ws_row},
        ColorManager::colors.SURFACE
    );

    menu.addItem(MenuItem(
        menu,
        {ws.ws_col/4, ws.ws_row/2-10},
        {ws.ws_col/2, 3},
        ColorManager::colors.BASE,
        ColorManager::colors.BLUE,
        "Difficulty",
        'C'
    ));

    menu.addItem(MenuItem(
        menu,
        {ws.ws_col/4, ws.ws_row/2-6},
        {ws.ws_col/2, 3},
        ColorManager::colors.BASE,
        ColorManager::colors.GREEN,
        ColorManager::colors.GREEN,
        ColorManager::colors.BLACK,
        "   15x15      Easy      10 Bombs",
        'C',
        [&menu, &mainMenuStorage]() {
            mainMenuStorage[0] = 15; // w
            mainMenuStorage[1] = 15; // h
            mainMenuStorage[2] = 10; // bombCount

            menu.close();
        }
    ));


    menu.addItem(MenuItem(
        menu,
        {ws.ws_col/4, ws.ws_row/2-3},
        {ws.ws_col/2, 3},
        ColorManager::colors.BASE,
        ColorManager::colors.PEACH,
        ColorManager::colors.PEACH,
        ColorManager::colors.BLACK,
        "   25x25      Normal    60 Bombs",
        'C',
        [&menu, &mainMenuStorage]() {
            mainMenuStorage[0] = 25; // w
            mainMenuStorage[1] = 25; // h
            mainMenuStorage[2] = 60; // bombCount

            menu.close();
        }
    ));


    menu.addItem(MenuItem(
        menu,
        {ws.ws_col/4, ws.ws_row/2},
        {ws.ws_col/2, 3},
        ColorManager::colors.BASE,
        ColorManager::colors.DARK_RED,
        ColorManager::colors.DARK_RED,
        ColorManager::colors.BLACK,
        "    35x35      Hard      100 Bombs",
        'C',
        [&menu, &mainMenuStorage]() {
            mainMenuStorage[0] = 35; // w
            mainMenuStorage[1] = 35; // h
            mainMenuStorage[2] = 100; // bombCount

            menu.close();
        }
    ));


    menu.addItem(MenuItem(
    menu,
    {ws.ws_col/4, ws.ws_row/2+8},
    {ws.ws_col/2, 3},
        ColorManager::colors.BASE,
        ColorManager::colors.BLUE,
        ColorManager::colors.CRIMSON,
        ColorManager::colors.WHITE,
        "Exit",
        'C',
        [&menu]() {
            menu.close();
        }
    ));

    return menu;
}
