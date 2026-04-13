#pragma comment (lib, "ws2_32.lib")

#include "WSAInitializer.h"
#include "Server.h"
#include "Helper.h"
#include <iostream>
#include <exception>

int main()
{
	std::cout << sizeof(int) << std::endl;
	try
	{
		WSAInitializer wsaInit;
		Server myServer;

		std::thread serverThread(&Server::mainThread, &myServer, 8826);
		serverThread.detach();

		std::thread exitThread(&Helper::waitForInput);
		exitThread.join();
	}
	catch (std::exception& e)
	{
		std::cout << "Error occured: " << e.what() << std::endl;
	}
	system("PAUSE");
	return 0;
}