#pragma once
#include <vector>
#include "struct_node/struct_node.h"
#include "double_LL/doubleLL.h"
#include "tree/tree.h"
class person;
class reception;
class consolI;
enum class serper;
class MHT
{
	int max;
	int c = 0;
	int counterrehash = 0;
	int counterperson = 0;
	std::vector<std::unique_ptr<hasht>> arr;
public:
	void matrixinti(std::vector<std::unique_ptr<hasht>>& newarr);
	MHT();
	int findindex(int id);
	void totree(std::unique_ptr<hasht>& h);
	void insertperson(std::vector<std::unique_ptr<hasht>>& arr1, std::unique_ptr<person> p);
	void helptodouble(tree* root, std::unique_ptr<hasht>& h);
	void todouble(std::unique_ptr<hasht>& h);
	int searchperson(int id);
	void deleteperson(int id);
	void redouble(MN* d, std::vector<std::unique_ptr<hasht>>& newarr);
	void retree(tree* root, std::vector<std::unique_ptr<hasht>>& newarr);
	void rehash();
	void insertready(std::unique_ptr<person> p);
	person* searchbyref(int id);
	serper retkind(int id);
	int retclass(int id);
	void loopall(reception& rec, consolI& ci);
	void show();
};
