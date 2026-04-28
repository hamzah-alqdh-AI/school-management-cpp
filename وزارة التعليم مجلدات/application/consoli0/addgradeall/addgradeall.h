#pragma once
#include "consoli0/consoli0.h"
enum class request_intention;
class addgradeall : public consoli0
{
public:
	data_bag mainI(data_bag_rec dbr) override;
};
