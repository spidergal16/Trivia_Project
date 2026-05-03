#include "MenuRequestHandler.h"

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
    
}

IRequestHandler::RequestResult MenuRequestHandler::getRooms(RequestInfo& info)
{
    std::vector<RoomData> rooms = this->m_handlerFactory.RoomManager.getRooms();

    JsonResponsePacketSerializer::GetRoomsResponse response;
    response.rooms = rooms;
    response.status = 1;

    Buffer responseBuffer = JsonResponsePacketSerializer::serializeResponse(response);

    IRequestHandler::RequestResult reqResult;
    reqResult.response = responseBuffer;
    reqResult.newHandler = nullptr;

    return reqResult;
}

IRequestHandler::RequestResult MenuRequestHandler::getPlayersInRoom(RequestInfo& info)
{
    return RequestResult{ std::vector<unsigned char>(), this };
}

IRequestHandler::RequestResult MenuRequestHandler::getPersonalStats(RequestInfo& info)
{
    return RequestResult{ std::vector<unsigned char>(), this };
}

IRequestHandler::RequestResult MenuRequestHandler::getHighScore(RequestInfo& info)
{
    return RequestResult{ std::vector<unsigned char>(), this };
}

IRequestHandler::RequestResult MenuRequestHandler::joinRoom(RequestInfo& info)
{
    return RequestResult{ std::vector<unsigned char>(), this };
}

IRequestHandler::RequestResult MenuRequestHandler::createRoom(RequestInfo& info)
{
    return RequestResult{ std::vector<unsigned char>(), this };
}