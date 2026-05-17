#pragma once

#include "IRequestHandler.h"
#include "RoomManager.h"
#include "Room.h"

class RequestHandlerFactory;

class RoomMemberRequestHandler : public IRequestHandler
{
private:
	Room m_room;
	LoggedUser m_user;
	RoomManager& m_roomManager;
	RequestHandlerFactory& m_handleFactory;

	RequestResult leaveRoom(const RequestInfo& reqInfo);
	RequestResult getRoomState(const RequestInfo& reqInfo);

public:
	virtual ~RoomMemberRequestHandler() = default;
	RoomMemberRequestHandler(const Room& room, const LoggedUser& user, RoomManager& manager, RequestHandlerFactory& factory);

	bool isRequestRelevant(const RequestInfo& reqInfo) const override;
	RequestResult handleRequest(const RequestInfo& reqInfo) override;
};