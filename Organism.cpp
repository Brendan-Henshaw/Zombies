//
// Created by aythjr on 2026-12-11.
//

#include "Organism.h"
#include "City.h"
#include "GameSpecs.h"

Organism::Organism()
    : x(0), y(0), size(GRIDSIZE), moved(false), city(nullptr)
{
}

Organism::Organism(City *city, int size)
: x(0), y(0), size(size), moved(false), city(city)
{
}

void Organism::setMoved(bool value) {
    moved = value;
}

char Organism::getType() const {
    return type;
}

void Organism::setPosition(int newX, int newY) {
    x = newX;
    y = newY;
}

Organism::~Organism() {

}
