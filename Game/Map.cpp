//
// Created by Pd on 25/11/2026.
//

#include "Map.h"

#include <algorithm>
#include <random>
#include <iostream>

#include "../Shared/ColorManager.h"
#include "Renderer.h"


Map::Map(int w, int h) {
    this->w = w;
    this->h = h;
    this->map.assign(this->h, std::vector<int>(this->w, -1));
    this->revealed.assign(this->h, std::vector<bool>(this->w, false));
    this->flagged.assign(this->h, std::vector<bool>(this->w, false));


    this->finalMap.assign(this->h, std::vector<int>(this->w, -1));
}

void Map::generate(int bombCount) {
    this->bombCount = bombCount;
    this->map.assign(this->h, std::vector<int>(this->w, -1));
    static random_device rd;
    static mt19937 gen(rd());
    uniform_int_distribution<> distrib(0, this->w * this->h - 1);

    // Draw random positions until exactly the requested number
    // of mines is placed on distinct cells.
    while (bombCount > 0) {
        int idx = distrib(gen);
        int y = idx / this->w;
        int x = idx % this->w;

        if (this->map[y][x] != -2) {
            this->map[y][x] = -2;
            bombCount--;
        }
    }
}


vector<vector<int>> Map::get() {
    return map;
}


// Counts the mines around (x, y). Returns -1 if the cell itself is a mine.
int Map::calcForCell(int x, int y) {
    int bombCount = 0;

    for (int i = -1; i <= 1; i++) {
        // Skip neighbours that would fall outside the board.
        if (i == -1 && y == 0 || i == 1 && y == h-1) continue;
        for (int j = -1; j <= 1; j++) {
            if (j == -1 && x == 0 || j == 1 && x == w-1) continue;

            if (this->map[y+i][x+j] == -2) {
                bombCount++;
                if (i == 0 && j == 0)
                    return -1;
            }
        }
    }

    return bombCount;
}


// Updates the board view from the flagged and revealed cells.
void Map::calcFinal() {
    for (int y = 0; y < this->h; y++) {
        for (int x = 0; x < this->w; x++) {
            if (this->flagged[y][x] == true) {
                this->finalMap[y][x] = -2;
                continue;
            }
            // The flag was removed, so the cell becomes hidden again.
            if (this->finalMap[y][x] == -2)
                this->finalMap[y][x] = -1;

            if (this->revealed[y][x] && this->finalMap[y][x] == -1) {
                int bombCount = this->calcForCell(x, y);

                if (bombCount == -1) {
                    this->finalMap[y][x] = 9;
                    continue;
                }

                this->finalMap[y][x] = bombCount;
            }
        }
    }
}


vector<vector<int>> Map::getFinal() {
    return this->finalMap;
}

vector<int> Map::getDims() {
    vector<int> dims = vector<int>();
    dims.push_back(this->w);
    dims.push_back(this->h);
    return dims;
}

// Recursive flood fill. Returns false if the cell is off the board,
// already revealed or flagged, true otherwise.
bool Map::revealNearby(int x, int y) {
    if (x < 0 || x >= this->w || y < 0 || y >= this->h) return false;
    if (this->revealed[y][x] || this->flagged[y][x]) return false;

    this->revealed[y][x] = true;
    this->score++;

    if (this->map[y][x] == -2) this->death();

    // A numbered cell (or a mine) ends the recursion, an empty one opens its neighbours.
    if (this->calcForCell(x,y) != 0) return true;

    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            this->revealNearby(x+j, y+i);
        }
    }

    this->checkVictory();

    return true;
}

void Map::reveal(int x, int y) {
    if (this->isDead()) return;
    if (this->flagged[y][x]) return;
    if (this->revealNearby(x,y)) { this->checkVictory(); return; }

    // The cell was already open: if enough flags surround it,
    // reveal the remaining neighbours.
    int bombCount = this->calcForCell(x,y);
    int flagCount = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (y + i < 0 || y + i >= this->h || x + j < 0 || x + j >= this->w) continue;
            if (i == 0 && j == 0) continue;
            if (this->flagged[y+i][x+j]) flagCount++;
        }
    }

    if (flagCount >= bombCount) for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (y + i < 0 || y + i >= this->h || x + j < 0 || x + j >= this->w) continue;
            if (i == 0 && j == 0) continue;
            if (this->flagged[y+i][x+j]) continue;

            this->revealNearby(x+j, y+i);
        }
    }

    this->checkVictory();
}


// The game is won once every cell without a mine is revealed.
void Map::checkVictory() {
    if (isDead()) return;

    bool won = true;

    for (int i = 0; i < this->revealed.size(); i++) {
        for (int j = 0; j < this->revealed[i].size(); j++) {
            if (this->revealed[i][j] == false && this->map[i][j] != -2) {
                won = false;
                break;
            }
        }
    }

    if (won) {
        this->dead = true;

        this->renderer->drawText(
            renderer->ws.ws_col/2,
            1,
            "VICTORY",
            ColorManager::colors.DARK_GRAY,
            ColorManager::colors.GREEN
        );

        this->renderer->drawText(
            renderer->ws.ws_col/2,
            2,
            "Press ESCAPE to open the Menu",
            ColorManager::colors.BASE,
            ColorManager::colors.BLUE
        );
    }
}


void Map::flag(int x, int y) {
    if (this->isDead()) return;

    // On an open cell, F flags all of its hidden neighbours.
    if (this->revealed[y][x]) {
        for (int i = -1; i <= 1; i++) {
            for (int j = -1; j <= 1; j++) {
                if (y + i < 0 || y + i >= this->h || x + j < 0 || x + j >= this->w) continue;
                if (i == 0 && j == 0) continue;
                if (this->revealed[y+i][x+j]) continue;

                this->flagged[y+i][x+j] = true;
            }
        }
        return;
    }

    // On a hidden cell, F toggles the flag.
    this->flagged[y][x] = !this->flagged[y][x];
}


bool Map::isDead() {
    return this->dead;
}

void Map::death() {
    this->dead = true;

    // Separate message for hitting a mine on the very first cell.
    if (this->score > 1) {
        this->renderer->drawText(
            this->renderer->ws.ws_col/2-5,
            1,
            "DEAD",
            ColorManager::colors.DARK_GRAY,
            ColorManager::colors.CRIMSON
        );

        this->renderer->drawText(
            this->renderer->ws.ws_col/2+5,
            1,
            std::to_string(this->score)+" / "+std::to_string(this->w*this->h),
            ColorManager::colors.DARK_GRAY,
            ColorManager::colors.CRIMSON
        );
    } else {
        double chance = (static_cast<double>(this->bombCount) / (this->w * this->h))*100;

        this->renderer->drawText(
            this->renderer->ws.ws_col/2,
            1,
            "DEAD on the first cell ("+std::to_string(chance)+"%)",
            ColorManager::colors.DARK_GRAY,
            ColorManager::colors.CRIMSON
        );
    }

    this->renderer->drawText(
        this->renderer->ws.ws_col/2,
        2,
        "Press ESCAPE to open the Menu",
        ColorManager::colors.BASE,
        ColorManager::colors.BLUE
    );
}

void Map::setRenderer(Renderer *renderer) {
    this->renderer = renderer;
}
