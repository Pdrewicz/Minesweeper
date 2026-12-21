//
// Created by Pd on 25/11/2026.
//

#include "Renderer.h"

#include <iostream>
#include <map>

#include "../Shared/rlutil.h"


Renderer::Renderer() {
    cursorPos.push_back(-1);
    cursorPos.push_back(-1);
}


string Renderer::writeWithPadding(string s) {
    string out;
    for (int i = 0; i < this->cellPadding; i++) {
        out += ' ';
    }
    out += s;

    for (int i = 0; i < this->cellPadding; i++) {
        out += ' ';
    }
    return out;
}

string Renderer::writeWithPadding(int num) {
    return this->writeWithPadding(to_string(num));
}



void Renderer::onCursorMoved(const vector<vector<int>>& map, vector<int> cursorPos) {
    this->cursorPos = cursorPos;
    this->render(map);
}

void Renderer::render(const vector<vector<int>>& map) {
    int h = map.size();
    int w = map.at(0).size();



    for (int y = 0; y < h; y++) {
        setDrawingPosition((ws.ws_col -w*(2*cellPadding+1))/2+1, (ws.ws_row-h)/2+y);
        for (int x = 0; x < w; x++) {
            cout << ColorManager::bgColor(ColorManager::colors.BASE);

            int cellState = map.at(y).at(x);

            if (cursorPos.at(0) == x && cursorPos.at(1) == y)
                cout << ColorManager::bgColor(ColorManager::colors.BLUE);
            else if (cellState == -1)
                cout << ColorManager::bgColor(ColorManager::colors.SURFACE);



            switch (cellState) {
                case -2:
                    if (cursorPos.at(0) != x || cursorPos.at(1) != y)
                        cout << ColorManager::bgColor(ColorManager::colors.GREEN);
                    cout << ColorManager::textColor(ColorManager::colors.BLACK) << this->writeWithPadding("F");
                    continue;
                case -1:
                case 0:
                    cout << this->writeWithPadding(" ");
                    continue;
                case 9:
                    cout << ColorManager::bgColor(ColorManager::colors.CRIMSON)
                        << ColorManager::textColor(ColorManager::colors.WHITE) << this->writeWithPadding("B");
                    continue;
                case 1:
                    cout << ColorManager::textColor(ColorManager::colors.GREEN);
                    break;
                case 2:
                    cout << ColorManager::textColor(ColorManager::colors.TEAL);
                    break;
                case 3:
                    cout << ColorManager::textColor(ColorManager::colors.YELLOW);
                    break;
                case 4:
                    cout << ColorManager::textColor(ColorManager::colors.PEACH);
                    break;
                case 5:
                    cout << ColorManager::textColor(ColorManager::colors.MAROON);
                    break;
                case 6:
                    cout << ColorManager::textColor(ColorManager::colors.RED);
                    break;
                case 7:
                    cout << ColorManager::textColor(ColorManager::colors.CRIMSON);
                    break;
                case 8:
                    cout << ColorManager::textColor(ColorManager::colors.DARK_RED);
                    break;
            }
            if ((cursorPos.at(0) == x && cursorPos.at(1) == y))
                cout << ColorManager::textColor(ColorManager::colors.BLACK);
            cout << this->writeWithPadding(cellState);
        }
    }

    // Wywala się bez:
    setDrawingPosition(0, 0);
}


void Renderer::updateWindowSize() {
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws);
}

void Renderer::drawBg() {
    this->drawBg(ColorManager::colors.DARK_GRAY);
}

void Renderer::drawBg(const string &color) {
    string bg = "";
    bg += ColorManager::bgColor(color);
    for (int row = 0; row < this->ws.ws_row; row++) {
        for (int col = 0; col < this->ws.ws_col; col++) {
            bg += ' ';
        }
        bg += '\n';
    }
    bg = bg.substr(0, bg.length() - 1);
    cout << bg << flush;
}


void Renderer::setDrawingPosition(int x, int y) {
    std::cout << "\033[" << y << ";" << x << "H" << std::flush;
}


void Renderer::drawText(int x, int y, string text, string bg, string color) {
    setDrawingPosition(x - text.length()/2,y);
    cout << ColorManager::bgColor(bg) << ColorManager::textColor(color) << text;
}
