#include <iostream>
#include "coutdataS.h"
using namespace std;
void coutdataS::coutgrade(nodesub ns)
{
	if (ns.sub == subject::history)
		cout << "history : ";
	else if (ns.sub == subject::islamic)
		cout << "islamic : ";
	else if (ns.sub == subject::math)
		cout << "math : ";
	else if (ns.sub == subject::physic)
		cout << "physic : ";
	else if (ns.sub == subject::quraan)
		cout << "quraan : ";
	cout << "Paper : " << ns.valueP << " Oral : " << ns.valueSH << " HomeW : " << ns.valueH << " TOTAL : " << ns.total << endl;
}
dataEmer coutdataS::cinn(datarec dr)
{
	cout << "---------------------\n";
	cout << "TuF : " << dr.tuf << " PAID : " << dr.paid << " REST : " << dr.tuf - dr.paid << endl;
	cout << dr.id << " : " << dr.name << " : age : " << dr.age << " class : " << dr.clas << endl;
	for (int i = 0; i < dr.MNS.size(); i++)
	{
		cout << "Grade month : ";
		if (dr.month == 0)
			cout << i + 1 << endl;
		else
			cout << dr.month + 1 << endl;
		for (int j = 0; j < dr.MNS[i].msub.size(); j++)
		{
			coutgrade(dr.MNS[i].msub[j]);
		}
		cout << "TOTAL :: " << dr.total << endl;
		cout << "AVRAGE :: " << dr.avrage << endl;
	}
	cout << "------------------------------------\n";
	dataEmer de;
	return de;
}