#include "SqliteDatabase.h"

#include <iostream>
#include <io.h>
#include <cmath>
#include <algorithm>
#include <map>

#include "pch.h"

bool SqliteDatabase::open()
{
	int fileExist = _access(DB_FILE_NAME, 0);
	int res = sqlite3_open(DB_FILE_NAME, &db);
	if (res != SQLITE_OK)
	{
		db = nullptr;
		std::cerr << "Failed to open DB" << std::endl;
		return false;
	}

	if (fileExist != 0)
	{
		// Create the users' table
		const char* createUsersTable = "CREATE TABLE USERS (ID INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL, USERNAME TEXT NOT NULL, PASSWORD TEXT NOT NULL, EMAIL TEXT NOT NULL);";

		char* errMessage = nullptr;
		res = sqlite3_exec(db, createUsersTable, nullptr, nullptr, &errMessage);
		if (res != SQLITE_OK)
		{
			return false;
		}

		// Create questions table
		const char* createQuestionsTable = "CREATE TABLE QUESTIONS (ID INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL, QUESTION_TEXT TEXT NOT NULL);";
		errMessage = nullptr;
		res = sqlite3_exec(db, createQuestionsTable, nullptr, nullptr, &errMessage);
		if (res != SQLITE_OK)
		{
			return false;
		}

		// Create answers table
		const char* createAnswersTable = "CREATE TABLE ANSWERS (ID INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL, QUESTION_ID INTEGER NOT NULL, ANSWER_TEXT TEXT NOT NULL, IS_RIGHT INTEGER, FOREIGN KEY(QUESTION_ID) REFERENCES QUESTIONS(ID));";
		errMessage = nullptr;
		res = sqlite3_exec(db, createAnswersTable, nullptr, nullptr, &errMessage);
		if (res != SQLITE_OK)
		{
			return false;
		}

		// Add questions and answers to DB
		addQuestionsAndAnswersToTable();

		// Create statistics table
		const char* createStatisticsTable = "CREATE TABLE STATISTICS (ID INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL, USER_ID INTEGER NOT NULL, ANSWERS_NUM INTEGER, CORRECT_ANSWERS_NUM INTEGER, AVERAGE_TIME FLOAT, GAMES_NUM INTEGER, FOREIGN KEY(USER_ID) REFERENCES USERS(ID));";
		errMessage = nullptr;
		res = sqlite3_exec(db, createStatisticsTable, nullptr, nullptr, &errMessage);
		if (res != SQLITE_OK)
		{
			return false;
		}
	}

	return true;
}

bool SqliteDatabase::close()
{
	if (sqlite3_close(db) != SQLITE_OK)
	{
		db = nullptr;
		return false;
	}

	else
	{
		db = nullptr;
		return true;
	}
}

bool SqliteDatabase::doesUserExist(const std::string& username) const
{
	sqlite3_stmt* findUser;
	int execRes = 0;
	int bindRes = 0;
	bool found = false;

	std::string findUserStr = "SELECT 1 FROM USERS WHERE USERNAME = ?1 LIMIT 1;";

	// Prepare the statement
	if (sqlite3_prepare_v2(db, findUserStr.c_str(), -1, &findUser, nullptr) != SQLITE_OK)
	{
		sqlite3_finalize(findUser);
		std::cerr << "Error preparing the statement!" << std::endl;
		return false;
	}

	// Enter the argument into the statement
	bindRes = sqlite3_bind_text(findUser, 1, username.c_str(), username.length(), SQLITE_STATIC);

	if (bindRes != SQLITE_OK)
	{
		sqlite3_finalize(findUser);
		std::cerr << "Failed to bind!" << std::endl;
		return false;
	}

	execRes = sqlite3_step(findUser);

	if (execRes == SQLITE_ROW)
	{
		found = true;
	}

	else if (execRes != SQLITE_DONE)
	{
		sqlite3_finalize(findUser);
		std::cerr << "Failed to execute!" << std::endl;
		return false;
	}

	sqlite3_finalize(findUser);

	return found;
}

