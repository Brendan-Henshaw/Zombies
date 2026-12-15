//
// Created by aythjr on 2026-12-11.
//

#include "Zombie.h"
#include "City.h"
#include "Organism.h"
#include "GameSpecs.h"
#include "Human.h"
#include <vector>
#include <utility>
#include <random>

#include "Human.h"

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

    static std::mt19937 rng(std::random_device{}());

    if (!humanTargets.empty()) {
        std::uniform_int_distribution<int> dist(0, static_cast<int>(humanTargets.size()) - 1);

        auto [newX, newY] = humanTargets[dist(rng)];

        Organism* food = city->getOrganism(newX, newY);
        city->setOrganism(nullptr, newX, newY);
        delete food;

        city->setOrganism(nullptr, x, y);
        city->setOrganism(this, newX, newY);
        x = newX;
        y = newY;
        starveCounter = 0;

        return;
    }

    if (!validMoves.empty()) {
        std::uniform_int_distribution<int> dist(0, static_cast<int>(validMoves.size()) - 1);
        auto [newX, newY] = validMoves[dist(rng)];

        city->setOrganism(nullptr, x, y);
        city->setOrganism(this, newX, newY);

        x = newX;
        y = newY;
    }
}

void Zombie::breed() {
    if (breedCounter < ZOMBIE_BREED) {
        return;
    }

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
        }

    }

    if (humanTargets.empty()) {
        return;
    }

    static std::mt19937 rng(std::random_device{}());

    std::uniform_int_distribution<int> dist(0, static_cast<int>(humanTargets.size()) - 1);

    auto [breedX, breedY] = humanTargets[dist(rng)];

    Organism* target = city->getOrganism(breedX, breedY);

    city->setOrganism(nullptr, breedX, breedY);
    delete target;

    Zombie* convert = new Zombie(city, size);
    convert->setPosition(breedX, breedY);
    convert->setMoved(true);
    city->setOrganism(convert, breedX, breedY);

    breedCounter = 0;
}

void Zombie::starve() {
    if (starveCounter < ZOMBIE_STARVE) {
        return;
    }

    Human* cured = new Human(city, size);

    cured->setPosition(x, y);
    cured->setMoved(true);

    city->replaceOrganism(cured, x, y);
}

void Zombie::turn() {
    if (moved) {
        return;
    }

    setMoved(true);
    move();
    breedCounter++;
    breed();
    starveCounter++;
    starve();
}
