#include "Game.h"
#include <iostream>
#include <stdexcept>
#include <chrono>

Game::Game(std::vector<Question> questions, std::vector<LoggedUser> players, int gameId, IDatabase* database) : m_questions(questions), m_gameId(gameId), m_database(database)
{
    for (auto& player : players)
    {
        GameData data;
        data.currentQuestion = questions[0];
        data.correctAnswerCount = 0;
        data.wrongAnswerCount = 0;
        data.averageAnswerTime = 0;
        m_players.insert({ player, data });
	}
}

Question& Game::getQuestionForUser(std::string username)
{
    for (auto& player : m_players)
    {
        if (player.first.getUsername() == username)
        {            
            if (player.second.questionSentTime.time_since_epoch().count() == 0)
            {
                player.second.questionSentTime = std::chrono::steady_clock::now();
            }
            
            return player.second.currentQuestion;            
        }
    }

    throw std::runtime_error("player not found");
}

void Game::submitAnswer(std::string username, unsigned int answerId)
{
    for (auto& player : m_players)
    {
        if (player.first.getUsername() == username)
        {
            GameData& data = player.second;            
            
            auto submitAnswerTime = std::chrono::steady_clock::now();            

            std::chrono::duration<double> timeDiff = submitAnswerTime - data.questionSentTime;
            double currentAnswerTime = timeDiff.count();            

            double prevAnswersTime = data.averageAnswerTime * (data.correctAnswerCount + data.wrongAnswerCount);
            double updatedAverageTime = (prevAnswersTime + currentAnswerTime) / (double)(data.correctAnswerCount + data.wrongAnswerCount + 1);
            data.averageAnswerTime = updatedAverageTime;            

            bool isCorrect = (answerId == data.currentQuestion.getCorrectAnswerId());            

            if (isCorrect)
            {
                data.correctAnswerCount++;
            }
            else
            {
                data.wrongAnswerCount++;
            }

            for (size_t i = 0; i < m_questions.size(); i++)
            {
                if (m_questions[i].getQuestion() == data.currentQuestion.getQuestion())
                {
                    if (i + 1 < m_questions.size())
                    {
                        data.currentQuestion = m_questions[i + 1];
                    }
                    else
                    {
						data.currentQuestion = Question();
                    }

                    data.questionSentTime = std::chrono::time_point<std::chrono::steady_clock>();

                    return;
                }
            }

            return;
        }
    }

    throw std::runtime_error("Player not found");
}

void Game::removePlayer(LoggedUser user)
{
    auto it = m_players.find(user);

    if (it != m_players.end())
    {        
        GameData userData = m_players.at(user);
        PlayerResults gameResults;
        gameResults.averageAnswerTime = userData.averageAnswerTime;
        gameResults.correctAnswerCount = userData.correctAnswerCount;
        gameResults.wrongAnswerCount = userData.wrongAnswerCount;
        gameResults.username = user.getUsername();

        std::cout << "Stats to update: " << gameResults.averageAnswerTime << std::endl;
        std::cout << gameResults.correctAnswerCount << std::endl;

        this->submitGameStatsToDB(gameResults);

        m_players.erase(it);
    }
}

int Game::getGameId()
{
    return this->m_gameId;
}

std::vector<PlayerResults> Game::getGameResults()
{
    std::vector<PlayerResults> results;

    for (auto& player : m_players)
    {
        PlayerResults playerResult;
        playerResult.username = player.first.getUsername();
        playerResult.correctAnswerCount = player.second.correctAnswerCount;
        playerResult.wrongAnswerCount = player.second.wrongAnswerCount;
        playerResult.averageAnswerTime = player.second.averageAnswerTime;
        results.push_back(playerResult);
	}

	return results;
}

bool Game::isEmpty() const
{
    return this->m_players.empty();
}

void Game::submitGameStatsToDB(const PlayerResults& data)
{
    this->m_database->submitGameStatistics(data);
}