bool SqliteDatabase::doesPasswordMatch(const std::string& username, const std::string& passwrod) const
{
	sqlite3_stmt* getPassword;
	int execRes = 0;
	int bindRes = 0;
	bool matches = false;
	std::string tablePasswordStr = "";

	std::string getPasswordStr = "SELECT PASSWORD FROM USERS WHERE USERNAME = ?1 LIMIT 1;";

	// Prepare the statement
	if (sqlite3_prepare_v2(db, getPasswordStr.c_str(), -1, &getPassword, nullptr) != SQLITE_OK)
	{
		std::cerr << "Error preparing the statement!" << std::endl;
		return false;
	}

	// Enter the argument into the statement
	bindRes = sqlite3_bind_text(getPassword, 1, username.c_str(), username.length(), SQLITE_STATIC);
	if (bindRes != SQLITE_OK)
	{
		std::cerr << "Failed to bind!" << std::endl;
		return false;
	}

	execRes = sqlite3_step(getPassword);

	if (execRes == SQLITE_ROW)
	{
		const unsigned char* passwordFromTable = sqlite3_column_text(getPassword, 0);

		if (passwordFromTable != nullptr)
		{
			tablePasswordStr = std::string(reinterpret_cast<const char*>(passwordFromTable));
		}

		else
		{
			std::cerr << "Failed to execute!" << std::endl;
			return false;
		}
	}

	else
	{
		std::cerr << "Failed to execute!" << std::endl;
		return false;
	}

	if (tablePasswordStr == passwrod)
	{
		matches = true;
	}

	sqlite3_finalize(getPassword);

	return matches;
}

int SqliteDatabase::addNewUser(const std::string& username, const std::string& password, const std::string& email) const
{
	sqlite3_stmt* insertUser;
	sqlite3_stmt* insertStats;
	int execRes = 0;
	int bindRes = 0;
	int newId = -1;

	std::string insertUserStr = "INSERT INTO USERS (USERNAME, PASSWORD, EMAIL) VALUES (?1, ?2, ?3);";
	std::string emptyStatsQuerry = "INSERT INTO STATISTICS (USER_ID, ANSWERS_NUM, CORRECT_ANSWERS_NUM, AVERAGE_TIME, GAMES_NUM) VALUES (?, 0, 0, 0.0, 0);";

	// Prepare the statement
	if (sqlite3_prepare_v2(db, insertUserStr.c_str(), -1, &insertUser, nullptr) != SQLITE_OK)
	{
		std::cerr << "Error preparing the statement!" << std::endl;
		sqlite3_finalize(insertUser);
		return -1;
	}

	// Enter the argument into the statement
	bindRes = sqlite3_bind_text(insertUser, 1, username.c_str(), username.length(), SQLITE_STATIC);
	if (bindRes != SQLITE_OK)
	{
		std::cerr << "Failed to bind!" << std::endl;
		sqlite3_finalize(insertUser);
		return -1;
	}

	bindRes = sqlite3_bind_text(insertUser, 2, password.c_str(), password.length(), SQLITE_STATIC);
	if (bindRes != SQLITE_OK)
	{
		std::cerr << "Failed to bind!" << std::endl;
		sqlite3_finalize(insertUser);
		return -1;
	}

	bindRes = sqlite3_bind_text(insertUser, 3, email.c_str(), email.length(), SQLITE_STATIC);
	if (bindRes != SQLITE_OK)
	{
		std::cerr << "Failed to bind!" << std::endl;
		sqlite3_finalize(insertUser);
		return -1;
	}

	execRes = sqlite3_step(insertUser);

	if (execRes == SQLITE_DONE)
	{
		newId = sqlite3_last_insert_rowid(db);
	}

	else
	{
		std::cerr << "Failed to execute!" << std::endl;
		sqlite3_finalize(insertUser);
		return -1;
	}

	sqlite3_finalize(insertUser);

	if (sqlite3_prepare_v2(db, emptyStatsQuerry.c_str(), -1, &insertStats, nullptr) != SQLITE_OK)
	{
		std::cerr << "Error preparing the statement!" << std::endl;
		sqlite3_finalize(insertStats);
		return -1;
	}

	sqlite3_bind_int(insertStats, 1, newId);
	
	execRes = sqlite3_step(insertStats);	

	if(execRes != SQLITE_DONE)
	{
		std::cerr << "Failed to execute!" << std::endl;
		sqlite3_finalize(insertStats);
		return -1;
	}

	sqlite3_finalize(insertStats);


	return newId;
}

