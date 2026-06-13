#include "Game.h"
#include <stdexcept>

Game::Game(std::vector<Question> questions, std::vector<LoggedUser> players, int gameId) : m_questions(questions), m_gameId(gameId)
{
    for (auto& player : players)
    {
        GameData data;
        data.currentQuestion = questions[0];
        data.correctAnswerCount = 0;
        data.wrongAnswerCount = 0;
        data.averangeAnswerTime = 0;
        m_players.insert({ player, data });
	}
}

Question& Game::getQuestionForUser(std::string username)
{
    for (auto& player : m_players)
    {
        if (player.first.getUsername() == username)
        {
            GameData& data = player.second;

            for (size_t i = 0; i < m_questions.size(); i++)
            {
                if (m_questions[i].getQuestion() == data.currentQuestion.getQuestion())
                {
                    return data.currentQuestion;
                }
            }

            throw std::runtime_error("couldnt find the question");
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
                if (m_questions[i].getQuestion() ==
                    data.currentQuestion.getQuestion())
                {
                    if (i + 1 < m_questions.size())
                    {
                        data.currentQuestion = m_questions[i + 1];
                    }
                    else
                    {
						data.currentQuestion = Question();
                    }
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
        sumitGameStatsToDB(it->second);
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
        playerResult.averageAnswerTime = player.second.averangeAnswerTime;
        results.push_back(playerResult);
	}

	return results;
}

void Game::sumitGameStatsToDB(GameData data)
{
    
}