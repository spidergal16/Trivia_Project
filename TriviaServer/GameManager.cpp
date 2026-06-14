#include "GameManager.h"
#include <iostream>

GameManager::GameManager(IDatabase* database)
{
	m_database = database;
}

Game& GameManager::createGame(Room& room)
{    
    unsigned int roomId = room.getMetadata().id;

    std::lock_guard<std::mutex> lock(m_gameMutex);
    if (m_games.find(roomId) != m_games.end())
    {
        std::cout << "A game was already created" << std::endl;
        return m_games.at(roomId);
    }

	std::cout << "creating game..." << std::endl;
    std::cout << "num of questions needed: " << room.getMetadata().numOfQuestionsInGame << std::endl;
	std::vector<Question> questions = m_database->getQuestions(room.getMetadata().numOfQuestionsInGame);
    std::cout << "1" << std::endl;
	std::vector<LoggedUser> users = room.getLoggedUsersVector();
    std::cout << "2" << std::endl;    

	Game newGame(questions, users, roomId);
    std::cout << "3" << std::endl;
    m_games.insert({ roomId, newGame });

	return m_games.at(roomId);
}

void GameManager::deleteGame(int gameId)
{
    m_games.erase(gameId);
}

void GameManager::submitGameStatsToDB(const PlayerResults& data)
{
    this->m_database->submitGameStatistics(data);
}