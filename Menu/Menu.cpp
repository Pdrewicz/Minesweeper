//
// Created by Pd on 21/12/2026.
//

#include "Menu.h"

#include <cmath>
#include <iostream>
#include <utility>
#include <bits/parse_numbers.h>

#include "../Shared/ColorManager.h"

using namespace std;

MenuItem::MenuItem(Menu &menu, const vector<int>& pos, const vector<int>& size, string bgColor, string textColor, string text, char textAlign)
    : menu(menu){
    this->pos = pos;
    this->size = size;
    this->bgColor = std::move(bgColor);
    this->textColor = std::move(textColor);
    this->selectedBgColor = std::move(bgColor);
    this->selectedTextColor = std::move(textColor);
    this->text = std::move(text);
    this->textAlign = textAlign;
}


MenuItem::MenuItem(Menu &menu, const vector<int>& pos, const vector<int>& size, string bgColor, string textColor, string text, char textAalign, function<void()> onClick)
    : menu(menu) {
    this->pos = pos;
    this->size = size;
    this->bgColor = std::move(bgColor);
    this->textColor = std::move(textColor);
    this->selectedBgColor = std::move(bgColor);
    this->selectedTextColor = std::move(textColor);
    this->text = std::move(text);
    this->textAlign = textAalign;
    this->onClick = std::move(onClick);
    this->clickable = true;
}

MenuItem::MenuItem(Menu &menu, const vector<int>& pos, const vector<int>& size, string bgColor, string textColor, string selectedBgColor, string selectedTextColor, string text, char textAlign)
    : menu(menu){
    this->pos = pos;
    this->size = size;
    this->bgColor = std::move(bgColor);
    this->textColor = std::move(textColor);
    this->selectedBgColor = std::move(selectedBgColor);
    this->selectedTextColor = std::move(selectedTextColor);
    this->text = std::move(text);
    this->textAlign = textAlign;
}


MenuItem::MenuItem(Menu &menu, const vector<int>& pos, const vector<int>& size, string bgColor, string textColor, string selectedBgColor, string selectedTextColor, string text, char textAalign, function<void()> onClick)
    : menu(menu) {
    this->pos = pos;
    this->size = size;
    this->bgColor = std::move(bgColor);
    this->textColor = std::move(textColor);
    this->selectedBgColor = std::move(selectedBgColor);
    this->selectedTextColor = std::move(selectedTextColor);
    this->text = std::move(text);
    this->textAlign = textAalign;
    this->onClick = std::move(onClick);
    this->clickable = true;
}


void MenuItem::draw(bool selected) {
    vector<int> menuPos = this->menu.get().getPosition();
    vector<int> textPos = {0, 0};

    switch (this->textAlign) {
        case 'L':
            textPos[0] = 0;
            break;
        case 'R':
            textPos[0] = static_cast<int>(this->size[0]-this->text.length());
            break;
        case 'C':
        default:
            textPos[0] = static_cast<int>(this->size[0]-this->text.length())/2;
            break;
    }

    // Place the text on the middle row of the item.
    textPos[1] = static_cast<int>(ceil(this->size[1] / 2.0)) - 1;


    for (int i = 0; i < this->size[1]; i++) {
        this->menu.get().setDrawingPosition(this->pos[0]+menuPos[0], this->pos[1]+menuPos[1]+i);

        if (selected)
            cout << ColorManager::bgColor(this->selectedBgColor);
        else
            cout << ColorManager::bgColor(this->bgColor);

        if (i == textPos[1]) {
            for (int j = 0; j < textPos[0]; j++) {
                cout << ' ';
            }

            if (selected)
                cout << ColorManager::textColor(this->selectedTextColor);
            else
                cout << ColorManager::textColor(this->textColor);
            cout << this->text;

            for (int j = textPos[0]+text.length(); j < this->size[0]; j++) {
                cout << ' ';
            }
            continue;
        }

        for (int j = 0; j < this->size[0]; j++) {
            cout << ' ';
        }

        cout << flush;
    }
}

void MenuItem::click() {
    if (this->onClick == nullptr)
        return;

    this->onClick();
}

bool MenuItem::isClickable() {
    return this->clickable;
}


Menu::Menu(const vector<int>& pos, const vector<int>& size, string bgColor) {
    this->pos = pos;
    this->size = size;
    this->bgColor = std::move(bgColor);
}

void Menu::addItem(const MenuItem& item) {
    this->items.push_back(item);
}

void Menu::replaceItem(int index, const MenuItem &item) {
    this->items[index] = item;
}

void Menu::open() {
    // The selection cannot rest on a label, so skip past it.
    while (this->items.at(this->selectedItemIndex).isClickable() == false) {
        this->selectedItemIndex++;
    }

    this->isOpen = true;
    this->draw();
    this->inputLoop();
}

void Menu::close() {
    this->isOpen = false;
}

void Menu::draw() {
    cout << ColorManager::bgColor(this->bgColor) << "\033[2J\033[1;1H" << flush;


    for (int i = 0; i < this->items.size(); i++) {
        this->items.at(i).draw(this->selectedItemIndex == i);
    }
}


void Menu::inputLoop() {
    while (this->isOpen) {
        if (kbhit()) {
            int key = rlutil::getkey();

            if (key == rlutil::KEY_UP || key == 'w') {
                // Move up, skipping labels and wrapping to the end of the list.
                int i = this->selectedItemIndex - 1;
                while (i < 0 || this->items.at(i).isClickable() == false) {
                    i--;
                    if (i < 0)
                        i = this->items.size()-1;
                }
                this->selectedItemIndex = i;
                this->draw();
            }

            if (key == rlutil::KEY_DOWN || key == 's') {
                // Move down, skipping labels and wrapping to the start of the list.
                int i = this->selectedItemIndex + 1;
                while (i > this->items.size()-1 || this->items.at(i).isClickable() == false) {
                    i++;
                    if (i > this->items.size()-1)
                        i = 0;
                }
                this->selectedItemIndex = i;
                this->draw();
            }

            if (key == rlutil::KEY_SPACE || key == rlutil::KEY_ENTER || key == '\n' || key == '\r') {
                this->items.at(this->selectedItemIndex).click();
            }
        }
        rlutil::msleep(16);
    }
}

void Menu::setDrawingPosition(int x, int y) {
    cout << "\033[" << y << ";" << x << "H" << flush;
}

vector<int> Menu::getPosition() const {
    return this->pos;
}
