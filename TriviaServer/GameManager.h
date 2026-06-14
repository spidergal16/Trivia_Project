#pragma once
#include "Game.h"
#include "IDatabase.h"
#include <map>
#include "Room.h"
#include "Question.h"
#include "LoggedUser.h"
#include <mutex>

class GameManager
{
public:
	GameManager(IDatabase* database);
	Game& createGame(Room& room);
	void deleteGame(int gameId);

private:
	IDatabase* m_database;
	std::map<unsigned int, Game> m_games;
	std::mutex m_gameMutex;

	void submitGameStatsToDB(const PlayerResults& data);
};