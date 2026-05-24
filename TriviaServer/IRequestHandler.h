#pragma once

#include <vector>
#include "Structs.h"

class IRequestHandler
{
public:
	virtual bool isRequestRelevant(const RequestInfo& reqInfo) const = 0;
	virtual RequestResult handleRequest(const RequestInfo& reqInfo) = 0;
};