#pragma once
#include "IRequestHandler.h"
#include "LoginManager.h"
#include "RequestHandlerFactory.h"

#define LOGIN_CODE 102
#define SIGNUP_CODE 103


class LoginRequestHandler : public IRequestHandler
{
public:
	virtual ~LoginRequestHandler();
	LoginRequestHandler() = default;
	bool isRequestRelevant(RequestInfo reqInfo) override;
	RequestResult handleRequest(RequestInfo reqInfo) override;

private:
	RequestResult login(RequestInfo reqInfo);
	RequestResult signup(RequestInfo reqInfo);

	LoginManager& m_loginManager;
	RequestHandlerFactory& m_handlerFactory;
};