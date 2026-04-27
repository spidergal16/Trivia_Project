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
	IRequestHandler::RequestResult signup(string username, string password, string mail);
	IRequestHandler::RequestResult login(string username, string password);
	IRequestHandler::RequestResult logout(string username);

private:
	IDatabase* m_database;
	vector<LoggedUser> m_loggedUsers;
};