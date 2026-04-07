#pragma once
#include "IRequestHandler.h"

class LoginRequestHandler : public IRequestHandler
{
public:
	bool isRequestRelevant(RequestInfo);
	RequestResult handleRequest(RequestInfo);

private:
	RequestResult login(RequestInfo);
	RequestResult signup(RequestInfo);

	LoginManager& m_loginManager;
	RequestHandlerFactory& m_handlerFactory;
};