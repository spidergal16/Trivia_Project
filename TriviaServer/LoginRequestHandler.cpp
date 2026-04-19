#include "LoginRequestHandler.h"

bool LoginRequestHandler::isRequestRelevant(RequestInfo reqInfo)
{
    if (reqInfo.buffer.size() <= 5)
    {
        return false;
    }
    return true;
}

RequestResult LoginRequestHandler::handleRequest(RequestInfo reqInfo)
{
    JsonRequestPacketDeserializer::LoginRequest loginInfo = JsonRequestPacketDeserializer::deserializeLoginRequest(message);

    LoginResponse response;
    response.status = 1;

    std::vector<unsigned char> responseBuffer = JsonResponsePacketSerializer::serializeResponse(response);
    return 
}
