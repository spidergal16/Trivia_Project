#include "Server.h"
#include "Helper.h"

#include <exception>

#include <thread>
#include <chrono>

void Server::run(int port)
{
	try
	{
		std::thread connectorThread(&Communicator::startHandleRequests, this, port);
		connectorThread.detach();
	}

	catch (const std::exception& e)
	{
		std::cout << e.what() << std::endl;
	}
}