#include "doubleLL.h"
#include "receptionG/reception.h"
#include "personf/person.h"
#include <iostream>
using std::make_unique;
using std::unique_ptr;
void MN::insertperson(unique_ptr<person> p)
{
	unique_ptr<node> newn = make_unique<node>();
	newn->p = move(p);
	if (!head)
	{
		head = move(newn);
		tail = head.get();
		return;
	}
	node* temp = newn.get();
	newn->prev = tail;
	tail->next = move(newn);
	tail = temp;
}
void MN::deleteperson(int id)
{
	if (!head)
		return;
	if (head->p->retid() == id)
	{
		if (head.get() == tail)
		{
			head = nullptr;
			tail = nullptr;
			return;
		}
		head = move(head->next);
		head->prev = nullptr;
		return;
	}
	if (tail->p->retid() == id)
	{
		tail = tail->prev;
		tail->next = nullptr;
		return;
	}
	unique_ptr<node>* temp = &head;
	while (*temp)
	{
		if ((*temp)->p->retid() == id)
		{
			(*temp)->next->prev = (*temp)->prev;
			(*temp)->prev->next = move((*temp)->next);
			return;
		}
		temp = &(*temp)->next;
	}
}
bool MN::searchperson(int id) const
{
	if (!head)
		return false;
	node* temp = head.get();
	while (temp)
	{
		if (temp->p->retid() == id)
			return true;
		temp = temp->next.get();
	}
	return false;
}
node* MN::gethead()
{
	return head.get();
}
void MN::inifi()
{
	head = nullptr;
	tail = nullptr;
}
int MN::retclass(int id)
{
	return searchbyref(id)->retclass();
}
person* MN::searchbyref(int id)
{
	if (searchperson(id))
	{
		if (!head)
			return nullptr;
		node* temp = head.get();
		while (temp)
		{
			if (temp->p->retid() == id)
				return temp->p.get();
			temp = temp->next.get();
		}
	}
	return nullptr;
}
void MN::loopall(reception& rec, consolI& ci)
{
	node* temp = head.get();
	while (temp)
	{
		temp->p.get()->accept(rec, ci);
		temp = temp->next.get();
	}
}
void MN::show()
{
	if (!head)
	{
		std::cout << "double is empty : ";
		return;
	}
	node* temp = head.get();
	while (temp)
	{
		std::cout << temp->p->retid() << " : ";
		temp = temp->next.get();
	}
}