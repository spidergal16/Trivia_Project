#pragma once

#include <string>
#include <vector>
#include "Question.h"
#include "Structs.h"


class IDatabase
{
public:
	virtual ~IDatabase() = default;

	virtual bool open() = 0;
	virtual bool close() = 0;
	virtual bool doesUserExist(const std::string& username) const = 0;
	virtual bool doesPasswordMatch(const std::string& username, const std::string& password) const = 0;
	virtual int addNewUser(const std::string& username, const std::string& password, const std::string& email) const = 0;
	virtual std::vector<Question> getQuestions(const unsigned int) const = 0;

	virtual float getPlayerAverageAnswerTime(const std::string& username) const = 0;
	virtual int getNumOfCorrectAnswers(const std::string& username) const = 0;
	virtual int getNumOfTotalAnswers(const std::string& username) const = 0;
	virtual int getNumOfPlayerGames(const std::string& username) const = 0;
	virtual int getPlayerScore(const std::string& username) const = 0;
	virtual std::vector<std::string> getHighScores() const = 0;

	virtual int submitGameStatistics(const PlayerResults& data) = 0;
};