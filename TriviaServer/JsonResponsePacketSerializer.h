#pragma once
#include <vector>
#include <string>
#include "Structs.h"

#include "nlohmann/json.hpp"
using json = nlohmann::json;
using Byte = unsigned char;
using Buffer = std::vector<Byte>;

class JsonResponsePacketSerializer
{
public:
	static Buffer serializeResponse(ErrorResponse response);
	static Buffer serializeResponse(LoginResponse response);
	static Buffer serializeResponse(SignupResponse response);
	static Buffer serializeResponse(LogoutResponse response);
	static Buffer serializeResponse(GetRoomsResponse response);
	static Buffer serializeResponse(GetPlayersInRoomResponse response);
	static Buffer serializeResponse(JoinRoomResponse response);
	static Buffer serializeResponse(CreateRoomResponse response);
	static Buffer serializeResponse(getHighScoreResponse response);
	static Buffer serializeResponse(getPersonalStatsResponse response);
	static Buffer serializeResponse(CloseRoomResponse response);
	static Buffer serializeResponse(StartGameResponse response);
	static Buffer serializeResponse(GetRoomStateResponse response);
	static Buffer serializeResponse(LeaveRoomResponse response);
	static Buffer serializeResponse(GetGameResultsResponse response);
	static Buffer serializeResponse(SubmitAnswerResponse response);
	static Buffer serializeResponse(GetQuestionResponse response);
	static Buffer serializeResponse(LeaveGameResponse response);

private:
	static void buildBuffer(Buffer& buffer, const Byte& msgCode, const json& j);
};