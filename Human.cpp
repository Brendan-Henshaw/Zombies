//
// Created by aythjr on 2026-12-11.
//

#include "Human.h"
#include "City.h"
#include <vector>
#include <utility>
#include <random>

Human::Human(City* city, int size)
    : Organism(city, size), recruitCounter(0)
{
    type = HUMAN_CH;
}

void Human::move() {
    std::vector<std::pair<int,int>> validMoves;
    const int directions[4][2] = {
        {0, -1},
        {0, 1},
        {-1, 0},
        {1, 0}
    };

    for (int i = 0; i < 4; i++) {
        int newX = x + directions[i][0];
        int newY = y + directions[i][1];

        if (newX >= 0 && newX < GRIDSIZE && newY >= 0 && newY < GRIDSIZE && city->getOrganism(newX, newY) == nullptr) {
            validMoves.emplace_back(newX, newY);
        }
    }

    if (validMoves.empty()) {
        return;
    }

    static std::mt19937 rng(std::random_device{}());

    std::uniform_int_distribution<int> dist(0, validMoves.size() - 1);

    auto [newX, newY] = validMoves[dist(rng)];

    city->setOrganism(nullptr, x, y);
    city->setOrganism(this, newX, newY);
    x = newX;
    y = newY;
}

void Human::recruit() {

}

void Human::turn() {
    if (moved) {
        return;
    }

    setMoved(true);
    move();
    recruitCounter++;
    recruit();

}
