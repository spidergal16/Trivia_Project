#include "LoginRequestHandler.h"
#include "RequestHandlerFactory.h"
#include "JsonRequestPacketDeserializer.h"
#include "JsonResponsePacketSerializer.h"
#include <iostream>

LoginManager::LoginManager(IDatabase* database)
{
    m_database = database;
}

LoginRequestHandler::~LoginRequestHandler()
{
}

LoginRequestHandler::LoginRequestHandler(LoginManager& loginManager, RequestHandlerFactory& handlerFactory) : m_loginManager(loginManager), m_handlerFactory(handlerFactory)
{    
}

bool LoginRequestHandler::isRequestRelevant(const RequestInfo& reqInfo) const
{
    if (reqInfo.buffer.size() <= 5)
    {
        return false;
    }
    return true;
}

RequestResult LoginRequestHandler::handleRequest(const RequestInfo& reqInfo)
{   
    std::cout << "check login handler" << std::endl;

    if (reqInfo.buffer.empty())
    {
        throw std::runtime_error("Buffer is empty!");
    }

    int codeInt = static_cast<int>(static_cast<unsigned char>(reqInfo.buffer[0]));
    std::cout << "handling login request with code: " << codeInt << std::endl;

    if (codeInt == LOGIN_CODE)
    {
        return this->login(reqInfo);
    }

    else if (codeInt == SIGNUP_CODE)
    {
        return this->signup(reqInfo);
    }

    else
    {
        throw std::runtime_error("Invalid code!test");
    }
}

RequestResult LoginRequestHandler::login(const RequestInfo& reqInfo)
{
    LoginRequest logRequest = JsonRequestPacketDeserializer::deserializeLoginRequest(reqInfo.buffer);

    unsigned int status = m_loginManager.login(logRequest.username, logRequest.password);

    LoginResponse logResponse;
    logResponse.status = status;

    Buffer responseBuffer = JsonResponsePacketSerializer::serializeResponse(logResponse);

    RequestResult reqResult;
    reqResult.response = responseBuffer;
    reqResult.newHandler = m_handlerFactory.createMenuRequestHandler(LoggedUser(logRequest.username));

    std::cout << "switched to menuRequestHandler" << std::endl;

    if (status == 1)
    {
        reqResult.newHandler = m_handlerFactory.createMenuRequestHandler(LoggedUser(logRequest.username));
    }
    
    return reqResult;
}

RequestResult LoginRequestHandler::signup(const RequestInfo& reqInfo)
{
    SignUpRequest signUpRequest = JsonRequestPacketDeserializer::deserializeSignUpRequest(reqInfo.buffer);

    unsigned int status = m_loginManager.signup(signUpRequest.username, signUpRequest.password, signUpRequest.email);

    SignupResponse signUpResponse;
    signUpResponse.status = status;

    Buffer responseBuffer = JsonResponsePacketSerializer::serializeResponse(signUpResponse);

    RequestResult reqResult;
    reqResult.response = responseBuffer;
    reqResult.newHandler = nullptr;

    return reqResult;
}
