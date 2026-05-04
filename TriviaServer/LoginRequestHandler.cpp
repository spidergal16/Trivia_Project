#include "LoginRequestHandler.h"
#include "RequestHandlerFactory.h"
#include "JsonRequestPacketDeserializer.h"
#include "JsonResponsePacketSerializer.h"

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

IRequestHandler::RequestResult LoginRequestHandler::handleRequest(const RequestInfo& reqInfo)
{
    if (reqInfo.buffer.empty())
    {
        throw std::runtime_error("Buffer is empty!");
    }

    int codeInt = static_cast<int>(static_cast<unsigned char>(reqInfo.buffer[0]));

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
        throw std::runtime_error("Invalid code!");
    }
}

IRequestHandler::RequestResult LoginRequestHandler::login(const RequestInfo& reqInfo)
{
    JsonRequestPacketDeserializer::LoginRequest logRequest = JsonRequestPacketDeserializer::deserializeLoginRequest(reqInfo.buffer);

    unsigned int status = m_loginManager.login(logRequest.username, logRequest.password);

    JsonResponsePacketSerializer::LoginResponse logResponse;
    logResponse.status = status;

    Buffer responseBuffer = JsonResponsePacketSerializer::serializeResponse(logResponse);

    IRequestHandler::RequestResult reqResult;
    reqResult.response = responseBuffer;
    reqResult.newHandler = nullptr;

    return reqResult;
}

IRequestHandler::RequestResult LoginRequestHandler::signup(const RequestInfo& reqInfo)
{
    JsonRequestPacketDeserializer::SignUpRequest signUpRequest = JsonRequestPacketDeserializer::deserializeSignUpRequest(reqInfo.buffer);

    unsigned int status = m_loginManager.signup(signUpRequest.username, signUpRequest.password, signUpRequest.email);

    JsonResponsePacketSerializer::SignupResponse signUpResponse;
    signUpResponse.status = status;

    Buffer responseBuffer = JsonResponsePacketSerializer::serializeResponse(signUpResponse);

    IRequestHandler::RequestResult reqResult;
    reqResult.response = responseBuffer;
    reqResult.newHandler = nullptr;

    return reqResult;
}
