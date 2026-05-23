#include "MenuRequestHandler.h"

MenuRequestHandler::MenuRequestHandler(LoggedUser user, RequestHandlerFactory& handlerFactory)
{
    this->m_user = user;
    this->m_handlerFactory = handlerFactory;
}

bool MenuRequestHandler::isRequestRelevant(RequestInfo& info)
{
	return (info.id >= SIGNOUT_REQ && info.id <= CREATE_ROOM_REQ);
}

IRequestHandler::RequestResult MenuRequestHandler::handleRequest(RequestInfo& info)
{
    switch (info.id)
    {
    case SIGNOUT_REQ:
        return signout(info);

    case GET_ROOMS_REQ:
        return getRooms(info);

    case GET_PLAYERS_IN_ROOM_REQ:
        return getPlayersInRoom(info);

    case GET_PERSONAL_STATS_REQ:
        return getPersonalStats(info);

    case GET_HIGHSCORE_REQ:
        return getHighScore(info);

    case JOIN_ROOM_REQ:
        return joinRoom(info);

    case CREATE_ROOM_REQ:
        return createRoom(info);

    default:
        return RequestResult{ std::vector<unsigned char>(), this };
    }
}

IRequestHandler::RequestResult MenuRequestHandler::signout(RequestInfo& reqInfo)
{
    JsonResponsePacketSerializer::LeaveRoomResponse response;
    response.status = 1;

    Buffer responseBuffer = JsonResponsePacketSerializer::serializeResponse(response);

    IRequestHandler::RequestResult reqResult;
    reqResult.response = responseBuffer;
    reqResult.newHandler = nullptr;

    return reqResult;
}

IRequestHandler::RequestResult MenuRequestHandler::getRooms(RequestInfo& info)
{
    std::vector<RoomData> rooms = this->m_handlerFactory.m_roomManager.getRooms();

    JsonResponsePacketSerializer::GetRoomsResponse response;
    response.rooms = rooms;
    response.status = 1;

    Buffer responseBuffer = JsonResponsePacketSerializer::serializeResponse(response);

    IRequestHandler::RequestResult reqResult;
    reqResult.response = responseBuffer;
    reqResult.newHandler = nullptr;

    return reqResult;
}

IRequestHandler::RequestResult MenuRequestHandler::getPlayersInRoom(RequestInfo& reqInfo)
{
    JsonRequestPacketDeserializer::GetPlayersInRoomRequest request = JsonRequestPacketDeserializer::deserializeLoginRequest(reqInfo.buffer);

	std::vector<std::string> room = this->m_handlerFactory.m_roomManager.getRoom(request.roomId).getAllUsers();

    JsonResponsePacketSerializer::GetPlayersInRoomResponse response;
	response.room = room;

    Buffer responseBuffer = JsonResponsePacketSerializer::serializeResponse(response);

    IRequestHandler::RequestResult reqResult;
    reqResult.response = responseBuffer;
    reqResult.newHandler = nullptr;

    return reqResult;
}

IRequestHandler::RequestResult MenuRequestHandler::getPersonalStats(RequestInfo& info)
{
    auto stats = nullptr;//get personal score from statistics manager
    JsonResponsePacketSerializer::getPersonalStatsResponse response;
    response.statistics = stats;
    response.status = 1;

    Buffer responseBuffer = JsonResponsePacketSerializer::serializeResponse(response);

    IRequestHandler::RequestResult reqResult;
    reqResult.response = responseBuffer;
    reqResult.newHandler = nullptr;

    return reqResult;
}

IRequestHandler::RequestResult MenuRequestHandler::getHighScore(RequestInfo& info)
{
	auto highScore = nullptr;//get high score from statistics manager
    JsonResponsePacketSerializer::getHighScoreResponse response;
    response.statistics = highScore;
    response.status = 1;

    Buffer responseBuffer = JsonResponsePacketSerializer::serializeResponse(response);

    IRequestHandler::RequestResult reqResult;
    reqResult.response = responseBuffer;
    reqResult.newHandler = nullptr;

    return reqResult;
}

IRequestHandler::RequestResult MenuRequestHandler::joinRoom(RequestInfo& info)
{
    JsonRequestPacketDeserializer::JoinRoomRequest request = JsonRequestPacketDeserializer::deserializeLoginRequest(reqInfo.buffer);

	this->m_handlerFactory.m_roomManager.getRoom(request.roomId).addUser(this->m_user);

    JsonResponsePacketSerializer::JoinRoomResponse response;
    response.status = 1;

    Buffer responseBuffer = JsonResponsePacketSerializer::serializeResponse(response);

    IRequestHandler::RequestResult reqResult;
    reqResult.response = responseBuffer;
    reqResult.newHandler = nullptr;

    return reqResult;
}

IRequestHandler::RequestResult MenuRequestHandler::createRoom(RequestInfo& info)
{
    JsonRequestPacketDeserializer::CreateRoomRequest request = JsonRequestPacketDeserializer::deserializeLoginRequest(reqInfo.buffer);

	unsigned int roomId = 0;//should get the next available room id from the database
    std::string roomName = request.roomName;
    unsigned int maxPlayers = request.maxUsers;
    unsigned int numOfQuestionsInGame = request.questionCount;
    unsigned int timePerQuestion = request.questionTimeout;
    unsigned int isActive = 0;

    RoomData roomData{roomId, roomName, maxPlayers, numOfQuestionsInGame, timePerQuestion, isActive};

	this->m_handlerFactory.m_roomManager.createRoom(this->m_user, RoomData);

    JsonResponsePacketSerializer::CreateRoomResponse response;
    response.status = 1;

    Buffer responseBuffer = JsonResponsePacketSerializer::serializeResponse(response);

    IRequestHandler::RequestResult reqResult;
    reqResult.response = responseBuffer;
    reqResult.newHandler = nullptr;

    return reqResult;
}