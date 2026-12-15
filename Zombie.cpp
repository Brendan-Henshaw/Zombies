//
// Created by aythjr on 2026-12-11.
//

#include "Zombie.h"
#include "City.h"
#include "Organism.h"
#include <vector>
#include <utility>
#include <random>

Zombie::Zombie(City* city, int size)
    : Organism(city, size), breedCounter(0), starveCounter(0)
{
    type = ZOMBIE_CH;
}

void Zombie::move() {
    std::vector<std::pair<int,int>> validMoves;
    std::vector<std::pair<int,int>> humanTargets;

    const int directions[8][2] = {
        {0, -1},
        {0, 1},
        {-1, 0},
        {1, 0},
        {-1, -1},
        {1, -1},
        {-1, 1},
        {1, 1}
    };

    for (int i = 0; i < 8; i++) {
        int newX = x + directions[i][0];
        int newY = y + directions[i][1];

        if (newX <0 || newX >= GRIDSIZE || newY <0 || newY >= GRIDSIZE) {
            continue;
        }

        Organism* target = city->getOrganism(newX, newY);

        if (target != nullptr && target->getType() == HUMAN_CH) {
            humanTargets.emplace_back(newX, newY);
        } else if (target == nullptr) {
            validMoves.emplace_back(newX, newY);
        }
    }
}

void Zombie::turn() {
    if (moved) {
        return;
    }

    setMoved(true);
    move();
    breedCounter++;
    breed();
    starve();
}
