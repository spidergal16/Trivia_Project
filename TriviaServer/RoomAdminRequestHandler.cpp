#include "RoomAdminRequestHandler.h"
#include "RequestHandlerFactory.h"
#include <algorithm>

bool RoomAdminRequestHandler::isRequestRelevant(const RequestInfo& reqInfo) const
{
    return (reqInfo.id == CLOSE_ROOM_CODE || reqInfo.id == GET_ROOM_STATE_CODE || reqInfo.id == START_GAME_CODE);
}

RequestResult RoomAdminRequestHandler::closeRoom(const RequestInfo& reqInfo)
{
    CloseRoomResponse response;    

    // Delete the current room
    this->m_roomManager.deleteRoom(this->m_room.getMetadata().id);    

    response.status = 1;

    // Return result
    RequestResult result;
    result.response = JsonResponsePacketSerializer::serializeResponse(response);
    result.newHandler = this->m_handleFactory.createMenuRequestHandler(this->m_user);

    return result;
}

RequestResult RoomAdminRequestHandler::startGame(const RequestInfo& reqInfo)
{
    StartGameResponse response;

    response.status = 1;

    // Return status 1
    RequestResult result;
    result.response = JsonResponsePacketSerializer::serializeResponse(response);
    result.newHandler = nullptr;

    return result;
}
