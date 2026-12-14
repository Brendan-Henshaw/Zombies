//
// Created by aythjr on 2026-12-11.
//

#include "City.h"

#include "Organism.h"

City::City()
    : generation(0)
{
    for (int row = 0; row < GRIDSIZE; row++) {
        for (int col = 0; col < GRIDSIZE; col++) {
            grid[row][col] = nullptr;
        }
    }
}

Organism *City::getOrganism(int x, int y) {
    if (x < 0 || x >= GRIDSIZE || y < 0 || y >= GRIDSIZE) {
        return nullptr;
    }

    return grid[x][y];
}

void City::setOrganism(Organism* organism, int x, int y) {
    if (x < 0 || x >= GRIDSIZE || y < 0 || y >= GRIDSIZE) {
        return;
    }

    grid[x][y] = organism;
}

City::~City() {
    for (int x = 0; x < GRIDSIZE; x++) {
        for (int y = 0; y < GRIDSIZE; y++) {
            delete grid[x][y];
            grid[x][y] = nullptr;
        }
    }
}

void City::reset() {
    for (int x = 0; x < GRIDSIZE; x++) {
        for (int y = 0; y < GRIDSIZE; y++) {
            Organism* organism = getOrganism(x, y);

            if (organism != nullptr) {
                organism->setMoved(false);
            }
        }
    }
}

int City::countType(char type) {
    int typeCount = 0;
    for (int x = 0; x < GRIDSIZE; x++) {
        for (int y = 0; y < GRIDSIZE; y++) {
            Organism* organism = getOrganism(x, y);
            if (organism != nullptr && organism->getType() == type) {
                typeCount++;
            }
        }
    }
    return typeCount;
}
