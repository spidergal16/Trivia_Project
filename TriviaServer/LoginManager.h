#pragma once
#include "LoggedUser.h"
#include <string>
#include <vector>

using namespace std;

class LoginManager
{
public:
	unsigned int signup(string username, string password, string mail);
	unsigned int login(string username, string password);
	unsigned int logout(string username);

private:
	IDatabase* m_database;
	vector<LoggedUser> m_loggedUsers;
};