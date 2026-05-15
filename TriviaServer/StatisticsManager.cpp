#include "StatisticsManager.h"

StatisticsManager::StatisticsManager(IDatabase* database)
{
	this->m_database = database;
}

std::vector<std::string> StatisticsManager::getHighScore()
{
	std::vector<std::string> highScorePLayers;
	highScorePLayers.push_back("spider gal");
	highScorePLayers.push_back("eba2402");
	return highScorePLayers;
}

std::vector<std::string> StatisticsManager::getUserStatistics(std::string username)
{
	std::vector<std::string> stats;

	std::string AverageTime = "average answer time:" + std::to_string(this->m_database->getPlayerAverageAnswerTime(username));
	std::string NumOfCorrectAnswers = "correct answers:" + std::to_string(this->m_database->getNumOfCorrectAnswers(username));
	std::string NumOfTotalAnswers = "total answers:" + std::to_string(this->m_database->getNumOfTotalAnswers(username));
	std::string NumOfPlayerGames = "games played:" + std::to_string(this->m_database->getNumOfPlayerGames(username));
	std::string userScore = "score:" + std::to_string(this->m_database->getPlayerScore(username));

	stats.push_back(AverageTime);
	stats.push_back(NumOfCorrectAnswers);
	stats.push_back(NumOfTotalAnswers);
	stats.push_back(NumOfPlayerGames);
	stats.push_back(userScore);

	return stats;
}
