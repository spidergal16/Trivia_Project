#pragma once
#include <string>
#include <vector>
#include "IDatabase.h"
#include "SqliteDatabase.h"

class StatisticsManager
{
public:
	StatisticsManager(IDatabase* database);
	std::vector<std::string> getHighScore();
	std::vector<std::string> getUserStatistics(std::string username);

private:
	IDatabase* m_database;
};