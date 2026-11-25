#include <iostream>
#include "Map.h"
#include "Renderer.h"

int main() {
    Map *map = new Map(4, 4);
    map->generate(2);
    map->calcFinal();

    Renderer *renderer = new Renderer();
    renderer->render(map->getFinal());

    delete map;
    delete renderer;

    return 0;
}
