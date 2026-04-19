#include "SqliteDatabase.h"

bool SqliteDatabase::open()
{	
	int fileExist = _access(DB_FILE_NAME, 0);
	int res = sqlite3_open(dbFileName.c_str(), &db);
	if (res != SQLITE_OK)
	{
		db = nullptr;
		std::cout << "Failed to open DB" << std::endl;
		return false;
	}

	if (fileExist != 0)
	{
		// Create the 4 tables
		const char* sqlStatement1 = "CREATE TABLE USERS (ID INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL, NAME TEXT NOT NULL);";
		const char* sqlStatement2 = "CREATE TABLE ALBUMS (ID INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL, NAME TEXT NOT NULL, CREATION_DATE TEXT NOT NULL, USER_ID INTEGER NOT NULL);";
		const char* sqlStatement3 = "CREATE TABLE PICTURES (ID INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL, NAME TEXT NOT NULL, LOCATION TEXT NOT NULL, CREATION_DATE TEXT NOT NULL, ALBUM_ID INTEGER NOT NULL);";
		const char* sqlStatement4 = "CREATE TABLE TAGS (ID INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL, PICTURE_ID INTEGER NOT NULL, USER_ID INTEGER NOT NULL);";

		std::string allSqlStatement = std::string(sqlStatement1) + sqlStatement2 + sqlStatement3 + sqlStatement4;

		char** errMessage = nullptr;
		res = sqlite3_exec(db, allSqlStatement.c_str(), nullptr, nullptr, errMessage);
		if (res != SQLITE_OK)
		{
			return false;
		}
	}

	return true;
}
