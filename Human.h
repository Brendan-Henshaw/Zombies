//
// Created by aythjr on 2026-12-11.
//

#ifndef HUMAN_H
#define HUMAN_H

#include "Organism.h"
#include "GameSpecs.h"

class Human : public Organism {
protected:
    int recruitCounter;

public:
    Human( City *city, int size);

    void turn() override;

private:
    void move();

    void recruit();
};


#endif //HUMAN_H
