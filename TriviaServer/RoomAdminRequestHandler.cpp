#include "RoomAdminRequestHandler.h"
#include "RequestHandlerFactory.h"
#include <algorithm>
#include <iostream>

RoomAdminRequestHandler::RoomAdminRequestHandler(const Room& room, const LoggedUser& user, RoomManager& manager, RequestHandlerFactory& factory) : m_roomManager(manager), m_handleFactory(factory), m_user(user)
{
    this->m_room = room;        
}

bool RoomAdminRequestHandler::isRequestRelevant(const RequestInfo& reqInfo) const
{
    return (reqInfo.id == CLOSE_ROOM_CODE || reqInfo.id == GET_ROOM_STATE_CODE || reqInfo.id == START_GAME_CODE);
}

RequestResult RoomAdminRequestHandler::handleRequest(const RequestInfo& reqInfo)
{
    int codeInt = static_cast<int>(static_cast<unsigned char>(reqInfo.buffer[0]));
    std::cout << "room admin handling code: " << codeInt << std::endl;
    switch (codeInt)
    {
    case GET_ROOM_STATE_CODE:
        return this->getRoomState(reqInfo);

    case CLOSE_ROOM_CODE:
        return this->closeRoom(reqInfo);

    case START_GAME_CODE:
        return this->startGame(reqInfo);

    default:
        throw std::runtime_error("Invalid code!");
    }
}

RequestResult RoomAdminRequestHandler::getRoomState(const RequestInfo& reqInfo)
{
    unsigned int status = this->m_roomManager.getRoomState((this->m_room.getMetadata()).id);

    // Build the response
    GetRoomStateResponse responseInfo;
    responseInfo.status = status;
    responseInfo.hasGameBegun = this->m_room.isActive();
    responseInfo.players = this->m_room.getAllUsers();
    responseInfo.questionsCount = this->m_room.getMetadata().numOfQuestionsInGame;
    responseInfo.answerTimeout = this->m_room.getMetadata().timePerQuestion;

    // Build the result and return it
    Buffer responseBuffer = JsonResponsePacketSerializer::serializeResponse(responseInfo);
    RequestResult result;
    result.response = responseBuffer;
    result.newHandler = nullptr;

    return result;
}

RequestResult RoomAdminRequestHandler::closeRoom(const RequestInfo& reqInfo)
{
    CloseRoomResponse response;    

    // Delete the current room
    this->m_roomManager.deleteRoom(this->m_room.getMetadata().id);    

    response.status = 1;

    // Return result
    RequestResult result;
    result.response = JsonResponsePacketSerializer::serializeResponse(response);
    result.newHandler = this->m_handleFactory.createMenuRequestHandler(this->m_user);

    return result;
}

RequestResult RoomAdminRequestHandler::startGame(const RequestInfo& reqInfo)
{
    StartGameResponse response;

    response.status = 1;

    // Return status 1
    RequestResult result;
    result.response = JsonResponsePacketSerializer::serializeResponse(response);
    result.newHandler = nullptr;

    return result;
}
