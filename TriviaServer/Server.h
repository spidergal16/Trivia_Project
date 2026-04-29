#pragma once

#include "IRequestHandler.h"
#include "LoginRequestHandler.h"
#include "Communicator.h"
#include "RequestHandlerFactory.h"

#include <WinSock2.h>
#include <Windows.h>

#include <iostream>
#include <fstream>

#include <string>
#include <map>

class Server
{
public:	
	Server();
	~Server();
	void run(int port);			

private:
	IDatabase* m_database;
	RequestHandlerFactory m_handlerFactory;
};

