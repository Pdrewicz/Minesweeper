//
// Created by Pd on 21/12/2026.
//

#ifndef MINESWEEPER_MENU_H
#define MINESWEEPER_MENU_H
#include <functional>
#include <string>
#include <vector>
#include <sys/ioctl.h>
#include "../Shared/rlutil.h"

using namespace std;


class Menu;
class MenuItem {
    struct winsize ws {};

    reference_wrapper<Menu> menu;
    vector<int> pos {};
    vector<int> size {};

    string bgColor;
    string textColor;

    string selectedBgColor;
    string selectedTextColor;

    string text;
    char textAlign;

    function<void()> onClick;
    bool clickable = false;

public:
    MenuItem(Menu& menu, const vector<int>& pos, const vector<int>& size, string bgColor, string textColor, string text, char textAlign);
    MenuItem(Menu& menu, const vector<int>& pos, const vector<int>& size, string bgColor, string textColor, string text, char textAlign, function<void()> onClick);

    MenuItem(Menu& menu, const vector<int>& pos, const vector<int>& size, string bgColor, string textColor, string selectedBgColor, string selectedTextColor, string text, char textAlign);
    MenuItem(Menu& menu, const vector<int>& pos, const vector<int>& size, string bgColor, string textColor, string selectedBgColor, string selectedTextColor, string text, char textAlign, function<void()> onClick);

    void draw(bool selected);
    void click();

    bool isClickable();
};

class Menu {
    bool isOpen = false;

    vector<MenuItem> items {};

    int selectedItemIndex = 0;

    vector<int> pos {};
    vector<int> size {};

    string bgColor;

    void draw();
    void inputLoop();

public:
    Menu(const vector<int>& pos, const vector<int>& size, string bgColor);

    vector<int> storage {};

    void open();
    void close();

    void addItem(const MenuItem& item);
    void replaceItem(int index, const MenuItem& item);

    void setDrawingPosition(int x, int y);

    vector<int> getPosition() const;
};

#endif //MINESWEEPER_MENU_H
