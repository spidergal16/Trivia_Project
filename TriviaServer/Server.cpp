#include "Server.h"
#include "Helper.h"

#include <exception>

#include <thread>
#include <chrono>

Server::Server()
{

	// this server use TCP. that why SOCK_STREAM & IPPROTO_TCP
	// if the server use UDP we will use: SOCK_DGRAM & IPPROTO_UDP
	_serverSocket = socket(AF_INET,  SOCK_STREAM,  IPPROTO_TCP); 

	if (_serverSocket == INVALID_SOCKET)
		throw std::exception(__FUNCTION__ " - socket");
}

Server::~Server()
{
	try
	{
		// the only use of the destructor should be for freeing 
		// resources that was allocated in the constructor
		closesocket(_serverSocket);
	}
	catch (...) {}
}

void Server::serve(int port)
{
	
	struct sockaddr_in sa = { 0 };
	
	sa.sin_port = htons(port); // port that server will listen for
	sa.sin_family = AF_INET;   // must be AF_INET
	sa.sin_addr.s_addr = INADDR_ANY;    // when there are few ip's for the machine. We will use always "INADDR_ANY"

	// Connects between the socket and the configuration (port and etc..)
	if (bind(_serverSocket, (struct sockaddr*)&sa, sizeof(sa)) == SOCKET_ERROR)
		throw std::exception(__FUNCTION__ " - bind");
	
	// Start listening for incoming requests of clients
	if (listen(_serverSocket, SOMAXCONN) == SOCKET_ERROR)
		throw std::exception(__FUNCTION__ " - listen");
	std::cout << "Listening on port " << port << std::endl;

	while (true)
	{
		// the main thread is only accepting clients 
		// and add then to the list of handlers
		std::cout << "Waiting for client connection request" << std::endl;
		acceptClient();		
	}
}

void Server::mainThread(int port)
{
	std::thread connectorThread(&Server::serve, this, port);
	connectorThread.detach();

	while (true)
	{
		// Wait for a message from user
		std::unique_lock<std::mutex> messageLck(messageMutex);
		messageCond.wait(messageLck, [this]() {return !this->messageQueue.empty(); });
		messageStruct msgStruct = messageQueue.front();
		messageQueue.pop();

		// Login message
		if (msgStruct.typeCode == MT_CLIENT_LOG_IN)
		{
			connectedUsers.insert(msgStruct.srcUser);
			Helper::send_update_message_to_client(msgStruct.clientSocket, "", "", Server::usersToString(connectedUsers));			
			std::cout << "ADD " << msgStruct.srcUser << std::endl;
		}

		// Logout message
		else if (msgStruct.typeCode == MT_CLIENT_EXIT)
		{
			if (!msgStruct.srcUser.empty())
			{
				connectedUsers.erase(msgStruct.srcUser);
				std::cout << "REMOVE " << msgStruct.srcUser << std::endl;
			}
			
			else
			{
				std::cout << "Recieved EXIT message from client" << std::endl;
			}
		}

		// Client sent message
		else if(msgStruct.typeCode == MT_CLIENT_UPDATE && !msgStruct.message.empty())
		{
			std::string fileContent = "";
			std::string formatMsg = "&MAGSH_MESSAGE&&Author&" + msgStruct.srcUser + "&DATA&" + msgStruct.message + "\n";		

			std::ofstream converseFileWrite;
			converseFileWrite.open((msgStruct.fileName + ".txt"), std::ios::app);
			converseFileWrite << formatMsg;
			converseFileWrite.close();
			
			std::ifstream converseFileRead((msgStruct.fileName + ".txt"));
			fileContent = readFile(converseFileRead);
			converseFileRead.close();			

			Helper::send_update_message_to_client(msgStruct.clientSocket, fileContent, msgStruct.dstUser, Server::usersToString(connectedUsers));
		}

		// General update message
		else if (msgStruct.typeCode == MT_CLIENT_UPDATE)
		{
			std::ifstream converseFileRead((msgStruct.fileName + ".txt"));
			std::string fileContent = readFile(converseFileRead);
			converseFileRead.close();

			Helper::send_update_message_to_client(msgStruct.clientSocket, fileContent, msgStruct.dstUser, Server::usersToString(connectedUsers));
		}
	}
}

