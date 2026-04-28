#include "cleanline.h"
std::string cleanline::clean(std::string s)
{
	size_t start = s.find_first_not_of(" \n\r\t");
	size_t end = s.find_last_not_of(" \n\r\t");
	if (start == std::string::npos)
		return "";
	return s.substr(start, end - start + 1);
}