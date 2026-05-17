#include "RoomMemeberRequestHandler.h"
#include <algorithm>

RequestResult RoomMemberRequestHandler::leaveRoom(const RequestInfo& reqInfo)
{
    RequestResult result;
    LeaveRoomResponse response;
    std::vector<std::string> players = this->m_room.getAllUsers();

    if (std::find(players.begin(), players.end(), this->m_user.getUsername()) != players.end())
    {
        this->m_room.removeUser(this->m_user);
        response.status = 1;
        result.newHandler = this->m_handleFactory.createMenuRequestHandler(this->m_user);
    }
        
    else
    {
        response.status = 0;
    }
    
    Buffer responseBuffer = JsonResponsePacketSerializer::serializeResponse(response);
    
    result.response = responseBuffer;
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

    default:
        throw std::runtime_error("Invalid Code!");
    }
}


