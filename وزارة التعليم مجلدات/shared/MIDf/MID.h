#pragma once
#include <memory>
#include <vector>
#include <string>
using std::unique_ptr;
using std::string;
struct treeID
{
	int id;
	unique_ptr<treeID> right = nullptr;
	unique_ptr<treeID> left = nullptr;
};
class MTID
{
	string n;
	int deep = 0;;
	bool BEsure(treeID* r, int id);
	int toint(string name);
	bool isDepthExceeded(int depth, int nodcount);
	float depthScore(int depth, int nodcount);
	bool shouldReBalance(int should, int depth, int nodcount);
	void collectInOrder(treeID* root, std::vector<int>& IDS);
	void build(unique_ptr<treeID>& root, std::vector<int>& IDS, int l, int r);
public:
	void reBalance(unique_ptr<treeID>& root);
	void show(treeID* root, int dep);
	void insertid(unique_ptr<treeID>& root, int id);
	int makeID(unique_ptr<treeID>& root, int kind, string name, int clas, int& depth, int& counter, int& cre, int& should);
	void deleteID(unique_ptr<treeID>& root, int id);
};