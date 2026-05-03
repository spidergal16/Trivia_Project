#pragma once
#include "RequestHandlerFactory.h"
#include "LoggedUser.h"
#include "IRequestHandler.h"
#include "JsonResponsePacketSerializer.h"
#include "JsonRequestPacketDeserializer.h"

#define SIGNOUT_REQ 110
#define GET_ROOMS_REQ 111
#define GET_PLAYERS_IN_ROOM_REQ 112
#define GET_PERSONAL_STATS_REQ 113
#define GET_HIGHSCORE_REQ 114
#define JOIN_ROOM_REQ 115
#define CREATE_ROOM_REQ 116

class MenuRequestHandler : public IRequestHandler
{
public:
	MenuRequestHandler(LoggedUser user, RequestHandlerFactory& handlerFactory);
	bool isRequestRelevant(RequestInfo& info);
    IRequestHandler::RequestResult handleRequest(RequestInfo& info);

private:
    IRequestHandler::RequestResult signout(RequestInfo& info);
    IRequestHandler::RequestResult getRooms(RequestInfo& info);
    IRequestHandler::RequestResult getPlayersInRoom(RequestInfo& info);
    IRequestHandler::RequestResult getPersonalStats(RequestInfo& info);
    IRequestHandler::RequestResult getHighScore(RequestInfo& info);
    IRequestHandler::RequestResult joinRoom(RequestInfo& info);
    IRequestHandler::RequestResult createRoom(RequestInfo& info);

	LoggedUser m_user;
	RequestHandlerFactory& m_handlerFactory;
};