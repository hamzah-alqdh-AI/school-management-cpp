#pragma once
#include "struct_node/struct_node.h"
class person;
class reception;
class consolI;
class MT
{
	std::unique_ptr<tree> root = nullptr;
public:
	void insertperson(std::unique_ptr<person> p);
	bool searchperson(int id) const;
	void deleteperson(int id);
	tree* getroot();
	void intifi();
	int retclass(int id);
	person* searchbyref(int id);
	void helploopall(tree* r, reception& rec, consolI& ci);
	void loopall(reception& rec, consolI& ci);
	void helpshow(tree* r);
	void show();
};
