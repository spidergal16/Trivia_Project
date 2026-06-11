#include "GameRequestHandler.h"
#include <iostream>

bool GameRequestHandler::isRequestRelevant(RequestInfo info)
{
    int codeInt = static_cast<int>(static_cast<unsigned char>(info.buffer[0]));
    return (codeInt >= GET_GAME_RESULTS_CODE && codeInt <= LEAVE_GAME_CODE);
}

RequestResult GameRequestHandler::handleRequest(RequestInfo info)
{
    int codeInt = static_cast<int>(static_cast<unsigned char>(info.buffer[0]));
    std::cout << "handling menu request with code: " << codeInt << std::endl;
    switch (codeInt)
    {
        case GET_QUESTION_CODE:
        {
            return getQuestion(info);
        }
        case SUBMIT_ANSWER_CODE:
        {
            return submitAnswer(info);
        }
        case GET_GAME_RESULTS_CODE:
        {
            return getGameResults(info);
        }
        case LEAVE_GAME_CODE:
        {
            return leaveGame(info);
        }
        default:
        {
            std::cout << "invalid code: " << info.id << std::endl;
            return RequestResult{ std::vector<unsigned char>(), nullptr };
        }
    }
}

RequestResult GameRequestHandler::getQuestion(RequestInfo info)
{
    GetQuestionResponse response;
	Question q = m_game.getQuestionForUser(m_user.getUsername());
    response.question = q.getQuestion();
    response.answers = q.getPossibleAnswers();
	response.status = 1;

    Buffer responseBuffer = JsonResponsePacketSerializer::serializeResponse(response);

    RequestResult reqResult;
    reqResult.response = responseBuffer;
    reqResult.newHandler = nullptr;

    return reqResult;
}

RequestResult GameRequestHandler::submitAnswer(RequestInfo info)
{
	SubmitAnswerRequest request = JsonRequestPacketDeserializer::deserializeSubmitAnswerRequest(info.buffer);
	m_game.submitAnswer(m_user.getUsername(), request.answerId);

	Question currentQuestion = m_game.getQuestionForUser(m_user.getUsername());

    SubmitAnswerResponse response;
	response.correctAnswerId = currentQuestion.getCorrectAnswer();
    response.status = 1;

    Buffer responseBuffer = JsonResponsePacketSerializer::serializeResponse(response);

    RequestResult reqResult;
    reqResult.response = responseBuffer;
    reqResult.newHandler = nullptr;

    return reqResult;
}

RequestResult GameRequestHandler::getGameResults(RequestInfo info)
{
    GetGameResultsResponse response;
    response.results = m_game.getGameResults();
    response.status = 1;

    Buffer responseBuffer = JsonResponsePacketSerializer::serializeResponse(response);

    RequestResult reqResult;
    reqResult.response = responseBuffer;
    reqResult.newHandler = m_handlerFacroty.createMenuRequestHandler(m_user);

    return reqResult;
}

RequestResult GameRequestHandler::leaveGame(RequestInfo info)
{
    m_game.removePlayer(m_user);

    LeaveGameResponse response;
    response.status = 1;

    Buffer responseBuffer = JsonResponsePacketSerializer::serializeResponse(response);

    RequestResult reqResult;
    reqResult.response = responseBuffer;
    reqResult.newHandler = m_handlerFacroty.createMenuRequestHandler(m_user);

    return reqResult;
}
