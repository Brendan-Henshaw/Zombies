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

    std::uniform_int_distribution<int> dist(0, static_cast<int>(validMoves.size()) - 1);

    auto [newX, newY] = validMoves[dist(rng)];

    city->setOrganism(nullptr, x, y);
    city->setOrganism(this, newX, newY);
    x = newX;
    y = newY;
}

void Human::recruit() {
    if (recruitCounter < HUMAN_BREED) {
        return;
    }

    std::vector<std::pair<int,int>> validRecruit;
    const int directions[4][2] = {
        {0, -1},
        {0, 1},
        {-1, 0},
        {1, 0}
    };

    for (int i = 0; i < 4; i++) {
        int recX = x + directions[i][0];
        int recY = y + directions[i][1];

        if (recX >= 0 && recX < GRIDSIZE && recY >= 0 && recY < GRIDSIZE && city->getOrganism(recX, recY) == nullptr) {
            validRecruit.emplace_back(recX, recY);
        }
    }

    if (validRecruit.empty()) {
        recruitCounter = 0;
        return;
    }

    static std::mt19937 rng(std::random_device{}());

    std::uniform_int_distribution<int> dist(0, static_cast<int>(validRecruit.size()) - 1);

    auto [recX, recY] = validRecruit[dist(rng)];

    Human* recruitHuman = new Human(city, size);

    recruitHuman->setPosition(recX, recY);
    recruitHuman->setMoved(true);
    city->setOrganism(recruitHuman, recX, recY);

    recruitCounter = 0;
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
