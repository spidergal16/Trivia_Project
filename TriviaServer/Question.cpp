#include "Question.h"

Question::Question()
{
	m_question = "";
	m_possibleAnswers = std::vector<std::string>();
}

Question::Question(const std::string& question, const std::vector<std::string>& possibleAnswer)
{
	this->m_question = question;
	this->m_possibleAnswers = possibleAnswer;
}

std::string Question::getQuestion() const
{
	return this->m_question;
}

std::vector<std::string> Question::getPossibleAnswers() const
{
	return this->m_possibleAnswers;
}

std::string Question::getCorrectAnswer() const
{
	return this->m_possibleAnswers[0];
}
