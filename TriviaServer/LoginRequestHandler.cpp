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
    
    return 
}
