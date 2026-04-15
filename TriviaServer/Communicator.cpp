#include "Communicator.h"

Communicator::Communicator()
{
	// this server use TCP. that why SOCK_STREAM & IPPROTO_TCP
	// if the server use UDP we will use: SOCK_DGRAM & IPPROTO_UDP
	m_serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

	if (m_serverSocket == INVALID_SOCKET)
		throw std::exception(__FUNCTION__ " - socket");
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
	if (bind(m_serverSocket, (struct sockaddr*)&sa, sizeof(sa)) == SOCKET_ERROR)
		throw std::exception(__FUNCTION__ " - bind");

	// Start listening for incoming requests of clients
	if (listen(m_serverSocket, SOMAXCONN) == SOCKET_ERROR)
		throw std::exception(__FUNCTION__ " - listen");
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
		throw std::exception(__FUNCTION__);

	LoginRequestHandler loginHandler;

	std::pair<SOCKET, LoginRequestHandler> newClient(client_socket, loginHandler);
	m_clients.emplace(newClient);

	std::cout << "Client accepted. Server and client can speak" << std::endl;
	// the function that handle the conversation with the client

	std::thread clientThread(&Communicator::handleNewClient, this, client_socket);
	clientThread.detach();
}

void Communicator::handleNewClient(SOCKET soc)
{
	int code = 0;
	std::vector<unsigned char> message = Helper::getMessage(soc, &code);

	// Handle login requests
	if (code == LOGIN_CODE)
	{
		JsonRequestPacketDeserializer::LoginRequest loginInfo = JsonRequestPacketDeserializer::deserializeLoginRequest(message);

		LoginResponse response;
		response.status = 1;

		std::vector<unsigned char> responseBuffer = JsonResponsePacketSerializer::serializeResponse(response);
		std::string responseStr(responseBuffer.begin(), responseBuffer.end());

		Helper::sendData(soc, responseStr);
	}

	// Handle sign up requests
	else if (code == SIGNUP_CODE)
	{
		JsonRequestPacketDeserializer::SignUpRequest signUpInfo = JsonRequestPacketDeserializer::deserializeSignUpRequest(message);

		SignupResponse response;
		response.status = 1;

		std::vector<unsigned char> responseBuffer = JsonResponsePacketSerializer::serializeResponse(response);
		std::string responseStr(responseBuffer.begin(), responseBuffer.end());

		Helper::sendData(soc, responseStr);
	}
	
}
