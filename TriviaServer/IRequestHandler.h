#pragma once

#include <vector>

class IRequestHandler
{
public:
	virtual bool isRequestRelevant(const RequestInfo& reqInfo) const = 0;
	virtual RequestResult handleRequest(const RequestInfo& reqInfo) = 0;
};