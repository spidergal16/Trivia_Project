#pragma once

#include "IDatabase.h"
#include "sqlite3.h"
#include "Question.h"

#include <list>
#include <string>

#define DB_FILE_NAME "TriviaDB.sqlite"
#define PYTHON_SCRIPT_PATH "../sqliteDB.py"

class SqliteDatabase : public IDatabase
{
public:
	SqliteDatabase() = default;
	virtual ~SqliteDatabase() = default;

	bool open() override;
	bool close() override;
	bool doesUserExist(const std::string& username) const override;
	bool doesPasswordMatch(const std::string& username, const std::string& passwrod) const override;
	int addNewUser(const std::string& username, const std::string& password, const std::string& email) const override;
	std::vector<Question> getQuestions(const unsigned int) const override;

	float getPlayerAverageAnswerTime(const std::string& username) const override;
	int getNumOfCorrectAnswers(const std::string& username) const override;
	int getNumOfTotalAnswers(const std::string& username) const override;
	int getNumOfPlayerGames(const std::string& username) const override;
	int getPlayerScore(const std::string& username) const override;
	std::vector<std::string> getHighScores() const override;
	int submitGameStatistics(const PlayerResults& data) override;

private:
	sqlite3* db;

	void addQuestionsAndAnswersToTable() const;	

	int getUserId(const std::string& username) const;
};