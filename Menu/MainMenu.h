//
// Created by Pd on 27/12/2026.
//

#ifndef MINESWEEPER_MAINMENU_H
#define MINESWEEPER_MAINMENU_H
#include "Menu.h"
#include "../Shared/ColorManager.h"
#include "../Game/Map.h"
#include "../Game/Input.h"
#include "../Game/Renderer.h"
#include "SettingsMenu.h"

Menu createMainMenu(const function<void()>& restoreTerminal);

#endif //MINESWEEPER_MAINMENU_H
