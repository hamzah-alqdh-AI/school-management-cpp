#include "tree.h"
#include "receptionG/reception.h"
#include "personf/person.h"
#include <iostream>
using std::make_unique;
using std::unique_ptr;
void MT::insertperson(unique_ptr<person> p)
{
	unique_ptr<tree>* temp = &root;
	while (true)
	{
		if (!(*temp))
		{
			unique_ptr<tree> newr = make_unique<tree>();
			newr->p = move(p);
			*temp = move(newr);
			return;
		}
		if ((*temp)->p->retid() < p->retid())
			temp = &(*temp)->right;
		else
			temp = &(*temp)->left;
	}
}
bool MT::searchperson(int id) const
{
	tree* temp = root.get();
	while (temp)
	{
		if (temp->p->retid() == id)
			return true;
		if (id > temp->p->retid())
			temp = temp->right.get();
		else
			temp = temp->left.get();
	}
	return false;
}
void MT::deleteperson(int id)
{
	if (!root || !searchperson(id))
		return;
	unique_ptr<tree>* temp = &root;
	unique_ptr<tree>* prev = nullptr;
	while (true)
	{
		if ((*temp)->p->retid() == id)
			break;
		prev = temp;
		if (id > (*temp)->p->retid())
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
		if ((*prev)->right == (*temp))
			(*prev)->right = nullptr;
		else
			(*prev)->left = nullptr;
		return;
	}
	if (!(*temp)->right || !(*temp)->left)
	{
		if ((*temp) == root)
		{
			if (root->right)
				root = move(root->right);
			else
				root = move(root->left);
			return;
		}
		if ((*prev)->right == (*temp))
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
	unique_ptr<tree>* succ = &(*temp)->right;
	while ((*succ)->left)
		succ = &(*succ)->left;
	(*temp)->p = move((*succ)->p);
	(*succ) = move((*succ)->right);
}
tree* MT::getroot()
{
	return root.get();
}
void MT::intifi()
{
	root = nullptr;
}
int MT::retclass(int id)
{
	return searchbyref(id)->retclass();
}
person* MT::searchbyref(int id)
{
	if (searchperson(id))
	{
		tree* temp = root.get();
		while (temp)
		{
			if (temp->p->retid() == id)
				return temp->p.get();
			if (id > temp->p->retid())
				temp = temp->right.get();
			else
				temp = temp->left.get();
		}
	}
	return nullptr;
}
void MT::helploopall(tree* r, reception& rec, consolI& ci)
{
	if (!r)
		return;
	r->p->accept(rec, ci);
	helploopall(r->right.get(), rec, ci);
	helploopall(r->left.get(), rec, ci);
}
void MT::loopall(reception& rec, consolI& ci)
{
	helploopall(root.get(), rec, ci);
}
void  MT::helpshow(tree* r)
{
	if (!r)
		return;
	helpshow(r->left.get());
	std::cout << r->p->retid() << " : ";
	helpshow(r->right.get());
}
void MT::show()
{
	if (!root)
	{
		std::cout << "tree is empty : ";
		return;
	}
	helpshow(root.get());
}