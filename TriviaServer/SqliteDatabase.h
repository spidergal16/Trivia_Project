#pragma once

#include "IDatabase.h"
#include "sqlite3.h"

#define DB_FILE_NAME "TriviaDB.sqlite"

class SqliteDatabase : IDatabase
{
	bool open() override;
	bool close() override;
	bool doesUserExist(std::string username) const override;
	bool doesPasswordMatch(std::string username, std::string passwrod) const override;	
	int addNewUser(std::string username, std::string password, std::string email) const override;
};