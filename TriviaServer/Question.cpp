#include "Question.h"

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

int Question::getCorrectAnswerId() const
{
	// TODO: Implement this function
	return -1;
}
