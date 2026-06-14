#include "GameRequestHandler.h"
#include "MenuRequestHandler.h"
#include <iostream>

GameRequestHandler::GameRequestHandler(LoggedUser user, RequestHandlerFactory& factory, Room& room) : m_user(user), m_handlerFacroty(factory), m_gameManager(factory.getGameManager()), m_game(m_gameManager.createGame(room))
{
	std::cout << "created game with id: " << m_game.getGameId() << std::endl;
}

bool GameRequestHandler::isRequestRelevant(const RequestInfo& info) const
{
    int codeInt = static_cast<int>(static_cast<unsigned char>(info.buffer[0]));
    return (codeInt >= GET_GAME_RESULTS_CODE && codeInt <= SUBMIT_WRONG_ANSWER_CODE);
}

RequestResult GameRequestHandler::handleRequest(const RequestInfo& info)
{
    int codeInt = static_cast<int>(static_cast<unsigned char>(info.buffer[0]));
    std::cout << "handling game request with code: " << codeInt << std::endl;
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
        case SUBMIT_WRONG_ANSWER_CODE:
        {
            return submitWrongAnswer(info);
        }
        default:
        {
            std::cout << "invalid code: " << info.id << std::endl;
            std::vector<unsigned char> errorPacket = { 99, 0 , 0 ,0, 0 };
            return RequestResult{ errorPacket, nullptr };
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

    Question currentQuestion = m_game.getQuestionForUser(m_user.getUsername());

	m_game.submitAnswer(m_user.getUsername(), request.answerId);    

    SubmitAnswerResponse response;
    response.correctAnswerId = currentQuestion.getCorrectAnswerId();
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
    reqResult.newHandler = nullptr;

    return reqResult;
}

RequestResult GameRequestHandler::leaveGame(RequestInfo info)
{
    m_game.removePlayer(m_user);
    if (m_game.isEmpty())
    {
        m_gameManager.deleteGame(this->m_game.getGameId());        
    }

    LeaveGameResponse response;
    response.status = 1;

    Buffer responseBuffer = JsonResponsePacketSerializer::serializeResponse(response);

    RequestResult reqResult;
    reqResult.response = responseBuffer;
    reqResult.newHandler = m_handlerFacroty.createMenuRequestHandler(m_user);

    return reqResult;
}

RequestResult GameRequestHandler::submitWrongAnswer(RequestInfo info)
{
    Question currentQuestion = m_game.getQuestionForUser(m_user.getUsername());

    m_game.submitAnswer(m_user.getUsername(), currentQuestion.getWrongAnswerId());

    SubmitAnswerResponse response;
    response.correctAnswerId = currentQuestion.getCorrectAnswerId();
    response.status = 1;

    Buffer responseBuffer = JsonResponsePacketSerializer::serializeResponse(response);

    RequestResult reqResult;
    reqResult.response = responseBuffer;
    reqResult.newHandler = nullptr;

    return reqResult;
}
