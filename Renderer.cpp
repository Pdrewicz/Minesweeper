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
    int h = map.size();
    int w = map.at(0).size();



    for (int y = 0; y < h; y++) {
        setDrawingPosition((ws.ws_col -w*(2*cellPadding+1))/2+1, (ws.ws_row-h)/2+y);
        for (int x = 0; x < w; x++) {
            cout << this->bgColor(this->colors.BASE);

            int cellState = map.at(y).at(x);

            if (cursorPos.at(0) == x && cursorPos.at(1) == y)
                cout << this->bgColor(this->colors.BLUE);
            else if (cellState == -1)
                cout << this->bgColor(this->colors.SURFACE);



            switch (cellState) {
                case -2:
                    if (cursorPos.at(0) != x || cursorPos.at(1) != y)
                        cout << this->bgColor(this->colors.GREEN);
                    cout << this->textColor(this->colors.BLACK) << this->writeWithPadding("F");
                    continue;
                case -1:
                case 0:
                    cout << this->writeWithPadding(" ");
                    continue;
                case 9:
                    cout << this->bgColor(this->colors.CRIMSON)
                        << this->textColor(this->colors.WHITE) << this->writeWithPadding("B");
                    continue;
                case 1:
                    cout << this->textColor(this->colors.GREEN);
                    break;
                case 2:
                    cout << this->textColor(this->colors.TEAL);
                    break;
                case 3:
                    cout << this->textColor(this->colors.YELLOW);
                    break;
                case 4:
                    cout << this->textColor(this->colors.PEACH);
                    break;
                case 5:
                    cout << this->textColor(this->colors.MAROON);
                    break;
                case 6:
                    cout << this->textColor(this->colors.RED);
                    break;
                case 7:
                    cout << this->textColor(this->colors.CRIMSON);
                    break;
                case 8:
                    cout << this->textColor(this->colors.DARK_RED);
                    break;
            }
            if ((cursorPos.at(0) == x && cursorPos.at(1) == y))
                cout << this->textColor(this->colors.BLACK);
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
    this->drawBg(this->colors.DARK_GRAY);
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


void Renderer::drawText(int x, int y, string text, string bg, string color) {
    setDrawingPosition(x - text.length()/2,y);
    cout << this->bgColor(bg) << this->textColor(color) << text;
}
