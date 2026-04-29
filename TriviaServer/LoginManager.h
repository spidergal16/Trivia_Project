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
	unsigned int signup(const string& username, const string& password, const string& mail);
	unsigned int login(const string& username, const string& password);
	unsigned int logout(const string& username);

private:
	IDatabase* m_database;
	vector<LoggedUser> m_loggedUsers;
};