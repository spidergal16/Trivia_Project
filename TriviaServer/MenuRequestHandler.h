#pragma once
#include "Structs.h"
#include "LoggedUser.h"
#include "IRequestHandler.h"
#include "JsonResponsePacketSerializer.h"
#include "JsonRequestPacketDeserializer.h"

#define SIGNOUT_REQ 120

class RequestHandlerFactory;

class MenuRequestHandler : public IRequestHandler
{
public:
    static unsigned int roomId;
	MenuRequestHandler(const LoggedUser& user, RequestHandlerFactory& handlerFactory);
	bool isRequestRelevant(const RequestInfo& info) const override;
    RequestResult handleRequest(const RequestInfo& info) override;

private:
    RequestResult logout(const RequestInfo& info);
    RequestResult getRooms(const RequestInfo& info);
    RequestResult getPlayersInRoom(const RequestInfo& info);
    RequestResult getPersonalStats(const RequestInfo& info);
    RequestResult getHighScore(const RequestInfo& info);
    RequestResult joinRoom(const RequestInfo& info);
    RequestResult createRoom(const RequestInfo& info);

	LoggedUser m_user;
	RequestHandlerFactory& m_handlerFactory;
};