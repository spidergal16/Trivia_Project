#pragma once

#include <vector>

class IRequestHandler
{
public:
	typedef struct RequestInfo
	{
		unsigned char id;
		time_t receivalTime;
		std::vector<unsigned char> buffer;
	} RequestInfo;

	typedef struct RequestResult
	{
		std::vector<unsigned char> response;
		IRequestHandler* newHandler;
	} RequestResult;

	virtual bool isRequestRelevant(const RequestInfo& reqInfo) const = 0;
	virtual RequestResult handleRequest(const RequestInfo& reqInfo) = 0;
};