std::string Server::readFile(std::ifstream& file)
{	
	std::string entireFile = "";
	std::string line = "";

	while (std::getline(file, line))
	{
		entireFile += line;
		//entireFile.push_back('\n');
	}
	
	return entireFile;
}




void Server::acceptClient()
{

	// this accepts the client and create a specific socket from server to this client
	// the process will not continue until a client connects to the server
	SOCKET client_socket = accept(_serverSocket, NULL, NULL);
	if (client_socket == INVALID_SOCKET)
		throw std::exception(__FUNCTION__);

	std::cout << "Client accepted. Server and client can speak" << std::endl;
	// the function that handle the conversation with the client
	
	std::thread clientThread(&Server::clientHandler, this, client_socket);
	clientThread.detach();
}


void Server::clientHandler(SOCKET clientSocket)
{						
	std::string userName = "";

	try
	{
		// Get the first message from the user
		int typeCode = Helper::getMessageTypeCode(clientSocket);
		int intPart = Helper::getIntPartFromSocket(clientSocket, 2);
		userName = Helper::getStringPartFromSocket(clientSocket, intPart);

		// LOGIN the user
		if (typeCode == MT_CLIENT_LOG_IN)
		{
			// Create a struct of the message
			messageStruct msgStruct = messageStruct();
			msgStruct.typeCode = MT_CLIENT_LOG_IN;
			msgStruct.srcUser = userName;
			msgStruct.dstUser = "";
			msgStruct.fileName = "";
			msgStruct.message = "";
			msgStruct.clientSocket = clientSocket;

			messageQueue.push(msgStruct);
			messageCond.notify_one();

		}

		while (true)
		{
			// Get message from user
			std::this_thread::sleep_for(std::chrono::milliseconds(200));
			typeCode = Helper::getMessageTypeCode(clientSocket);
			intPart = Helper::getIntPartFromSocket(clientSocket, 2);			
			std::string secondUserName = Helper::getStringPartFromSocket(clientSocket, intPart);

			int secondIntPart = Helper::getIntPartFromSocket(clientSocket, 5);
			std::string message = Helper::getStringPartFromSocket(clientSocket, secondIntPart);
			
			// Check if user sent a message
			if (typeCode == MT_CLIENT_UPDATE)
			{
				std::set<std::string> conversationUsers;
				conversationUsers.insert(userName);
				conversationUsers.insert(secondUserName);

				std::string fileName = usersToString(conversationUsers);

				// Create a struct of the message
				messageStruct msgStruct = messageStruct();
				msgStruct.typeCode = MT_CLIENT_UPDATE;
				msgStruct.srcUser = userName;
				msgStruct.dstUser = secondUserName;
				msgStruct.fileName = fileName;
				msgStruct.message = message;
				msgStruct.clientSocket = clientSocket;

				// Add the message to the queue
				std::unique_lock<std::mutex> messagesLck(messageMutex);
				messageQueue.push(msgStruct);
				messageCond.notify_one();
				messagesLck.unlock();
			}
		}
	}

	catch (const std::exception& e)
	{				
		// Create a struct of the message
		messageStruct msgStruct = messageStruct();
		msgStruct.typeCode = MT_CLIENT_EXIT;		
		msgStruct.srcUser = userName;

		messageQueue.push(msgStruct);
		messageCond.notify_one();
	}
	
}

std::string Server::usersToString(const std::set<std::string>& users)
{
	std::string usersStr = "";

	for (std::string user : users)
	{
		if (usersStr.empty())
		{
			usersStr += user;
		}

		else
		{
			usersStr += '&' + user;
		}
	}

	return usersStr;
}

