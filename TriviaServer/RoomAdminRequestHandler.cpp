#include "RoomAdminRequestHandler.h"
#include "RequestHandlerFactory.h"
#include "MenuRequestHandler.h"
#include <algorithm>
#include <iostream>

RoomAdminRequestHandler::RoomAdminRequestHandler(Room& room, LoggedUser user, RoomManager& manager, RequestHandlerFactory& factory) : m_roomManager(manager), m_handleFactory(factory), m_user(user), m_room(room)
{
}

bool RoomAdminRequestHandler::isRequestRelevant(const RequestInfo& reqInfo) const
{
    return (reqInfo.id == CLOSE_ROOM_REQUEST || reqInfo.id == GET_ROOM_STATE_REQUEST || reqInfo.id == START_GAME_REQUEST);
}

RequestResult RoomAdminRequestHandler::handleRequest(const RequestInfo& reqInfo)
{
    int codeInt = static_cast<int>(static_cast<unsigned char>(reqInfo.buffer[0]));
    std::cout << "room admin handling code: " << codeInt << std::endl;
    switch (codeInt)
    {
    case GET_ROOM_STATE_REQUEST:
        return this->getRoomState(reqInfo);

    case CLOSE_ROOM_REQUEST:
        return this->closeRoom(reqInfo);

    case START_GAME_REQUEST:
        return this->startGame(reqInfo);

    default:
        std::cout << "invalid code: " << reqInfo.id << std::endl;
        std::vector<unsigned char> errorPacket = { 99, 0 , 0 ,0, 0 };
        return RequestResult{ errorPacket, nullptr };
    }
}

RequestResult RoomAdminRequestHandler::getRoomState(const RequestInfo& reqInfo)
{
    std::cout << "a" << std::endl;
    RoomData& roomData = this->m_room.getMetadata();
    std::cout << "b" << std::endl;
    unsigned int status = this->m_roomManager.getRoomState(roomData.id);
    std::cout << "c" << std::endl;

    // Build the response
    GetRoomStateResponse responseInfo;
    responseInfo.status = status;
    responseInfo.hasGameBegun = !this->m_room.isActive();
    responseInfo.players = this->m_room.getAllUsers();
    responseInfo.questionsCount = roomData.numOfQuestionsInGame;
    std::cout << "room addr: " << &(this->m_room) << std::endl;
    std::cout << "question count: " << responseInfo.questionsCount << std::endl;
    responseInfo.answerTimeout = roomData.timePerQuestion;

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
    m_handleFactory.getGameManager().createGame(m_room);

	m_room.getMetadata().hasGameBegun = true;

    StartGameResponse response;
    response.status = 1;

    // Return status 1
    RequestResult result;
    result.response = JsonResponsePacketSerializer::serializeResponse(response);
    result.newHandler = this->m_handleFactory.createGameRequestHandler(m_user, m_room);

    if (this->m_room.getLoggedUsersVector().size() == 1)
    {
        this->m_roomManager.deleteRoom(this->m_room.getMetadata().id);
    }

    return result;
}
