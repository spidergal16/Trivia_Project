#include "Communicator.h"

unsigned char currentId;

Communicator::Communicator(RequestHandlerFactory& factory) : m_handlerFactory(factory)
{
	// this server use TCP. that why SOCK_STREAM & IPPROTO_TCP
	// if the server use UDP we will use: SOCK_DGRAM & IPPROTO_UDP
	m_serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);		

	if (m_serverSocket == INVALID_SOCKET)
		throw std::runtime_error(__FUNCTION__ " - socket");
}

Communicator::~Communicator()
{
	try
	{
		// the only use of the destructor should be for freeing 
		// resources that was allocated in the constructor
		closesocket(m_serverSocket);
	}
	catch (...) {}
}

void Communicator::startHandleRequests()
{
	struct sockaddr_in sa = { 0 };

	sa.sin_port = htons(PORT); // port that server will listen for
	sa.sin_family = AF_INET;   // must be AF_INET
	sa.sin_addr.s_addr = INADDR_ANY;    // when there are few ip's for the machine. We will use always "INADDR_ANY"

	// Connects between the socket and the configuration (port and etc..)
	if (::bind(m_serverSocket, (struct sockaddr*)&sa, sizeof(sa)) == SOCKET_ERROR)
		throw std::runtime_error(__FUNCTION__ " - bind");

	// Start listening for incoming requests of clients
	if (listen(m_serverSocket, SOMAXCONN) == SOCKET_ERROR)
		throw std::runtime_error(__FUNCTION__ " - listen");
	std::cout << "Listening on port " << PORT << std::endl;

	while (true)
	{
		// the main thread is only accepting clients 
		// and add then to the list of handlers
		std::cout << "Waiting for client connection request" << std::endl;
		try
		{
			bindAndListen();
		}

		catch (const std::exception& e)
		{
			std::cerr << e.what() << std::endl;
		}
	}
}

void Communicator::bindAndListen()
{
	// this accepts the client and create a specific socket from server to this client
	// the process will not continue until a client connects to the server
	SOCKET client_socket = accept(m_serverSocket, NULL, NULL);
	if (client_socket == INVALID_SOCKET)
		throw std::runtime_error(__FUNCTION__);

	LoginRequestHandler* loginHandler = this->m_handlerFactory.createLoginRequestHandler();

	std::pair<SOCKET, LoginRequestHandler*> newClientHandler(client_socket, loginHandler);
	{
		std::lock_guard<std::mutex> mapLock(m_clientsMapMutex);
		m_clients.emplace(newClientHandler);
	}	

	std::cout << "Client accepted. Server and client can speak" << std::endl;
	// the function that handle the conversation with the client

	std::thread clientThread(&Communicator::handleNewClient, this, client_socket);
	clientThread.detach();
}

void Communicator::handleNewClient(SOCKET soc)
{
	try
	{		
		int code = 0;

		do
		{
			code = 0;
			std::unique_lock<std::mutex> mapLock(m_clientsMapMutex);
			mapLock.unlock();
			std::vector<unsigned char> message = Helper::getMessage(soc, &code);
			time_t receivalTime;
			time(&receivalTime);

			// Create the request's info
			RequestInfo reqInfo;
			reqInfo.buffer = message;
			reqInfo.receivalTime = receivalTime;
			currentId++; // Increment the id
			reqInfo.id = currentId;

			// Handle login requests
			if (code == LOGIN_CODE)
			{
				mapLock.lock();
				// Send the result to the user
				RequestResult result = (m_clients.at(soc))->handleRequest(reqInfo);
				mapLock.unlock();

				std::string responseStr((result.response).begin(), (result.response).end());

				Helper::sendData(soc, responseStr);
			}

			// Handle sign up requests
			else if (code == SIGNUP_CODE)
			{
				mapLock.lock();
				// Send the result to the user
				RequestResult result = (m_clients.at(soc))->handleRequest(reqInfo);
				mapLock.unlock();

				std::string responseStr((result.response).begin(), (result.response).end());

				Helper::sendData(soc, responseStr);
			}			
		} while (code != SIGNOUT_REQ);

		this->m_clients.erase(soc);		
	}
	
	catch (const std::exception& e)
	{
		std::cerr << "An error occured: " << e.what() << std::endl;
	}
}
