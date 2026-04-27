#pragma once

#include "IRequestHandler.h"
#include "LoginRequestHandler.h"
#include "Helper.h"
<<<<<<< HEAD
#include "RequestHandlerFactory.h"
=======
#include "JsonRequestPacketDeserializer.h"
#include "JsonResponsePacketSerializer.h"

>>>>>>> 50dc79f7c8d1f70b27b43d6a2d5093e41a4959f0

#include <WinSock2.h>
#include <Windows.h>

#include <map>
#include <iostream>
#include <thread>
#include <ctime>

#define PORT 8826

class Communicator
{
public:
	Communicator();
	~Communicator();
	void startHandleRequests();

private:
	SOCKET m_serverSocket;
	std::map<SOCKET, LoginRequestHandler*> m_clients;

	RequestHandlerFactory& m_handlerFactory;

	void bindAndListen();
	void handleNewClient(SOCKET soc);	
};