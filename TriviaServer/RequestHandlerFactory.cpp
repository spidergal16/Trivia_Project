#include "RoomAdminRequestHandler.h"
#include "RoomMemberRequestHandler.h"
#include "RequestHandlerFactory.h"
#include "GameRequestHandler.h"
#include "MenuRequestHandler.h"
#include "LoginRequestHandler.h"

RequestHandlerFactory::RequestHandlerFactory() : m_loginManager(LoginManager(nullptr)), m_database(nullptr), m_StatisticsManager(StatisticsManager(nullptr)), m_gameManager(GameManager(nullptr))
{
	
}

RequestHandlerFactory::RequestHandlerFactory(IDatabase* database) : m_loginManager(LoginManager(database)), m_StatisticsManager(StatisticsManager(database)), m_gameManager(GameManager(database))
{
    m_database = database;
}

LoginRequestHandler* RequestHandlerFactory::createLoginRequestHandler()
{
    LoginRequestHandler* loginHandler = new LoginRequestHandler(this->m_loginManager, *this);

    return loginHandler;
}

LoginManager& RequestHandlerFactory::getLoginManager()
{
    return m_loginManager;
}

MenuRequestHandler* RequestHandlerFactory::createMenuRequestHandler(LoggedUser user)
{
    return new MenuRequestHandler(user, *this);
}

StatisticsManager& RequestHandlerFactory::getStatisticsManager()
{
	return this->m_StatisticsManager;
}

RoomManager& RequestHandlerFactory::getRoomManager()
{
    return this->m_roomManager;
}

RoomAdminRequestHandler* RequestHandlerFactory::createRoomAdminRequestHandler(LoggedUser user, Room& room)
{
    return new RoomAdminRequestHandler(room, user, this->m_roomManager, *this);
}

RoomMemberRequestHandler* RequestHandlerFactory::createRoomMemberRequestHandler(LoggedUser user, Room& room)
{
    return new RoomMemberRequestHandler(room, user, this->m_roomManager, *this);
}

GameRequestHandler* RequestHandlerFactory::createGameRequestHandler(LoggedUser user, Room& room)
{
	return new GameRequestHandler(user, *this, room);
}

GameManager& RequestHandlerFactory::getGameManager()
{
    return this->m_gameManager;
}
