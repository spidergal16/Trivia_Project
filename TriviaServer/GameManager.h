#pragma once
#include "Game.h"
#include "IDatabase.h"
#include <vector>
#include "Room.h"
#include "Question.h"
#include "LoggedUser.h"

class GameManager
{
public:
	GameManager(IDatabase* database);
	Game createGame(Room& room);
	void deleteGame(int gameId);

private:
	IDatabase* m_database;
	std::vector<Game> m_games;
};