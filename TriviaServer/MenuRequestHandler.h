#pragma once
#include "Structs.h"
#include "RequestHandlerFactory.h"
#include "LoggedUser.h"
#include "IRequestHandler.h"
#include "JsonResponsePacketSerializer.h"
#include "JsonRequestPacketDeserializer.h"

#define SIGNOUT_REQ 120
#define GET_ROOMS_REQ 121
#define GET_PLAYERS_IN_ROOM_REQ 122
#define GET_PERSONAL_STATS_REQ 123
#define GET_HIGHSCORE_REQ 124
#define JOIN_ROOM_REQ 125
#define CREATE_ROOM_REQ 126

class MenuRequestHandler : public IRequestHandler
{
public:
	MenuRequestHandler(const LoggedUser& user, RequestHandlerFactory& handlerFactory);
	bool isRequestRelevant(const RequestInfo& info);
    RequestResult handleRequest(RequestInfo& info);

private:
    RequestResult signout(RequestInfo& info);
    RequestResult getRooms(RequestInfo& info);
    RequestResult getPlayersInRoom(RequestInfo& info);
    RequestResult getPersonalStats(RequestInfo& info);
    RequestResult getHighScore(RequestInfo& info);
    RequestResult joinRoom(RequestInfo& info);
    RequestResult createRoom(RequestInfo& info);

	LoggedUser m_user;
	RequestHandlerFactory& m_handlerFactory;
};