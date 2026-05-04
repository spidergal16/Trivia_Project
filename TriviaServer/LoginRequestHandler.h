#pragma once
#include "IRequestHandler.h"
#include "LoginManager.h"

class RequestHandlerFactory;

#define LOGIN_CODE 102
#define SIGNUP_CODE 103


class LoginRequestHandler : public IRequestHandler
{
public:
	virtual ~LoginRequestHandler();
	LoginRequestHandler(LoginManager& loginManager, RequestHandlerFactory& handlerFactory);
	bool isRequestRelevant(RequestInfo& reqInfo) const override;
	RequestResult handleRequest(RequestInfo& reqInfo) override;

private:
	RequestResult login(RequestInfo& reqInfo);
	RequestResult signup(RequestInfo& reqInfo);

	LoginManager& m_loginManager;
	RequestHandlerFactory& m_handlerFactory;
};