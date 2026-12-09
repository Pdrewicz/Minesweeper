//
// Created by Pd on 25/11/2026.
//

#include "Renderer.h"

#include <iostream>
#include <map>

#include "rlutil.h"

Renderer::Renderer() {
    cursorPos.push_back(-1);
    cursorPos.push_back(-1);
}



string Renderer::textColor(const string& color) {
    return "\033[38;2;" + color + "m";
}

string Renderer::bgColor(const string& color) {
    return "\033[48;2;" + color + "m";
}



void Renderer::onCursorMoved(const vector<vector<int>>& map, vector<int> cursorPos) {
    this->cursorPos = cursorPos;
    this->render(map);
}

void Renderer::render(const vector<vector<int>>& map) {
    // rlutil::cls();
    int h = map.size();
    int w = map.at(0).size();



    for (int y = 0; y < h; y++) {
        setDrawingPosition((ws.ws_col-w)/2, (ws.ws_row-h)/2+y);
        for (int x = 0; x < w; x++) {
            cout << this->bgColor(this->colors.BASE);

            int cellState = map.at(y).at(x);

            if (cursorPos.at(0) == x && cursorPos.at(1) == y)
                cout << this->bgColor(this->colors.BLUE);
            else if (cellState == -1)
                cout << this->bgColor(this->colors.DARK_GRAY);



            switch (cellState) {
                case -1:
                case 0:
                    cout << " ";
                    break;
                case 9:
                    cout << this->textColor(this->colors.WHITE) << "B";
                    break;
                case 1:
                    cout << this->textColor(this->colors.GREEN) << cellState;
                    break;
                case 2:
                    cout << this->textColor(this->colors.TEAL) << cellState;
                    break;
                case 3:
                    cout << this->textColor(this->colors.YELLOW) << cellState;
                    break;
                case 4:
                    cout << this->textColor(this->colors.PEACH) << cellState;
                    break;
                case 5:
                    cout << this->textColor(this->colors.MAROON) << cellState;
                    break;
                case 6:
                    cout << this->textColor(this->colors.RED) << cellState;
                    break;
                case 7:
                    cout << this->textColor(this->colors.CRIMSON) << cellState;
                    break;
                case 8:
                    cout << this->textColor(this->colors.DARK_RED) << cellState;
                    break;
            }
        }
    }

    // Wywala się bez:
    setDrawingPosition(0, 0);
}


void Renderer::updateWindowSize() {
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws);
}

void Renderer::drawBg() {
    this->drawBg(this->colors.SURFACE);
}

void Renderer::drawBg(const string &color) {
    string bg = "";
    bg += this->bgColor(color);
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
