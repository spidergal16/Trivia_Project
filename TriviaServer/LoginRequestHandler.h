#pragma once
#include "IRequestHandler.h"

class LoginRequestHandler : public IRequestHandler
{
public:
	bool isRequestRelevant(RequestInfo reqInfo) override;
	RequestResult handleRequest(RequestInfo reqInfo) override;

private:
	RequestResult login(RequestInfo reqInfo);
	RequestResult signup(RequestInfo reqInfo);

	/*LoginManager& m_loginManager;
	RequestHandlerFactory& m_handlerFactory;*/
};