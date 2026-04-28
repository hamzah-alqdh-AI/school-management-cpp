#pragma once
#include "struct_node/struct_node.h"
class person;
class reception;
class consolI;
class MN
{
	std::unique_ptr<node> head = nullptr;
	node* tail = nullptr;
public:
	void insertperson(std::unique_ptr<person> p);
	void deleteperson(int id);
	bool searchperson(int id) const;
	node* gethead();
	void inifi();
	int retclass(int id);
	person* searchbyref(int id);
	void loopall(reception& rec, consolI& ci);
	void show();
};