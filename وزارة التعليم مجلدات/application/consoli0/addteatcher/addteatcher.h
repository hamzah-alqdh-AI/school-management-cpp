#pragma once
#include "consoli0/consoli0.h"
struct data_bag;
enum class subject;
class addteatcher : public consoli0
{
public:
	subject cinsub();
	data_bag mainI(data_bag_rec dbr) override;
};