#include "RoomMemeberRequestHandler.h"

bool RoomMemberRequestHandler::isRequestRelevant(const RequestInfo& reqInfo) const
{
    if (reqInfo.buffer.size() <= 5)
    {
        return false;
    }
    return true;
}

RequestResult RoomMemberRequestHandler::handleRequest(const RequestInfo& reqInfo)
{
    if (reqInfo.buffer.empty())
    {
        throw std::runtime_error("Buffer is empty!");
    }


}


