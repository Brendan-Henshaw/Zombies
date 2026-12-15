//
// Created by aythjr on 2026-12-11.
//

#ifndef ZOMBIE_H
#define ZOMBIE_H

#include "Organism.h"

class Zombie : public Organism {
protected:
    int breedCounter;
    int starveCounter;

public:
    Zombie(City* city, int size);

    void turn() override;

private:
    void move();
    void breed();
    void starve();
};


#endif //ZOMBIE_H
