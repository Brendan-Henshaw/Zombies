//
// Created by aythjr on 2026-12-11.
//

#include "City.h"
#include "Organism.h"
#include "Human.h"
#include "Zombie.h"
#include "GameSpecs.h"
#include <windows.h>
#include <random>


City::City()
    : generation(0)
{
    for (int row = 0; row < GRIDSIZE; row++) {
        for (int col = 0; col < GRIDSIZE; col++) {
            grid[row][col] = nullptr;
        }
    }

    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> dist(0, GRIDSIZE - 1);

    for (int i = 0; i < HUMAN_STARTCOUNT; i++) {
        int x, y;

        do {
            x = dist(rng);
            y = dist(rng);
        } while (getOrganism(x, y) != nullptr);

        Human* human = new Human(this, GRIDSIZE);
        human->setPosition(x, y);
        setOrganism(human, x, y);
    }

    for (int j = 0; j < ZOMBIE_STARTCOUNT; j++) {
        int x, y;

        do {
            x = dist(rng);
            y = dist(rng);
        } while (getOrganism(x, y) != nullptr);

        Zombie* zombie = new Zombie(this, GRIDSIZE);

        zombie->setPosition(x, y);
        setOrganism(zombie, x, y);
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

void City::replaceOrganism(Organism *replacement, int x, int y) {
    if (x < 0 || x >= GRIDSIZE || y < 0 || y >= GRIDSIZE) {
        return;
    }

    Organism* oldOrganism = getOrganism(x, y);

    if (oldOrganism != nullptr && oldOrganism != replacement) {
        deletion.push_back(oldOrganism);
    }

    setOrganism(replacement, x, y);
}

void City::cleanDeleted() {
    for (Organism* organism : deletion) {
        delete organism;
    }

    deletion.clear();
}

City::~City() {
    for (int x = 0; x < GRIDSIZE; x++) {
        for (int y = 0; y < GRIDSIZE; y++) {
            delete grid[x][y];
            grid[x][y] = nullptr;
        }
    }
}

void City::step() {
    for (int x = 0; x < GRIDSIZE; x++) {
        for (int y = 0; y < GRIDSIZE; y++) {
            Organism* organism = getOrganism(x, y);
            if (organism != nullptr) {
                organism->turn();
            }
        }
    }

    cleanDeleted();
    reset();
    generation++;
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

void City::col(int c) const {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

std::ostream& operator<<(std::ostream& os, City& city) {
    for (int y = 0; y < GRIDSIZE; y++) {
        for (int x = 0; x < GRIDSIZE; x++) {
            Organism* organism = city.grid[x][y];

            char symbol = SPACE_CH;

            if (organism != nullptr) {
                symbol = organism->getType();
            }

            if (symbol == HUMAN_CH) {
                city.col(HUMAN_COLOR);
            } else if (symbol == ZOMBIE_CH) {
                city.col(ZOMBIE_COLOR);
            } else {
                city.col(DASH_COLOR);
            }
            os << symbol << ' ';
        }
        os << '\n';
    }
    city.col(7);

    return os;
}