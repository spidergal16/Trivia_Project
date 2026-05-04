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
	bool isRequestRelevant(const RequestInfo& reqInfo) const override;
	RequestResult handleRequest(const RequestInfo& reqInfo) override;

private:
	RequestResult login(const RequestInfo& reqInfo);
	RequestResult signup(const RequestInfo& reqInfo);

	LoginManager& m_loginManager;
	RequestHandlerFactory& m_handlerFactory;
};