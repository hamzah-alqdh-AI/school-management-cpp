#pragma once
#include <string>
class report
{
	std::string retsub(int ns);
	void makeonet(std::string link, std::string id);
	void maketeatcher();
	void makeones(std::string link, std::string id, int clas);
	void makeoneclass(int clas);
	void makestudent();
public:
	void makerep();
};