#include "Game.h"
#include <stdexcept>

Question& Game::getQuestionForUser(std::string username)
{
    for (auto& player : m_players)
    {
        if (player.first.getUsername() == username)
        {
            GameData& data = player.second;

            for (size_t i = 0; i < m_questions.size(); i++)
            {
                if (m_questions[i].getQuestion() ==
                    data.currentQuestion.getQuestion())
                {
                    if (i + 1 >= m_questions.size())
                    {
                        throw std::out_of_range("No more questions available");
                    }

                    data.currentQuestion = m_questions[i + 1];
                    return data.currentQuestion;
                }
            }

            throw std::runtime_error("Current question not found");
        }
    }

    throw std::runtime_error("Player not found");
}

void Game::submitAnswer(std::string username, std::string answer)
{
    for (auto& player : m_players)
    {
        if (player.first.getUsername() == username)
        {
            GameData& data = player.second;

            bool isCorrect = (answer == data.currentQuestion.getCorrectAnswer());

            if (isCorrect)
            {
                data.correctAnswerCount++;
            }
            else
            {
                data.wrongAnswerCount++;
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

void Game::sumitGameStatsToDB(GameData data)
{
    
}