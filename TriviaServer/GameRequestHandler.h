#pragma once
#include "Game.h"
#include "RequestHandlerFactory.h"
#include "GameManager.h"
#include "JsonResponsePacketSerializer.h"
#include "Structs.h"
#include "IRequestHandler.h"

class GameRequestHandler : public IRequestHandler
{
public:
	GameRequestHandler(LoggedUser user, RequestHandlerFactory& factory, Room& room);
	bool isRequestRelevant(const RequestInfo& info) const override;
	RequestResult handleRequest(const RequestInfo& reqInfo) override;

private:
	RequestResult getQuestion(RequestInfo info);
	RequestResult submitAnswer(RequestInfo info);
	RequestResult getGameResults(RequestInfo info);
	RequestResult leaveGame(RequestInfo info);
	RequestResult submitWrongAnswer(RequestInfo info);

	LoggedUser m_user;
	RequestHandlerFactory& m_handlerFacroty;
	GameManager& m_gameManager;
	Game& m_game;
};