#include "GameManager.h"

unsigned int currentId = 1;

Game GameManager::createGame(Room& room)
{
	std::vector<Question> questions = m_database->getQuestions(room.getMetadata().numOfQuestionsInGame);
	std::vector<LoggedUser> users = room.getLoggedUsersVector();

	Game newGame(questions, users, currentId);
	m_games.push_back(newGame);
	currentId++;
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
