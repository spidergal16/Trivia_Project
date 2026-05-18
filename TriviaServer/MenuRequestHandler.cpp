#include "MenuRequestHandler.h"
#include "RequestHandlerFactory.h"
#include <iostream>

MenuRequestHandler::MenuRequestHandler(const LoggedUser& user, RequestHandlerFactory& handlerFactory) : m_user(user), m_handlerFactory(handlerFactory)
{        
}

bool MenuRequestHandler::isRequestRelevant(const RequestInfo& info) const
{
	return (info.id >= SIGNOUT_REQ && info.id <= CREATE_ROOM_CODE);
}

RequestResult MenuRequestHandler::handleRequest(const RequestInfo& info)
{
    int codeInt = static_cast<int>(static_cast<unsigned char>(info.buffer[0]));

    std::cout << "code" << codeInt << std::endl;

    switch (codeInt)
    {
    case SIGNOUT_REQ:
        return signout(info);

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
        return RequestResult{ std::vector<unsigned char>(), nullptr };
    }
}

RequestResult MenuRequestHandler::signout(const RequestInfo& reqInfo)
{
    LeaveRoomResponse response;
    response.status = 1;

    Buffer responseBuffer = JsonResponsePacketSerializer::serializeResponse(response);

    RequestResult reqResult;
    reqResult.response = responseBuffer;
    reqResult.newHandler = nullptr;

    return reqResult;
}

RequestResult MenuRequestHandler::getRooms(const RequestInfo& info)
{
    std::vector<RoomData> rooms = this->m_handlerFactory.getRoomManager().getRoomsData();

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
    vector<std::string> stats;//get personal score from statistics manager
    getPersonalStatsResponse response;
    response.statistics = stats;
    response.status = 1;

    Buffer responseBuffer = JsonResponsePacketSerializer::serializeResponse(response);

    RequestResult reqResult;
    reqResult.response = responseBuffer;
    reqResult.newHandler = nullptr;

    return reqResult;
}

RequestResult MenuRequestHandler::getHighScore(const RequestInfo& info)
{
	vector<std::string> highScore;//get high score from statistics manager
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

	this->m_handlerFactory.getRoomManager().getRoom(request.roomId).addUser(this->m_user);

    JoinRoomResponse response;
    response.status = 1;

    Buffer responseBuffer = JsonResponsePacketSerializer::serializeResponse(response);

    RequestResult reqResult;
    reqResult.response = responseBuffer;
    reqResult.newHandler = nullptr;

    return reqResult;
}

RequestResult MenuRequestHandler::createRoom(const RequestInfo& info)
{
    CreateRoomRequest request = JsonRequestPacketDeserializer::deserializeCreateRoomRequest(info.buffer);

	unsigned int roomId = 0;//should get the next available room id from the database
    std::string roomName = request.roomName;
    unsigned int maxPlayers = request.maxUsers;
    unsigned int numOfQuestionsInGame = request.questionCount;
    unsigned int timePerQuestion = request.questionTimeout;
    unsigned int isActive = 0;

    std::cout << "1" << std::endl;

    RoomData roomData{roomId, roomName, maxPlayers, numOfQuestionsInGame, timePerQuestion, isActive};

	this->m_handlerFactory.getRoomManager().createRoom(this->m_user, roomData);

    CreateRoomResponse response;
    response.status = 1;

    Buffer responseBuffer = JsonResponsePacketSerializer::serializeResponse(response);

    RequestResult reqResult;
    reqResult.response = responseBuffer;
    reqResult.newHandler = nullptr;

    return reqResult;
}