std::vector<Question> SqliteDatabase::getQuestions(const unsigned int questionNum) const
{
	std::cout << "Getting questions from DB..." << std::endl;
	int res = 0;
	std::vector<Question> qVector;

	// Querry to get the questions
	std::string getQuestionsQuerry = "SELECT ID, QUESTION_TEXT FROM QUESTIONS LIMIT ?1;";
	sqlite3_stmt* stmt = nullptr;

	if (sqlite3_prepare_v2(db, getQuestionsQuerry.c_str(), -1, &stmt, nullptr) != SQLITE_OK)
	{
		throw std::runtime_error("Error while preparing the statement!");
	}

	// Bind the statement
	sqlite3_bind_int(stmt, 1, questionNum);

	// Execute the statement
	while ((res = sqlite3_step(stmt)) == SQLITE_ROW)
	{
		// Get id, and question text
		int questionId = sqlite3_column_int(stmt, 0);

		const unsigned char* rawColumn = sqlite3_column_text(stmt, 1);

		if (rawColumn != nullptr)
		{
			int answerRes = 0;

			std::string questionStr = reinterpret_cast<const char*>(rawColumn);

			// Querry to get the answers
			std::string getAnswersQuerry = "SELECT ID, ANSWER_TEXT FROM ANSWERS WHERE QUESTION_ID = ?1 ORDER BY IS_RIGHT DESC;";
			sqlite3_stmt* getAnswersStmt = nullptr;

			if (sqlite3_prepare_v2(db, getAnswersQuerry.c_str(), -1, &getAnswersStmt, nullptr) != SQLITE_OK)
			{
				sqlite3_finalize(stmt);
				throw std::runtime_error("Error while preparing the statement!");
			}

			sqlite3_bind_int(getAnswersStmt, 1, questionId);

			int answerIndex = 0;
			std::map<unsigned int, std::string> answers;
			Question currQuestion = Question(questionStr, answers);

			while ((answerRes = sqlite3_step(getAnswersStmt)) == SQLITE_ROW)
			{
				unsigned int answerId = sqlite3_column_int(getAnswersStmt, 0);

				const unsigned char* rawAnswerColumn = sqlite3_column_text(getAnswersStmt, 1);

				if (rawAnswerColumn != nullptr)
				{
					std::string answerStr = reinterpret_cast<const char*>(rawAnswerColumn);
					currQuestion.addAnswer(answerId, answerStr);
					if (answerIndex == 0)
					{
						currQuestion.setCorrectAnswerId(answerId);
					}
				}

				answerIndex++;
			}

			if (answerRes != SQLITE_DONE)
			{
				sqlite3_finalize(getAnswersStmt);
				sqlite3_finalize(stmt);
				throw std::runtime_error("Error executing!");
			}
			
			qVector.push_back(currQuestion);

			sqlite3_finalize(getAnswersStmt);
		}
	}

	if (res != SQLITE_DONE)
	{
		sqlite3_finalize(stmt);
		throw std::runtime_error("Error executing!");
	}

	sqlite3_finalize(stmt);	

	return qVector;
}

float SqliteDatabase::getPlayerAverageAnswerTime(const std::string& username) const
{
	float averageTime = 0;
	int execRes = 0;

	int userId = this->getUserId(username);

	// Querry to get average time
	std::string getAverageTimeQuery = "SELECT AVERAGE_TIME FROM STATISTICS WHERE USER_ID = ?1 LIMIT 1;";
	sqlite3_stmt* getAvgTime;

	// Prepare the statement
	if (sqlite3_prepare_v2(db, getAverageTimeQuery.c_str(), -1, &getAvgTime, nullptr) != SQLITE_OK)
	{
		std::string error = "Error preparing the statement: ";
		error += sqlite3_errmsg(db);
		throw std::runtime_error(error);
	}

	// Enter the argument into the statement
	sqlite3_bind_int(getAvgTime, 1, userId);

	execRes = sqlite3_step(getAvgTime);

	if (execRes == SQLITE_ROW)
	{
		averageTime = sqlite3_column_double(getAvgTime, 0);
	}

	else if (execRes == SQLITE_DONE)
	{
		sqlite3_finalize(getAvgTime);
		std::cout << "Error: User statistics not found!" << std::endl;
		return 0;
	}

	else
	{
		sqlite3_finalize(getAvgTime);
		throw std::runtime_error("Failed to execute the statement!");
	}

	sqlite3_finalize(getAvgTime);

	return averageTime;
}

