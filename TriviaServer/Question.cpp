#include "Question.h"

Question::Question(const std::string& question, const std::vector<std::string>& possibleAnswer)
{
	this->m_question = question;
	this->m_possibleAnswers = possibleAnswer;
	this->m_correctAnswer = possibleAnswer.at(0);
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
	return this->m_correctAnswer;
}
