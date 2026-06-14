#pragma once

#include <string>
#include <vector>
#include <map>

class Question
{
public:
	Question();
	Question(const std::string& question, const std::map<unsigned int, std::string>& possibleAnswer);
	std::string getQuestion() const;
	std::map<unsigned int, std::string> getPossibleAnswers() const;
	int getCorrectAnswerId() const;
	int getWrongAnswerId() const;
	void setCorrectAnswerId(int correctId);
	void addAnswer(int answerId, std::string answerText);

private:
	std::string m_question;
	std::map<unsigned int, std::string> m_possibleAnswers;
	int m_correctAnswerId;
};