int SqliteDatabase::getNumOfCorrectAnswers(const std::string& username) const
{
	int correctNum = 0;
	int execRes = 0;

	int userId = this->getUserId(username);

	// Querry to get num of correct answers
	std::string getCorrectAnswersQuery = "SELECT CORRECT_ANSWERS_NUM FROM STATISTICS WHERE USER_ID = ?1 LIMIT 1;";
	sqlite3_stmt* getCorrectAnswers;

	// Prepare the statement
	if (sqlite3_prepare_v2(db, getCorrectAnswersQuery.c_str(), -1, &getCorrectAnswers, nullptr) != SQLITE_OK)
	{
		throw std::runtime_error("Error preparing the statement!");
	}

	// Enter the argument into the statement
	sqlite3_bind_int(getCorrectAnswers, 1, userId);

	execRes = sqlite3_step(getCorrectAnswers);

	if (execRes == SQLITE_ROW)
	{
		correctNum = sqlite3_column_int(getCorrectAnswers, 0);
	}

	else if (execRes == SQLITE_DONE)
	{
		sqlite3_finalize(getCorrectAnswers);
		std::cout << "Error: User statistics not found!" << std::endl;
		return 0;
	}

	else
	{
		sqlite3_finalize(getCorrectAnswers);
		throw std::runtime_error("Failed to execute the statement!");
	}

	sqlite3_finalize(getCorrectAnswers);

	return correctNum;
}

int SqliteDatabase::getNumOfTotalAnswers(const std::string& username) const
{
	int totalNum = 0;
	int execRes = 0;

	int userId = this->getUserId(username);

	// Querry to get num of answers
	std::string getAnswersNumQuery = "SELECT ANSWERS_NUM FROM STATISTICS WHERE USER_ID = ?1 LIMIT 1;";
	sqlite3_stmt* getAnswersNum;

	// Prepare the statement
	if (sqlite3_prepare_v2(db, getAnswersNumQuery.c_str(), -1, &getAnswersNum, nullptr) != SQLITE_OK)
	{
		throw std::runtime_error("Error preparing the statement!");
	}

	// Enter the argument into the statement
	sqlite3_bind_int(getAnswersNum, 1, userId);

	execRes = sqlite3_step(getAnswersNum);

	if (execRes == SQLITE_ROW)
	{
		totalNum = sqlite3_column_int(getAnswersNum, 0);
	}

	else if (execRes == SQLITE_DONE)
	{
		sqlite3_finalize(getAnswersNum);
		std::cout << "Error: User statistics not found!" << std::endl;
		return 0;
	}

	else
	{
		sqlite3_finalize(getAnswersNum);
		throw std::runtime_error("Failed to execute the statement!");
	}

	sqlite3_finalize(getAnswersNum);

	return totalNum;
}

int SqliteDatabase::getNumOfPlayerGames(const std::string& username) const
{
	int gamesNum = 0;
	int execRes = 0;

	int userId = this->getUserId(username);

	// Querry to get num of games
	std::string getGamesNumQuery = "SELECT GAMES_NUM FROM STATISTICS WHERE USER_ID = ?1 LIMIT 1;";
	sqlite3_stmt* getGamesNum;

	// Prepare the statement
	if (sqlite3_prepare_v2(db, getGamesNumQuery.c_str(), -1, &getGamesNum, nullptr) != SQLITE_OK)
	{
		throw std::runtime_error("Error preparing the statement!");
	}

	// Enter the argument into the statement
	sqlite3_bind_int(getGamesNum, 1, userId);

	execRes = sqlite3_step(getGamesNum);

	if (execRes == SQLITE_ROW)
	{
		gamesNum = sqlite3_column_int(getGamesNum, 0);
	}

	else if (execRes == SQLITE_DONE)
	{
		sqlite3_finalize(getGamesNum);
		std::cout << "Error: User statistics not found!" << std::endl;
		return 0;
	}

	else
	{
		sqlite3_finalize(getGamesNum);
		throw std::runtime_error("Failed to execute the statement!");
	}

	sqlite3_finalize(getGamesNum);

	return gamesNum;
}

