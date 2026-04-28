#include "month.h"
using namespace std;
void month::totalf()
{
	if (done)
	{
		for (int i = 0; i < sub.size(); i++)
		{
			sub[i].total = sub[i].valueH + sub[i].valueP + sub[i].valueSH;
			total += sub[i].total;
		}
		avrage = total / sub.size();
	}
}
void month::insertdegreeP(vector<int> degree)
{
	for (int i = 0; i < sub.size(); i++)
	{
		sub[i].valueP = degree[i];
	}
	donep = true;
	if (donesh && doneh)
		done = true;
	month::totalf();
}
void month::insertdegreeSH(vector<int> degree)
{
	for (int i = 0; i < sub.size(); i++)
	{
		sub[i].valueSH = degree[i];
	}
	donesh = true;
	if (donep && doneh)
		done = true;
	month::totalf();
}
void month::insertdegreeH(vector<int> degree)
{
	for (int i = 0; i < sub.size(); i++)
	{
		sub[i].valueH = degree[i];
	}
	doneh = true;
	if (donesh && donep)
		done = true;
	month::totalf();
}
month::month(int cclas)
{
	donep = false;
	donesh = false;
	doneh = false;
	done = false;
	total = 0;
	avrage = 0;
	if (cclas <= 6)
		sub.resize(3);
	else
		sub.resize(5);
	for (int i = 0; i < sub.size(); i++)
	{
		sub[i].sub = subject(i);
	}
}
void month::insertalldegree(vector<int> degreep, vector<int> degreesh, vector<int> degreeh)
{
	month::insertdegreeP(degreep);
	month::insertdegreeSH(degreesh);
	month::insertdegreeH(degreeh);
	donep = true;
	donesh = true;
	doneh = true;
	done = true;
}
void month::editorde(int newd, subject s, kindDegree kd)
{
	for (int i = 0; i < sub.size(); i++)
	{
		if (s == sub[i].sub)
		{
			if (kd == kindDegree::paper)
				sub[i].valueP = newd;
			else if (kd == kindDegree::oral)
				sub[i].valueSH = newd;
			else if (kd == kindDegree::homeW)
				sub[i].valueH = newd;
			return;
		}
	}
}
void month::maininsert(kindDegree kd, vector<int> degree)
{
	if (kd == kindDegree::paper)
		month::insertdegreeP(degree);
	else if (kd == kindDegree::oral)
		month::insertdegreeSH(degree);
	else if (kd == kindDegree::homeW)
		month::insertdegreeH(degree);
}
int month::rettotal()
{
	return total;
}
float month::retavrage()
{
	return avrage;
}
std::vector<nodesub> month::returnallsub()
{
	return sub;
}