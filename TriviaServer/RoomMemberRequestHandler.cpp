#include "RoomMemberRequestHandler.h"
#include "RequestHandlerFactory.h"
#include "MenuRequestHandler.h"
#include "GameRequestHandler.h"
#include <algorithm>
#include <iostream>

RequestResult RoomMemberRequestHandler::leaveRoom(const RequestInfo& reqInfo)
{
    RequestResult result;
    LeaveRoomResponse response;
    std::vector<std::string> players = this->m_room.getAllUsers();

    // Check if player is in the room and remove him
    if (std::find(players.begin(), players.end(), this->m_user.getUsername()) != players.end())
    {
        this->m_room.removeUser(this->m_user);
        response.status = 1;
        result.newHandler = this->m_handleFactory.createMenuRequestHandler(this->m_user);
    }
        
    else
    {
        response.status = 0;
        result.newHandler = nullptr;
    }
    
    // Return the result
    Buffer responseBuffer = JsonResponsePacketSerializer::serializeResponse(response);
    
    result.response = responseBuffer;

    return result;
}

RequestResult RoomMemberRequestHandler::getRoomState(const RequestInfo& reqInfo)
{
    unsigned int status = this->m_roomManager.getRoomState((this->m_room.getMetadata()).id);                

    // Build the response
    GetRoomStateResponse responseInfo;
    responseInfo.status = status;

    RequestResult result;

    if(status == 1)
    {
		responseInfo.hasGameBegun = this->m_room.getMetadata().hasGameBegun;
        responseInfo.players = this->m_room.getAllUsers();
        responseInfo.questionsCount = this->m_room.getMetadata().numOfQuestionsInGame;
        responseInfo.answerTimeout = this->m_room.getMetadata().timePerQuestion;

        if (responseInfo.hasGameBegun == true)
        {
            result.newHandler = m_handleFactory.createGameRequestHandler(m_user, m_room);

            this->m_room.removeUser(this->m_user);

            if (this->m_room.getLoggedUsersVector().size() == 0)
            {
                this->m_roomManager.deleteRoom(this->m_room.getMetadata().id);
            }
        }
	}
    else
    {
        responseInfo.hasGameBegun = false;
        responseInfo.players = std::vector<string>();
        responseInfo.questionsCount = 0;
        responseInfo.answerTimeout = 0;
        result.newHandler = m_handleFactory.createMenuRequestHandler(m_user);
    }

    // Build the result and return it
    Buffer responseBuffer = JsonResponsePacketSerializer::serializeResponse(responseInfo);
    result.response = responseBuffer;

    return result;
}

RoomMemberRequestHandler::RoomMemberRequestHandler(Room& room, LoggedUser user, RoomManager& manager, RequestHandlerFactory& factory) : m_roomManager(manager), m_handleFactory(factory), m_user(user), m_room(room)
{
}

bool RoomMemberRequestHandler::isRequestRelevant(const RequestInfo& reqInfo) const
{
    return reqInfo.id == LEAVE_ROOM_CODE || reqInfo.id == GET_ROOM_STATE_REQUEST;
}

RequestResult RoomMemberRequestHandler::handleRequest(const RequestInfo& reqInfo)
{
    if (reqInfo.buffer.empty())
    {
        throw std::runtime_error("Buffer is empty!");
    }

    int codeInt = static_cast<int>(static_cast<unsigned char>(reqInfo.buffer[0]));
    std::cout << "room member handling code: " << codeInt << std::endl;
    switch (codeInt)
    {
    case LEAVE_ROOM_CODE:
        return leaveRoom(reqInfo);        

    case GET_ROOM_STATE_REQUEST:
        return getRoomState(reqInfo);        

    default:
        std::cout << "invalid code: " << reqInfo.id << std::endl;
        std::vector<unsigned char> errorPacket = { 99, 0 , 0 ,0, 0 };
        return RequestResult{ errorPacket, nullptr };
    }
}


