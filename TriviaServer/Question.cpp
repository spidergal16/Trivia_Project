#include "Question.h"

Question::Question()
{
	m_question = "";
	m_possibleAnswers = std::map<unsigned int, std::string>();
	this->m_correctAnswerId = 0;
}

Question::Question(const std::string& question, const std::map<unsigned int, std::string>& possibleAnswer)
{
	this->m_question = question;
	this->m_possibleAnswers = possibleAnswer;
	this->m_correctAnswerId = 0;
}

std::string Question::getQuestion() const
{
	return this->m_question;
}

std::map<unsigned int, std::string> Question::getPossibleAnswers() const
{
	return this->m_possibleAnswers;
}

int Question::getCorrectAnswerId() const
{
	return this->m_correctAnswerId;
}

int Question::getWrongAnswerId() const
{
	for(auto& answer : this->m_possibleAnswers)
	{
		if (answer.first != this->m_correctAnswerId)
		{
			return answer.first;
		}
	}

	return 0;
}

void Question::setCorrectAnswerId(int correctId)
{
	this->m_correctAnswerId = correctId;
}

void Question::addAnswer(int answerId, std::string answerText)
{
	this->m_possibleAnswers.emplace(std::pair<unsigned int, std::string>(answerId, answerText));
}
