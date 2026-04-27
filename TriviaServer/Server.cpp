#include "Server.h"
#include "Helper.h"

#include <exception>

#include <thread>

Server::Server()
{
	RequestHandlerFactory
}

void Server::run(int port)
{
	try
	{		
		Communicator communicator;

		communicator.startHandleRequests();
	}

	catch (const std::exception& e)
	{
		std::cout << e.what() << std::endl;
	}
}