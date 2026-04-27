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
	delete s;
	return  res;
}

// recieve data from socket according byteSize
// returns the data as int
int Helper::getIntPartFromSocket(SOCKET sc, int bytesNum)
{
	char* s = getPartFromSocket(sc, bytesNum, 0);
	return atoi(s);
}

// recieve data from socket according byteSize
// returns the data as string
string Helper::getStringPartFromSocket(SOCKET sc, int bytesNum)
{
	char* s = getPartFromSocket(sc, bytesNum, 0);
	string res(s);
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
	string code(getPartFromSocket(sc, 1));
	int codeInt = static_cast<int>(static_cast<unsigned char>(code[0]));

	if (codeInt != LOGIN_CODE && codeInt != SIGNUP_CODE && codeInt != LOGOUT_CODE)
	{
		throw std::runtime_error("Invalid Code!");
	}

	*codeInput = codeInt;

	string lengthStr(getPartFromSocket(sc, 4));

	int length = (static_cast<int>(static_cast<unsigned char>(lengthStr[0])) << 24) |
		(static_cast<int>(static_cast<unsigned char>(lengthStr[1])) << 16) |
		(static_cast<int>(static_cast<unsigned char>(lengthStr[2])) << 8) |
		(static_cast<int>(static_cast<unsigned char>(lengthStr[3])));

	string messageData(getPartFromSocket(sc, length));

	string messageStr = code + lengthStr + messageData;

	std::vector<unsigned char> messageVector(messageStr.begin(), messageStr.end());
	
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
		return (char*)"";
	}

	char* data = new char[bytesNum + 1];
	int res = recv(sc, data, bytesNum, flags);

	if (res == INVALID_SOCKET)
	{
		std::string s = "Error while recieving from socket: ";
		s += std::to_string(sc);
		throw std::runtime_error(s.c_str());
	}

	data[bytesNum] = 0;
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