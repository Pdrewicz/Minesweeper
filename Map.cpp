//
// Created by Pd on 25/11/2026.
//

#include "Map.h"

#include <algorithm>
#include <random>
#include <iostream>


Map::Map(int w, int h) {
    this->w = w;
    this->h = h;
    this->map.assign(this->h, std::vector<int>(this->w, -1));
    this->revealed.assign(this->h, std::vector<bool>(this->w, true));
    // for (int y = 0; y < 2; y++) {
    //     for (int x = 0; x < this->w; x++) {
    //         this->revealed[y][x] = true;
    //     }
    // }
    this->finalMap.assign(this->h, std::vector<int>(this->w, -1));
}

void Map::generate(int bombCount) {
    this->map.assign(this->h, std::vector<int>(this->w, -1));
    static random_device rd;
    static mt19937 gen(rd());
    uniform_int_distribution<> distrib(0, this->w * this->h - 1);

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


int Map::calcForCell(int x, int y) {
    int bombCount = 0;

    for (int i = -1; i <= 1; i++) {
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


void Map::calcFinal() {
    for (int y = 0; y < this->h; y++) {
        for (int x = 0; x < this->w; x++) {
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