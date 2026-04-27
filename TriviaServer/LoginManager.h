#pragma once
#include "LoggedUser.h"
#include "IRequestHandler.h"
#include "IDatabase.h"
#include <string>
#include <vector>

using namespace std;

class LoginManager
{
public:
	LoginManager(IDatabase* database);
	unsigned int signup(string username, string password, string mail);
	unsigned int login(string username, string password);
	unsigned int logout(string username);

private:
	IDatabase* m_database;
	vector<LoggedUser> m_loggedUsers;
};