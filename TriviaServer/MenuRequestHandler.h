#pragma once
#include "Structs.h"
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

class RequestHandlerFactory;

class MenuRequestHandler : public IRequestHandler
{
public:
	MenuRequestHandler(const LoggedUser& user, RequestHandlerFactory& handlerFactory);
	bool isRequestRelevant(const RequestInfo& info) const override;
    RequestResult handleRequest(const RequestInfo& info) override;

private:
    RequestResult signout(const RequestInfo& info);
    RequestResult getRooms(const RequestInfo& info);
    RequestResult getPlayersInRoom(const RequestInfo& info);
    RequestResult getPersonalStats(const RequestInfo& info);
    RequestResult getHighScore(const RequestInfo& info);
    RequestResult joinRoom(const RequestInfo& info);
    RequestResult createRoom(const RequestInfo& info);

	LoggedUser m_user;
	RequestHandlerFactory& m_handlerFactory;
};