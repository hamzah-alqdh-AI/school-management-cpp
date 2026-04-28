#pragma once
#include <vector>
#include <memory>
class person;
class MN;
class MT;
struct node
{
	std::unique_ptr<person> p;
	std::unique_ptr<node> next = nullptr;
	node* prev = nullptr;
};
struct tree
{
	std::unique_ptr<person> p;
	std::unique_ptr<tree> right = nullptr;
	std::unique_ptr<tree> left = nullptr;
};
struct hasht
{
	int Ccrush = 0;
	std::unique_ptr<MN> d = std::make_unique<MN>();
	std::unique_ptr<MT> t = std::make_unique<MT>();
};