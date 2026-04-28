#include "change.h"
#include <iostream>
std::string change::numtostring(double i)
{
	std::string s = "";
	if (i < 0)
	{
		i = i * -1;
		s += '-';
	}
	if (i - int(i) != 0)
	{
		float b = i - int(i);
		i = int(i);
		s += numtostring(i);
		s += '.';
		while (true)
		{
			b = b * 10;
			if (b - int(b) == 0 || b - int(b) < 0.4)
				break;
		}
		s += numtostring(int(b));
		return s;
	}
	int j = 10;
	for (j; j < i; j *= 10);
	j = j / 10;
	for (j; j >= 1; j /= 10)
	{
		int u = i / j;
		s += u + '0';
		i = i - (u * j);
	}
	return s;
}