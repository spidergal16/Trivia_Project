#pragma once
#include "Question.h"
#include <vector>
#include <map>
#include "Structs.h"
#include "LoggedUser.h"

class Game
{
public:
	Question& getQuestionForUser(std::string Username);
	void submitAnswer(std::string Username, std::string answer);
	void removePlayer(LoggedUser user);

private:
	std::vector<Question> m_questions;
	std::map<LoggedUser, GameData> m_players;
	int m_gameId;

	void sumitGameStatsToDB(GameData);
};