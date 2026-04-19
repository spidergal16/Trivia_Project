#pragma once

#include <string>

class IDatabase
{
public:
	virtual bool open() = 0;
	virtual bool close() = 0;
	virtual bool doesUserExist(std::string username) const = 0;
	virtual bool doesPasswordMatch(std::string username, std::string password) const = 0;
	virtual int addNewUser(std::string username, std::string password, std::string email) const = 0;
};