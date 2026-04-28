#include "MID.h"
#include <iostream>
using namespace std;
bool MTID::BEsure(treeID* r, int id)
{
	if (!r)
		return false;
	if (r->id == id)
	{
		deep = 0;
		return true;
	}
	deep++;
	if (id > r->id)
		return BEsure(r->right.get(), id);
	else
		return BEsure(r->left.get(), id);
}
bool MTID::isDepthExceeded(int depth, int nodcount)
{
	int logdepth = 0;
	for (int i = 1; i < nodcount; logdepth++)
		i *= 2;
	logdepth *= 2;
	return (depth > logdepth);
}
float MTID::depthScore(int depth, int nodcount)
{
	int logdepth = 0;
	for (int i = 1; i < nodcount; logdepth++)
		i *= 2;
	if (logdepth == 0)
		logdepth++;
	return float(depth)/float(logdepth);
}
bool MTID::shouldReBalance(int should, int depth, int nodcount)
{
	float depthSco = depthScore(depth, nodcount);
	if (nodcount == 0)
		nodcount++;
	float shouldsc = float(should) / (float(nodcount) / 100.00);
	return (depthSco + shouldsc > 3.5);
}
void MTID::collectInOrder(treeID* root, std::vector<int>& IDS)
{
	if (!root)
		return;
	collectInOrder(root->left.get(), IDS);
	IDS.push_back(root->id);
	collectInOrder(root->right.get(), IDS);
}
void MTID::build(unique_ptr<treeID>& root, std::vector<int>& IDS, int l, int r)
{
	if (r < l)
	{
		root.reset();
		return;
	}
	int mid = (l + r) / 2;
	root = std::make_unique<treeID>();
	root->id = IDS[mid];
	build(root->right, IDS, mid + 1, r);
	build(root->left, IDS, l, mid - 1);
}
void MTID::reBalance(unique_ptr<treeID>& root)
{
	std::vector<int> IDS;
	collectInOrder(root.get(), IDS);
	root.reset();
	build(root, IDS, 0, IDS.size() - 1);
}
void MTID::show(treeID* root, int dep)
{
	if (!root)
	{
		return;
	}
	show(root->right.get(), dep + 1);
	for (int i = 0; i < dep * 10; i++)
		std::cout << " ";
	std::cout << root->id << "||" << dep << '\n';
	show(root->left.get(), dep + 1);
	dep++;
}
void MTID::insertid(unique_ptr<treeID>& root, int id)
{
	unique_ptr<treeID>* temp = &root;
	while (1)
	{
		if (!(*temp))
		{
			unique_ptr<treeID> newt = make_unique<treeID>();
			newt->id = id;
			*temp = move(newt);
			return;
		}
		if ((*temp)->id < id)
			temp = &(*temp)->right;
		else
			temp = &(*temp)->left;
	}
}
int MTID::toint(string name)
{
	int i = 1;
	for (char ch : name)
	{
		i *= int(ch);
	}
	return i;
}
int MTID::makeID(unique_ptr<treeID>& root, int kind, string name, int clas, int& depth, int& counter, int& cre, int& should)
{
	n = name;
	int countertry = 0;
	int intname = toint(name);
	int c = intname % 10;
	if (c == 0 || c == 1)
		c++;
	long long id = 0;
	string sid = "";
	while (1)
	{
		//countertry++;
		int oldid = id;
		c *= c;
		id = (intname % c) + kind;
		if (kind == 1000)
			sid = "1" + to_string(id);
		else
			sid = "2" + to_string(clas) + to_string(id);
		id = stoll(sid);
		if (id > int(id) || (kind == 1000 && id < 1000) || (kind == 2000 && id < 2100))
		{
			intname *= 999;
			c += 7;
			continue;
		}
		if (id == oldid)
			id += 37;
		if (!BEsure(root.get(), id))
		{
			counter++;
			if (deep > depth)
			{
				depth = deep;
				if(isDepthExceeded(depth, counter))
					should++;
			}
			if (shouldReBalance(should, depth, counter))
			{
				//show(root.get(), 0);
				//std::cout << "|||||||||||||||||||||||||||\n\n";
				//show(root.get(), 0);
				depth = 0;
				deep = 0;
				should = 0;
				cre++;
				reBalance(root);
				//std::cout << "REBALANCE----------------------------" << cre << '\n';
			}
			insertid(root, id);
			//std::cout << n << "||" << id << "||" << deep << "||" << depth << "||" << cre << "||" << countertry << '\n';
			deep = 0;
			return id;
		}
		intname *= 999;
		c += 7;
	}
}
void MTID::deleteID(unique_ptr<treeID>& root, int id)
{
	if(!MTID::BEsure(root.get(), id))
		return;
	if (!root)
		return;
	unique_ptr<treeID>* temp = &root;
	unique_ptr<treeID>* prev = nullptr;
	while (true)
	{
		if (id == (*temp)->id)
			break;
		if (!(*temp))
			return;
		prev = temp;
		if (id > (*temp)->id)
			temp = &(*temp)->right;
		else
			temp = &(*temp)->left;
	}
	if (!(*temp)->right && !(*temp)->left)
	{
		if ((*temp) == root)
		{
			root = nullptr;
			return;
		}
		if ((*prev)->right == *temp)
			(*prev)->right = nullptr;
		else
			(*prev)->left = nullptr;
		return;
	}
	if (!(*temp)->right || !(*temp)->left)
	{
		if ((*temp) == root)
		{
			if ((*temp)->right)
				root = move((*temp)->right);
			else
				root = move((*temp)->left);
			return;
		}
		if ((*prev)->right == *temp)
		{
			if ((*temp)->right)
				(*prev)->right = move((*temp)->right);
			else
				(*prev)->right = move((*temp)->left);
			return;
		}
		if ((*temp)->right)
			(*prev)->left = move((*temp)->right);
		else
			(*prev)->left = move((*temp)->left);
		return;
	}
	unique_ptr<treeID>* succ = &(*temp)->right;
	while ((*succ)->left)
		succ = &(*succ)->left;
	(*temp)->id = (*succ)->id;
	*succ = move((*succ)->right);
}