//
// Created by Pd on 25/11/2026.
//

#ifndef MINESWEEPER_MAP_H
#define MINESWEEPER_MAP_H

#include <vector>
class Renderer;
using namespace std;

class Map {
    int w, h;
    int bombCount;
    bool dead = false;
    int score = 0;
    // Board: -1 = no mine, -2 = mine.
    vector<vector<int>> map;
    // Cells that have already been revealed.
    vector<vector<bool>> revealed;
    // Cells marked with a flag.
    vector<vector<bool>> flagged;
    // View for the renderer: -2 = flag, -1 = hidden cell,
    // 0-8 = number of adjacent mines, 9 = revealed mine.
    vector<vector<int>> finalMap;
    Renderer *renderer;

    int calcForCell(int x, int y);

    bool revealNearby(int x, int y);

public:
    Map(int w, int h);

    void setRenderer(Renderer* renderer);

    void generate(int bombCount);

    void calcFinal();

    vector<vector<int>> getFinal();

    vector<vector<int>> get();

    vector<int> getDims();

    void reveal(int x, int y);

    void flag(int x, int y);

    bool isDead();

    void death();

    void checkVictory();
};

#endif //MINESWEEPER_MAP_H