int SqliteDatabase::getPlayerScore(const std::string& username) const
{
	const float ACCURACY_WEIGHT = 80;
	const float SPEED_WEIGHT = 20;
	const float BONUS_TIME_LIMIT = 20;

	int totalAnswersNum = getNumOfTotalAnswers(username);
	if (totalAnswersNum <= 0)
	{
		return 0;
	}

	int correctAnswersNum = getNumOfCorrectAnswers(username);
	float avgTime = getPlayerAverageAnswerTime(username);

	// Get score for the accuracy
	float accuracyScore = ACCURACY_WEIGHT * (static_cast<float>(correctAnswersNum) / totalAnswersNum);

	// Get score for the speed
	float speedRatio = (BONUS_TIME_LIMIT - avgTime) / BONUS_TIME_LIMIT;
	if (speedRatio < 0)
	{
		speedRatio = 0;
	}
	float speedScore = SPEED_WEIGHT * speedRatio;

	// Get and return total score
	int playerScore = static_cast<int>(std::round(accuracyScore + speedScore));

	if (playerScore < 0)
	{
		return 0;
	}

	else if (playerScore > 100)
	{
		return 100;
	}

	return playerScore;
}

std::vector<std::string> SqliteDatabase::getHighScores() const
{
	std::vector<std::pair<std::string, int>> usernameScores;

	int res = 0;

	// Querry to get the usernames
	std::string getUsernamesQuerry = "SELECT USERNAME FROM USERS;";
	sqlite3_stmt* getUsers = nullptr;

	if (sqlite3_prepare_v2(db, getUsernamesQuerry.c_str(), -1, &getUsers, nullptr) != SQLITE_OK)
	{
		throw std::runtime_error("Error while preparing the statement!");
	}

	// Execute the statement
	while ((res = sqlite3_step(getUsers)) == SQLITE_ROW)
	{
		const unsigned char* rawUsername = sqlite3_column_text(getUsers, 0);

		if (rawUsername != nullptr)
		{
			// Get username
			std::string username = reinterpret_cast<const char*>(rawUsername);

			// Get the score
			int score = getPlayerScore(username);

			if (usernameScores.size() < 5)
			{
				usernameScores.emplace_back(username, score);
			}

			else
			{
				// Check if the score is higher than the minimum score
				auto minIt = std::min_element(usernameScores.begin(), usernameScores.end(), [](const auto& first, const auto& second) {return first.second < second.second; });
				if (score > minIt->second)
				{
					usernameScores.erase(minIt);
					usernameScores.emplace_back(username, score);
				}
			}
		}
	}

	if (res != SQLITE_DONE)
	{
		sqlite3_finalize(getUsers);
		throw std::runtime_error("Error executing!");
	}

	sqlite3_finalize(getUsers);

	// Sort the vector
	std::sort(usernameScores.begin(), usernameScores.end(), [](const auto& first, const auto& second) {return first.second > second.second; });

	// Return a vector of only the usernames
	std::vector<std::string> usernames;

	for (auto it = usernameScores.begin(); it != usernameScores.end(); ++it)
	{
		usernames.emplace_back(it->first);
	}

	return usernames;
}

