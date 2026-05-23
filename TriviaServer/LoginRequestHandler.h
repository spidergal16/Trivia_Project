#pragma once
#include "IRequestHandler.h"
#include "LoginManager.h"
#include "Structs.h"
#include "RequestHandlerFactory.h"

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