#pragma once
#include <string>
struct data_editor;
enum class kindDegree;
class editor
{
	std::string namesub(int i);
	int lineedit(kindDegree kd);
	void present(data_editor de);
	void salary(data_editor de);
	void nascp(data_editor de);
	void grade(data_editor de);
public:
	void edit(data_editor de);
};