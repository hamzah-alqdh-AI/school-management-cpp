#pragma once
#include <string>
#include <memory>
#include "MIDf/MID.h"
class person;
class MTID;
class treeID;
class factory
{
	std::unique_ptr<person> p;
	std::unique_ptr<MTID> d;
public:
	factory(std::unique_ptr<treeID>& root, std::string gname, int gage, int gsalary, int gclas, int& depth, int& counter, int& cre, int& should);
	person* retpersonstorage();
	std::unique_ptr<person> retperson();
};
