#ifndef _Organism_H
#define _Organism_H

#include <iostream>
#include "City.h"

using namespace std;

class Organism
{
protected:
	int x;
	int y;
	int size;
	bool moved;
	City *city;
	char type;

public:
	Organism();
	Organism( City *city, int size);
	void setMoved(bool value);
	virtual ~Organism();
	virtual void turn() = 0;
	char getType() const;

	friend ostream& operator<<( ostream &output, Organism *organism );
};

#endif
