#pragma once

#include "IRequestHandler.h"
#include "LoginRequestHandler.h"

#include <WinSock2.h>
#include <Windows.h>

#include <iostream>
#include <fstream>

#include <string>
#include <map>

#include <mutex>
#include <condition_variable>

class Server
{
public:
	Server();
	~Server();	
	void mainThread(int port);		

private:
	// Fields	
	std::map<SOCKET, IRequestHandler> m_connectedUsers;

	void serve(int port);
	void acceptClient();
	void clientHandler(SOCKET clientSocket);	

	SOCKET _serverSocket;
};

