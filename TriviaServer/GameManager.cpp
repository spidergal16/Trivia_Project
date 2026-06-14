#include "GameManager.h"
#include <iostream>

unsigned int currentId = 1;

GameManager::GameManager(IDatabase* database)
{
	m_database = database;
}

Game GameManager::createGame(Room& room)
{
	std::cout << "creating game..." << std::endl;
    std::cout << "num of questions needed: " << room.getMetadata().numOfQuestionsInGame << std::endl;
	std::vector<Question> questions = m_database->getQuestions(room.getMetadata().numOfQuestionsInGame);
    std::cout << "1" << std::endl;
	std::vector<LoggedUser> users = room.getLoggedUsersVector();
    std::cout << "2" << std::endl;    

	Game newGame(questions, users, currentId);
    std::cout << "3" << std::endl;
	m_games.push_back(newGame);
	currentId++;

	return newGame;
}

void GameManager::deleteGame(int gameId)
{
    for (auto it = m_games.begin(); it != m_games.end(); ++it)
    {
        if (it->getGameId() == gameId)
        {
            m_games.erase(it);
            return;
        }
    }
}
