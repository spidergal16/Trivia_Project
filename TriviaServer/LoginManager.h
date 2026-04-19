#pragma once
#include "IDatabase.h"
#include <vector>
#include <string>

class Helper
{
public:
	SignUpStatus signup(std::string username, std::string password, std::string mail);
	LoginStatus login(std::string username, std::string password);
	logout(std::string username);

private:
	IDatabase* m_database;
	std::vector<LoggedUser> m_loggedUsers;
};