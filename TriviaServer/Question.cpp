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

std::map<int, std::string> Question::getPossibleAnswers() const
{
	return this->m_possibleAnswers;
}

int Question::getCorrectAnswerId() const
{
	return this->m_correctAnswerId;
}

void Question::setCorrectAnswerId(int correctId)
{
	this->m_correctAnswerId = correctId;
}

void Question::addAnswer(int answerId, std::string answerText)
{
	this->m_possibleAnswers.emplace(std::pair<int, std::string>(answerId, answerText));
}