int SqliteDatabase::submitGameStatistics(const PlayerResults& data)
{
	int result = 0;

	int userId = this->getUserId(data.username);

	int prevCorrect = this->getNumOfCorrectAnswers(data.username);
	int prevTotalAns = this->getNumOfTotalAnswers(data.username);
	float prevAvgTime = this->getPlayerAverageAnswerTime(data.username);
	int prevGamesNum = this->getNumOfPlayerGames(data.username);

	float totalPrevTime = prevAvgTime * (float)(prevTotalAns);
	float newTotalTime = data.averageAnswerTime * (float)(data.correctAnswerCount + data.wrongAnswerCount);

	int updatedCorrect = prevCorrect + data.correctAnswerCount;
	int updatedTotalAns = prevTotalAns + data.correctAnswerCount + data.wrongAnswerCount;
	int updatedGamesNum = prevGamesNum + 1;

	float updatedAvgTime = 0;
	if (updatedTotalAns > 0)
	{
		updatedAvgTime = (totalPrevTime + newTotalTime) / (float)(updatedTotalAns);
	}


	sqlite3_stmt* submitStats;
	int execRes = 0;
	int bindRes = 0;

	std::cout << "Submitting new stats:" << std::endl;

	std::string submitStatsQuery = "UPDATE STATISTICS SET ANSWERS_NUM = ?1, CORRECT_ANSWERS_NUM = ?2, AVERAGE_TIME = ?3, GAMES_NUM = ?4 WHERE USER_ID = ?5;";

	// Prepare the statement
	if (sqlite3_prepare_v2(db, submitStatsQuery.c_str(), -1, &submitStats, nullptr) != SQLITE_OK)
	{
		std::cerr << "Error preparing the statement!" << std::endl;
		sqlite3_finalize(submitStats);
		return 0;
	}

	// Enter the argument into the statement
	bindRes = sqlite3_bind_int(submitStats, 1, updatedTotalAns);
	if (bindRes != SQLITE_OK)
	{
		std::cerr << "Failed to bind!" << std::endl;
		sqlite3_finalize(submitStats);
		return 0;
	}

	bindRes = sqlite3_bind_int(submitStats, 2, updatedCorrect);
	if (bindRes != SQLITE_OK)
	{
		std::cerr << "Failed to bind!" << std::endl;
		sqlite3_finalize(submitStats);
		return 0;
	}

	bindRes = sqlite3_bind_double(submitStats, 3, (double)updatedAvgTime);
	if (bindRes != SQLITE_OK)
	{
		std::cerr << "Failed to bind!" << std::endl;
		sqlite3_finalize(submitStats);
		return 0;
	}

	bindRes = sqlite3_bind_int(submitStats, 4, updatedGamesNum);
	if (bindRes != SQLITE_OK)
	{
		std::cerr << "Failed to bind!" << std::endl;
		sqlite3_finalize(submitStats);
		return 0;
	}

	bindRes = sqlite3_bind_int(submitStats, 5, userId);
	if (bindRes != SQLITE_OK)
	{
		std::cerr << "Failed to bind!" << std::endl;
		sqlite3_finalize(submitStats);
		return 0;
	}

	execRes = sqlite3_step(submitStats);

	if (execRes == SQLITE_DONE)
	{
		result = 1;
	}

	else
	{
		std::cerr << "Failed to execute!" << std::endl;
		result = 0;
	}

	sqlite3_finalize(submitStats);

	return result;
}

void SqliteDatabase::addQuestionsAndAnswersToTable() const
{
	std::string command = "python.exe " + std::string(PYTHON_SCRIPT_PATH);

	system(command.c_str());
}

int SqliteDatabase::getUserId(const std::string& username) const
{
	int id = 0;

	std::cout << "Username to check: " << username << std::endl;
	std::string getUserIdQuerry = "SELECT ID FROM USERS WHERE USERNAME = ?1 LIMIT 1;";
	sqlite3_stmt* getIdStmt = nullptr;

	// Prepare the statement
	if (sqlite3_prepare_v2(db, getUserIdQuerry.c_str(), -1, &getIdStmt, nullptr) != SQLITE_OK)
	{
		throw std::runtime_error("Error preparing the statement!");
	}

	// Enter the argument into the statement
	sqlite3_bind_text(getIdStmt, 1, username.c_str(), username.length(), SQLITE_STATIC);

	int execRes = sqlite3_step(getIdStmt);

	if (execRes == SQLITE_ROW)
	{
		id = sqlite3_column_int(getIdStmt, 0);
	}

	else if (execRes == SQLITE_DONE)
	{
		sqlite3_finalize(getIdStmt);
		throw std::runtime_error("Error: User not found!");
	}

	else
	{
		sqlite3_finalize(getIdStmt);
		throw std::runtime_error("Failed to execute the statement!");
	}

	sqlite3_finalize(getIdStmt);

	return id;
}
