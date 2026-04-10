#pragma once

#include "IRequestHandler.h"
#include "LoginRequestHandler.h"
#include "Communicator.h"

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
	void run(int port);			
};

