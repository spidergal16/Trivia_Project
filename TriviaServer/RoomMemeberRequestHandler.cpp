#include "RoomMemeberRequestHandler.h"

RequestResult RoomMemberRequestHandler::leaveRoom(const RequestInfo& reqInfo)
{
    return RequestResult();
}

RequestResult RoomMemberRequestHandler::getRoomState(const RequestInfo& reqInfo)
{
    unsigned int status = this->m_roomManager.getRoomState((this->m_room.getMetadata()).id);                

    GetRoomStateResponse responseInfo;
    responseInfo.status = status;   
    responseInfo.hasGameBegun = this->m_room.isActive();
    responseInfo.players = this->m_room.getAllUsers();
    responseInfo.questionsCount = this->m_room.getMetadata().numOfQuestionsInGame;
    responseInfo.answerTimeout = this->m_room.getMetadata().timePerQuestion;

    Buffer responseBuffer = JsonResponsePacketSerializer::serializeResponse(responseInfo);
    RequestResult result;
    result.response = responseBuffer;
    result.newHandler = nullptr;

    return result;
}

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

    switch (reqInfo.id)
    {
    case LEAVE_ROOM_CODE:
        return leaveRoom(reqInfo);
        break;

    case GET_ROOM_STATE_CODE:
        return getRoomState(reqInfo);
        break;

    case START_GAME_CODE:
        

    default:
        throw std::runtime_error("Invalid Code!");
    }
}


