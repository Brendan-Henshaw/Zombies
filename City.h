#ifndef _CITY_H
#define _CITY_H

#include <iostream>
#include <vector>
#include "GameSpecs.h"

//using namespace std;

class Organism;

class City
{
protected:
	Organism *grid[GRIDSIZE][GRIDSIZE];
	int generation;
	std::vector<Organism *> deletion;

public:
	City();
	virtual ~City();

	Organism *getOrganism( int x, int y );
	void setOrganism( Organism *organism, int x, int y );
	void replaceOrganism( Organism* replacement, int x, int y );
	void cleanDeleted();

	void step(); //includes all actions except reset, counting, and printing in this solution.
	void reset();

	int countType(char);
	friend std::ostream& operator<<( std::ostream &output, City &city );
	
	void col(int c) const;   //for colors
};

#endif

