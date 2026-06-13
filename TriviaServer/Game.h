#pragma once
#include "Question.h"
#include <vector>
#include <map>
#include "Structs.h"
#include "LoggedUser.h"

class Game
{
public:
	Game(std::vector<Question> questions, std::vector<LoggedUser> players, int gameId);
	Question& getQuestionForUser(std::string Username);
	void submitAnswer(std::string Username, unsigned int answerId);
	void removePlayer(LoggedUser user);
	int getGameId();
	std::vector<PlayerResults> getGameResults();

private:
	std::vector<Question> m_questions;
	std::map<LoggedUser, GameData> m_players;
	int m_gameId;

	void sumitGameStatsToDB(GameData);
};