#pragma once
#include <vector>
#include "alltypesf/alltypes.h"
class month
{
	int clas;
	std::vector<nodesub> sub;
	bool donep;
	bool donesh;
	bool doneh;
	bool done;
	int total;
	float avrage;
	void totalf();
	void insertdegreeP(std::vector<int> degree);
	void insertdegreeSH(std::vector<int> degree);
	void insertdegreeH(std::vector<int> degree);
public:
	month(int cclas);
	void insertalldegree(std::vector<int> degreep, std::vector<int> degreesh, std::vector<int> degreeh);
	void editorde(int newd, subject s, kindDegree kd);
	void maininsert(kindDegree kd, std::vector<int> degree);
	int rettotal();
	float retavrage();
	std::vector<nodesub> returnallsub();
};
