#include "hash_table.h"
#include "receptionG/reception.h"
#include "personf/person.h"
#include "alltypesf/alltypes.h"
#include <iostream>
using std::make_unique;
using std::unique_ptr;
using std::vector;
void MHT::matrixinti(vector<unique_ptr<hasht>>& newarr)
{
	for (int i = 0; i < newarr.size(); i++)
		newarr[i] = make_unique<hasht>();
}
MHT::MHT() :max(10), arr(10)
{
	matrixinti(arr);
}
int MHT::findindex(int id)
{
	int index = ((id ^ (id >> 7)) ^ (id << 31)) % max;
	if (index < 0)
		index *= -1;
	return index;
}
void MHT::totree(unique_ptr<hasht>& h)
{
	node* temp = h->d->gethead();
	while (temp)
	{
		h->t->insertperson(move(temp->p));
		temp = temp->next.get();
	}
	h->d->inifi();
}
void MHT::insertperson(vector<unique_ptr<hasht>>& arr1, unique_ptr<person> p)
{
	int f = findindex(p->retid());
	if (arr1[f]->Ccrush == 0)
	{
		//arr1[f] = make_unique<hasht>();
		if (!arr1[f]->d)
			arr1[f]->d = make_unique<MN>();
		c++;
	}
	arr1[f]->Ccrush++;
	if (arr1[f]->Ccrush == 5)
	{
		if (!arr1[f]->t)
			arr1[f]->t = make_unique<MT>();
		totree(arr1[f]);
		arr1[f]->d = nullptr;
		arr1[f]->t->insertperson(move(p));
		return;
	}
	if (arr1[f]->Ccrush < 5)
	{
		arr1[f]->d->insertperson(move(p));
	}
	else
	{
		arr1[f]->t->insertperson(move(p));
	}
}
void MHT::helptodouble(tree* root, unique_ptr<hasht>& h)
{
	if (!root)
		return;
	h->d->insertperson(move(root->p));
	helptodouble(root->right.get(), h);
	helptodouble(root->left.get(), h);
}
void MHT::todouble(unique_ptr<hasht>& h)
{
	helptodouble(h->t->getroot(), h);
	h->t->intifi();
}
int MHT::searchperson(int id)
{
	int f = findindex(id);
	if (arr[f])
	{
		if (arr[f]->d)
		{
			if (arr[f]->d->searchperson(id))
				return 1;
		}
		else if (arr[f]->t)
		{
			if (arr[f]->t->searchperson(id))
				return 2;
		}
	}
	return 0;
}
void MHT::deleteperson(int id)
{
	rehash();
	int f = findindex(id);
	//std::cout << "delete " << id << " from index " << f << '\n';
	int des = searchperson(id);
	if (!des)
		return;
	arr[f]->Ccrush--;
	if (des == 1)
	{
		arr[f]->d->deleteperson(id);
		if (!arr[f]->Ccrush)
		{
			arr[f]->d = nullptr;
			c--;
		}
		counterperson--;
		return;
	}
	if (arr[f]->Ccrush == 4)
	{
		arr[f]->t->deleteperson(id);
		arr[f]->d = std::make_unique<MN>();
		todouble(arr[f]);
		arr[f]->t = nullptr;
		counterperson--;
		return;
	}
	arr[f]->t->deleteperson(id);
	counterperson--;
}
void MHT::redouble(MN* d, vector<unique_ptr<hasht>>& newarr)
{
	node* temp = d->gethead();
	while (temp)
	{
		insertperson(newarr, move(temp->p));
		temp = temp->next.get();
	}
}
void MHT::retree(tree* root, vector<unique_ptr<hasht>>& newarr)
{
	if (!root)
		return;
	insertperson(newarr, move(root->p));
	retree(root->right.get(), newarr);
	retree(root->left.get(), newarr);
}
void MHT::rehash()
{
	int oldmax = max;
	if (c == (max / 4) * 3 || counterperson > 3 * max)
		max *= 2;
	else if (max > 10 && c < (max / 5))
		max /= 2;
	if (max == oldmax)
		return;
	c = 0;
	counterrehash++;
	vector<unique_ptr<hasht>> newarr(max);
	newarr.resize(max);
	matrixinti(newarr);
	for (int i = 0; i < oldmax; i++)
	{
		if (arr[i]->Ccrush == 0)
			continue;
		else if (arr[i]->Ccrush < 5)
			redouble(arr[i]->d.get(), newarr);
		else
			retree(arr[i]->t->getroot(), newarr);
	}
	arr = move(newarr);
}
void MHT::insertready(unique_ptr<person> p)
{
	counterperson++;
	rehash();
	insertperson(arr, move(p));
}
person* MHT::searchbyref(int id)
{
	int f = findindex(id);
	//std::cout << "befsh : ";
	if (arr[f])
	{
		if (arr[f]->d)
		{
			//std::cout << "d : ";
			if (arr[f]->d->searchperson(id))
			{
				return arr[f]->d->searchbyref(id);
			}
		}
		else if (arr[f]->t)
		{
			//std::cout << "t : ";
			if (arr[f]->t->searchperson(id))
				return arr[f]->t->searchbyref(id);
		}
	}
	return nullptr;
}
serper MHT::retkind(int id)
{
	if (searchbyref(id))
		return searchbyref(id)->retkind();
	else
		return serper::nothing;
}
int MHT::retclass(int id)
{
	return searchbyref(id)->retclass();
}
void MHT::loopall(reception& rec, consolI& ci)
{
	for (int i = 0; i < max; i++)
	{
		if (arr[i])
		{
			if (arr[i]->d)
				arr[i]->d->loopall(rec, ci);
			else if (arr[i]->t)
				arr[i]->t->loopall(rec, ci);
		}
	}
}
void MHT::show()
{
	//if (max > 100)
	{
		std::cout << max << " : " << counterperson << '\n';
		//return;
	}
	std::cout << "All people : " << counterperson << '\n';
	std::cout << "size hash : " << max << '\n';
	std::cout << "rehash : " << counterrehash << '\n';
	for (int i = 0; i < max; i++)
	{
		std::cout << "INDEX " << i << " : ";
		if (arr[i]->Ccrush == 0)
			std::cout << "empty";
		else if(arr[i]->Ccrush<5)
		{
			std::cout << " is double : ";
			arr[i]->d->show();
		}
		else
		{
			std::cout << " is tree : ";
			arr[i]->t->show();
		}
		std::cout << '\n';
	}
}