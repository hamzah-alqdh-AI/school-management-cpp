#pragma once
#include "typesave.h"
class person;
struct data_person;
class tostorage
{
public:
	data_person change(const person& p);
};