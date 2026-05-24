#pragma once
#include <string>

using namespace std;

class LoggedUser
{
public:
	LoggedUser(string username);
	string getUsername() const;
	bool operator==(const LoggedUser& otherUser) const;

private:
	string m_username;
};