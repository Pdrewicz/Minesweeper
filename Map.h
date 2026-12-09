//
// Created by Pd on 25/11/2026.
//

#ifndef MINESWEEPER_MAP_H
#define MINESWEEPER_MAP_H

#include <vector>
using namespace std;

class Map {
    int w, h;
    vector<vector<int>> map;
    vector<vector<bool>> revealed;
    vector<vector<bool>> flagged;
    vector<vector<int>> finalMap;

    int calcForCell(int x, int y);

    bool revealNearby(int x, int y);

public:
    Map(int w, int h);

    void generate(int bombCount);

    void calcFinal();

    vector<vector<int>> getFinal();

    vector<vector<int>> get();

    vector<int> getDims();

    void reveal(int x, int y);

    void flag(int x, int y);
};

#endif //MINESWEEPER_MAP_H
