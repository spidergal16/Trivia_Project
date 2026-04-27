#pragma once

#include "IRequestHandler.h"
#include "LoginRequestHandler.h"
#include "Helper.h"
#include "RequestHandlerFactory.h"

#include <WinSock2.h>
#include <Windows.h>

#include <map>
#include <iostream>
#include <thread>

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