//
// Created by Pd on 21/12/2026.
//

#include "ColorManager.h"

string ColorManager::textColor(const string& color) {
    return "\033[38;2;" + color + "m";
}

string ColorManager::bgColor(const string& color) {
    return "\033[48;2;" + color + "m";
}
