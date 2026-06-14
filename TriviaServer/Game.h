#pragma once
#include "Question.h"
#include <vector>
#include <map>
#include "Structs.h"
#include "LoggedUser.h"
#include "SqliteDatabase.h"

class Game
{
public:
	Game(std::vector<Question> questions, std::vector<LoggedUser> players, int gameId, IDatabase* database);
	Question& getQuestionForUser(std::string Username);
	void submitAnswer(std::string Username, unsigned int answerId);
	void removePlayer(LoggedUser user);
	int getGameId();
	std::vector<PlayerResults> getGameResults();
	bool isEmpty() const;

private:
	std::vector<Question> m_questions;
	std::map<LoggedUser, GameData> m_players;
	int m_gameId;
	IDatabase* m_database;

	void submitGameStatsToDB(const PlayerResults& data);
};