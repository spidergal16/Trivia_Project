#include "MenuRequestHandler.h"
#include "RequestHandlerFactory.h"
#include "LoginRequestHandler.h"
#include "RoomAdminRequestHandler.h"
#include "RoomMemberRequestHandler.h"
#include <iostream>

unsigned int MenuRequestHandler::roomId = 0;

MenuRequestHandler::MenuRequestHandler(const LoggedUser& user, RequestHandlerFactory& handlerFactory) : m_user(user), m_handlerFactory(handlerFactory)
{        
}

bool MenuRequestHandler::isRequestRelevant(const RequestInfo& info) const
{
	return (info.id >= LOGOUT_CODE && info.id <= CREATE_ROOM_CODE);
}

RequestResult MenuRequestHandler::handleRequest(const RequestInfo& info)
{
    int codeInt = static_cast<int>(static_cast<unsigned char>(info.buffer[0]));
    std::cout << "handling menu request with code: " << codeInt << std::endl;
    switch (codeInt)
    {
        case LOGOUT_CODE:
            return logout(info);

        case GET_ROOMS_CODE:
            return getRooms(info);

        case GET_PLAYERS_IN_ROOM_CODE:
            return getPlayersInRoom(info);

        case GET_PERSONAL_STATS_CODE:
            return getPersonalStats(info);

        case GET_HIGH_SCORE_CODE:
            return getHighScore(info);

        case JOIN_ROOM_CODE:
            return joinRoom(info);

        case CREATE_ROOM_CODE:
            return createRoom(info);

        default:
        {
            std::cout << "invalid code: " << info.id << std::endl;
            std::vector<unsigned char> errorPacket = { 99, 0 , 0 ,0, 0 };
            return RequestResult{ errorPacket, nullptr };
        }
    }
}

RequestResult MenuRequestHandler::logout(const RequestInfo& reqInfo)
{
    LogoutResponse response;
    response.status = 1;

    Buffer responseBuffer = JsonResponsePacketSerializer::serializeResponse(response);

    RequestResult reqResult;
    reqResult.response = responseBuffer;
    reqResult.newHandler = m_handlerFactory.createLoginRequestHandler();

    return reqResult;
}

RequestResult MenuRequestHandler::getRooms(const RequestInfo& info)
{
    std::vector<RoomData> rooms = this->m_handlerFactory.getRoomManager().getRoomsData();

    std::cout << "num of rooms: " << rooms.size() << std::endl;

    GetRoomsResponse response;
    response.rooms = rooms;
    response.status = 1;

    Buffer responseBuffer = JsonResponsePacketSerializer::serializeResponse(response);

    RequestResult reqResult;
    reqResult.response = responseBuffer;
    reqResult.newHandler = nullptr;

    return reqResult;
}

RequestResult MenuRequestHandler::getPlayersInRoom(const RequestInfo& reqInfo)
{
    GetPlayersInRoomRequest request = JsonRequestPacketDeserializer::deserializeGetPlayersRequest(reqInfo.buffer);

	std::vector<std::string> room = this->m_handlerFactory.getRoomManager().getRoom(request.roomId).getAllUsers();

    GetPlayersInRoomResponse response;
	response.room = room;

    Buffer responseBuffer = JsonResponsePacketSerializer::serializeResponse(response);

    RequestResult reqResult;
    reqResult.response = responseBuffer;
    reqResult.newHandler = nullptr;

    return reqResult;
}

RequestResult MenuRequestHandler::getPersonalStats(const RequestInfo& info)
{
	std::cout << "3.1" << std::endl;
    vector<std::string> stats = m_handlerFactory.getStatisticsManager().getUserStatistics(m_user.getUsername());//get personal score from statistics manager
    std::cout << "3.2" << std::endl;
    getPersonalStatsResponse response;
    response.statistics = stats;
    response.status = 1;

    std::cout << "build getPersonalStatsResponse" << std::endl;

    Buffer responseBuffer = JsonResponsePacketSerializer::serializeResponse(response);

    RequestResult reqResult;
    reqResult.response = responseBuffer;
    reqResult.newHandler = nullptr;

	std::cout << "built getPersonalStatsResponse" << std::endl;

    return reqResult;
}

RequestResult MenuRequestHandler::getHighScore(const RequestInfo& info)
{
    vector<std::string> highScore = this->m_handlerFactory.getStatisticsManager().getHighScore();
    getHighScoreResponse response;
    response.statistics = highScore;
    response.status = 1;

    Buffer responseBuffer = JsonResponsePacketSerializer::serializeResponse(response);

    RequestResult reqResult;
    reqResult.response = responseBuffer;
    reqResult.newHandler = nullptr;

    return reqResult;
}

RequestResult MenuRequestHandler::joinRoom(const RequestInfo& info)
{
    JoinRoomRequest request = JsonRequestPacketDeserializer::deserializeJoinRoomRequest(info.buffer);

	Room& room = this->m_handlerFactory.getRoomManager().getRoom(request.roomId);
	bool success = room.addUser(this->m_user);

    JoinRoomResponse response;
    response.status = 1;

    if(!success)
    {
        response.status = 0;
	}

    Buffer responseBuffer = JsonResponsePacketSerializer::serializeResponse(response);

    RequestResult reqResult;
    reqResult.response = responseBuffer;
    reqResult.newHandler = m_handlerFactory.createRoomMemberRequestHandler(this->m_user, room);

    if(!success)
    {
        reqResult.newHandler = nullptr;
	}

    return reqResult;
}

RequestResult MenuRequestHandler::createRoom(const RequestInfo& info)
{
	std::cout << "Creating room..." << std::endl;
    CreateRoomRequest request = JsonRequestPacketDeserializer::deserializeCreateRoomRequest(info.buffer);

    roomId++;
    std::string roomName = request.roomName;
    unsigned int maxPlayers = request.maxUsers;
    unsigned int numOfQuestionsInGame = request.questionCount;
    unsigned int timePerQuestion = request.questionTimeout;
    unsigned int isActive = 1;
	bool hasGameBegun = false;

    RoomData roomData{roomId, roomName, maxPlayers, numOfQuestionsInGame, timePerQuestion, isActive, hasGameBegun};

	this->m_handlerFactory.getRoomManager().createRoom(this->m_user, roomData);
    Room& room = this->m_handlerFactory.getRoomManager().getRoom(roomId);

    std::cout << "room addr: " << &room << std::endl;
    std::cout << "question count - 0: " << room.getMetadata().numOfQuestionsInGame << std::endl;

    CreateRoomResponse response;
    response.status = 1;
    response.roomId = roomId;

    Buffer responseBuffer = JsonResponsePacketSerializer::serializeResponse(response);

    RequestResult reqResult;
    reqResult.response = responseBuffer;
    reqResult.newHandler = m_handlerFactory.createRoomAdminRequestHandler(m_user, room);

    return reqResult;
}