#ifndef __LINK_H__
#define __LINK_H__
#include<iostream>
using namespace std;

#endif

struct node
{
	int data;
	int useless = 0;
	node* next;
	node(int a) :data(a), next(nullptr) {};
	node(int a, node* b) :data(a), next(b) {};
};
class link_list
{
private:
	node* const headptr;
public:
	link_list(const link_list&) = delete;
	link_list& operator=(const link_list&) = delete;
	link_list() :headptr(new node(0, nullptr)) {};
	~link_list()
	{
		while (headptr->data > 0)
		{
			this->erase(0);
		}
		delete headptr;
	};
	node* getheadptr() const
	{
		return headptr;
	}
	const int operator[](int pos) const
	{
		if (pos < 0 || pos >= headptr->data)
		{
			cout << "out of range!return a wrong numer 0!\n";
			return 0;
		}
		int i = 0;
		auto p = headptr->next;
		while (i < pos)
		{
			p = p->next;
			i++;
		}
		return p->data;

	}
	int& operator[](int pos)
	{
		if (pos < 0 || pos >= headptr->data)
		{
			cout << "out of range!return a wrong!\n";
			return headptr->useless;
		}
		int i = 0;
		auto p = headptr->next;
		while (i < pos)
		{
			p = p->next;
			i++;
		}
		return (p->data);

	}
	void add_ahead(int num)
	{
		node* temp = new node(num);
		temp->next = headptr->next;
		headptr->next = temp;
		headptr->data += 1;
	}
	void add_back(int num)
	{
		node* temp = new node(num);
		auto p = headptr;
		while (p->next != nullptr)
		{
			p = p->next;
		}
		p->next = temp;
		headptr->data += 1;
	}
	bool insert(int num, int pos)
	{
		if (pos < 0 || pos > headptr->data)
		{
			cout << "invalid\n";
			return false;
		}
		auto p = headptr;
		int i = 0;
		while (i < pos)
		{
			p = p->next;
			i++;
		}
		node* temp = new node(num);
		temp->next = p->next;
		p->next = temp;
		headptr->data += 1;
		return true;
	}
	bool erase(int pos)
	{
		if (pos < 0 || pos >= headptr->data)
		{
			cout << "invalid\n";
			return false;
		}
		int i = 0;
		auto p = headptr;
		while (i < pos)
		{
			p = p->next;
			i++;
		}
		auto temp = p->next;
		p->next = p->next->next;
		delete temp;
		headptr->data -= 1;
		return true;
	}

};
ostream& operator<<(ostream& a, const link_list& b)
{
	auto p = b.getheadptr();
	a << "head";
	while (p->next != nullptr)
	{
		p = p->next;
		a << "-->" << p->data;
	}
	a << "-->tail";
	return a;
}
bool find(int n, const link_list& k)
{
	auto p = k.getheadptr()->next;
	while (p != nullptr)
	{
		if (p->data == n)
			return true;
		p = p->next;
	}
	return false;
}
