#pragma once

#include "IRequestHandler.h"
#include "LoginRequestHandler.h"
#include "Helper.h"
#include "RequestHandlerFactory.h"
#include "JsonRequestPacketDeserializer.h"
#include "JsonResponsePacketSerializer.h"

#include <WinSock2.h>
#include <Windows.h>

#include <map>
#include <iostream>
#include <thread>
#include <ctime>
#include "Structs.h"

class Communicator
{
public:
	Communicator(RequestHandlerFactory factory);
	~Communicator();
	void startHandleRequests();

private:
	SOCKET m_serverSocket;
	std::map<SOCKET, LoginRequestHandler*> m_clients;

	RequestHandlerFactory& m_handlerFactory;

	void bindAndListen();
	void handleNewClient(SOCKET soc);	
};