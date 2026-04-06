#pragma once

#include <WinSock2.h>
#include <Windows.h>

#include <iostream>
#include <fstream>

#include <string>
#include <set>
#include <queue>

#include <mutex>
#include <condition_variable>

typedef struct
{
	int typeCode;
	std::string srcUser;
	std::string dstUser;
	std::string fileName;
	std::string message;
	SOCKET clientSocket;
} messageStruct;

class Server
{
public:
	Server();
	~Server();	
	void mainThread(int port);		

private:
	// Fields	
	std::condition_variable messageCond;
	std::mutex messageMutex;
	std::queue<messageStruct> messageQueue;
	std::set<std::string> connectedUsers;	

	void serve(int port);
	void acceptClient();
	void clientHandler(SOCKET clientSocket);
	static std::string usersToString(const std::set<std::string>& users); // Converts a set of users to string with correct formatting
	static std::string readFile(std::ifstream& file);

	SOCKET _serverSocket;
};

