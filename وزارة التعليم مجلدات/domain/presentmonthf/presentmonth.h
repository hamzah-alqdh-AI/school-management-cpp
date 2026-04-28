#pragma once
#include<vector>
#include <memory>
class presentmonth
{
	std::vector<bool> ispresent;
	int days;
public:
	presentmonth(int m);
	void oneday(int i);
	int global();
	std::vector<bool> getpresent() const;
};
