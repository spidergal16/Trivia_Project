#include "Helper.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <sstream>

using std::string;

// recieves the type code of the message from socket (3 bytes)
// and returns the code. if no message found in the socket returns 0 (which means the client disconnected)
int Helper::getMessageTypeCode(SOCKET sc)
{
	char* s = getPartFromSocket(sc, 3);
	std::string msg(s);

	if (msg == "")
		return 0;

	int res = std::atoi(s);
	delete[] s;
	return  res;
}

// recieve data from socket according byteSize
// returns the data as int
int Helper::getIntPartFromSocket(SOCKET sc, int bytesNum)
{
	char* s = getPartFromSocket(sc, bytesNum, 0);
	int result = atoi(s);

	delete[] s;

	return result;
}

// recieve data from socket according byteSize
// returns the data as string
string Helper::getStringPartFromSocket(SOCKET sc, int bytesNum)
{
	char* s = getPartFromSocket(sc, bytesNum, 0);
	string res(s);

	delete[] s;

	return res;
}

// return string after padding zeros if necessary
string Helper::getPaddedNumber(int num, int digits)
{
	std::ostringstream ostr;
	ostr << std::setw(digits) << std::setfill('0') << num;
	return ostr.str();

}

std::vector<unsigned char> Helper::getMessage(SOCKET sc, int* codeInput)
{	
	int i = 0;

	char* codeChar = getPartFromSocket(sc, 1);
	int codeInt = static_cast<int>(static_cast<unsigned char>(codeChar[0]));

	delete[] codeChar;

	std::cout << "checking code: " << codeInt << std::endl;
	if ((codeInt < LOGIN_CODE || codeInt > SUBMIT_WRONG_ANSWER_CODE) && (codeInt != ERROR_CODE))
	{
		std::cout << codeInt << std::endl;
		throw std::runtime_error("Invalid Code!");
	}

	*codeInput = codeInt;
	char* lengthChar = getPartFromSocket(sc, 4);

	int length = (static_cast<int>(static_cast<unsigned char>(lengthChar[0])) << 24) |
		(static_cast<int>(static_cast<unsigned char>(lengthChar[1])) << 16) |
		(static_cast<int>(static_cast<unsigned char>(lengthChar[2])) << 8) |
		(static_cast<int>(static_cast<unsigned char>(lengthChar[3])));

	delete[] lengthChar;

	char* messageDataChar = getPartFromSocket(sc, length);

	std::vector<unsigned char> messageVector;	

	messageVector.push_back(static_cast<unsigned char>(codeInt));

	messageVector.push_back(static_cast<unsigned char>((length >> 24) & 0xFF));
	messageVector.push_back(static_cast<unsigned char>((length >> 16) & 0xFF));
	messageVector.push_back(static_cast<unsigned char>((length >> 8) & 0xFF));
	messageVector.push_back(static_cast<unsigned char>(length & 0xFF));

	for (i = 0; i < length; i++)
	{
		messageVector.push_back(messageDataChar[i]);
	}

	std::cout << "0" << std::endl;
	std::cout << "length = " << length << std::endl;

	if (messageDataChar != nullptr)
	{
		delete[] messageDataChar;
	}
	
	std::cout << "0.1" << std::endl;

	return messageVector;
}

void Helper::waitForInput()
{
	std::string userInput = "";

	while (userInput != "EXIT")
	{
		std::cin >> userInput;
	}

	exit(0);
}

// recieve data from socket according byteSize
// this is private function
char* Helper::getPartFromSocket(SOCKET sc, int bytesNum)
{
	return getPartFromSocket(sc, bytesNum, 0);
}

char* Helper::getPartFromSocket(SOCKET sc, int bytesNum, int flags)
{
	if (bytesNum == 0)
	{
		char* empty = new char[1];
		empty[0] = '\0';
		return empty;
	}

	char* data = new char[bytesNum + 1];

	int totalReceived = 0;

	while (totalReceived < bytesNum)
	{
		int res = recv(
			sc,
			data + totalReceived,
			bytesNum - totalReceived,
			flags
		);

		if (res == SOCKET_ERROR)
		{
			delete[] data;

			std::string s = "Error while receiving from socket: ";
			s += std::to_string(sc);

			throw std::runtime_error(s.c_str());
		}
		else if (res == 0)
		{
			delete[] data;
			throw std::runtime_error("Client disconnected from the server.");
		}

		totalReceived += res;
	}

	data[bytesNum] = '\0';

	return data;
}

// send data to socket
// this is private function
void Helper::sendData(SOCKET sc, std::string message)
{
	const char* data = message.c_str();

	if (send(sc, data, message.size(), 0) == INVALID_SOCKET)
	{
		throw std::exception("Error while sending message to client");
	}
}