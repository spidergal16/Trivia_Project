#pragma once

#include "IRequestHandler.h"
#include "RoomManager.h"
#include "Room.h"
#include "LoggedUser.h"
#include "GameRequestHandler.h"

class RequestHandlerFactory;

class RoomAdminRequestHandler : public IRequestHandler
{
private:
	Room& m_room;
	LoggedUser m_user;
	RoomManager& m_roomManager;
	RequestHandlerFactory& m_handleFactory;

	RequestResult closeRoom(const RequestInfo& reqInfo);
	RequestResult startGame(const RequestInfo& reqInfo);
	RequestResult getRoomState(const RequestInfo& reqInfo);

public:
	virtual ~RoomAdminRequestHandler() = default;

	RoomAdminRequestHandler(Room& room, LoggedUser user, RoomManager& manager, RequestHandlerFactory& factory);
	bool isRequestRelevant(const RequestInfo& reqInfo) const override;
	RequestResult handleRequest(const RequestInfo& reqInfo) override;
};