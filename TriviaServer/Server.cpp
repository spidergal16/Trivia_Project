#include "Server.h"
#include "Helper.h"
#include "SqliteDatabase.h"

#include <exception>

#include <thread>

Server::Server()
{
	m_database = new SqliteDatabase();
	m_database->open();
	this->m_handlerFactory = RequestHandlerFactory(this->m_database);
}

Server::~Server()
{
	m_database->close();

	delete m_database;
}

void Server::run(int port)
{
	try
	{		
		Communicator communicator(this->m_handlerFactory);

		communicator.startHandleRequests();
	}

	catch (const std::exception& e)
	{
		std::cout << e.what() << std::endl;
	}
}