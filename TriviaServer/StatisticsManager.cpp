#include "StatisticsManager.h"
#include <iostream>

StatisticsManager::StatisticsManager(IDatabase* database)
{
	this->m_database = database;
}

std::vector<std::string> StatisticsManager::getHighScore()
{
	std::vector<std::string> highScorePLayers;
	highScorePLayers.push_back("spider gal");
	return highScorePLayers;
}

std::vector<std::string> StatisticsManager::getUserStatistics(std::string username)
{
	std::vector<std::string> stats;

	std::cout << "Getting user statistics for user: " << username << std::endl;

	float aver = this->m_database->getPlayerAverageAnswerTime(username);
	std::cout << "average time: " << aver << std::endl;
	std::string AverageTime = "average answer time:" + std::to_string(this->m_database->getPlayerAverageAnswerTime(username));
	std::cout << "average time: " << AverageTime << std::endl;
	std::string NumOfCorrectAnswers = "correct answers:" + std::to_string(this->m_database->getNumOfCorrectAnswers(username));
	std::cout << "num of correct answers: " << NumOfCorrectAnswers << std::endl;
	std::string NumOfTotalAnswers = "total answers:" + std::to_string(this->m_database->getNumOfTotalAnswers(username));
	std::cout << "num of total answers: " << NumOfTotalAnswers << std::endl;
	std::string NumOfPlayerGames = "games played:" + std::to_string(this->m_database->getNumOfPlayerGames(username));
	std::cout << "num of games played: " << NumOfPlayerGames << std::endl;
	std::string userScore = "score:" + std::to_string(this->m_database->getPlayerScore(username));

	std::cout << "finished getting user statistics for user: " << username << std::endl;

	stats.push_back(AverageTime);
	stats.push_back(NumOfCorrectAnswers);
	stats.push_back(NumOfTotalAnswers);
	stats.push_back(NumOfPlayerGames);
	stats.push_back(userScore);

	return stats;
}
