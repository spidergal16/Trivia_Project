#pragma once
#include <vector>
#include <string>

#include "nlohmann/json.hpp"
using json = nlohmann::json;

#define ERROR_CODE 200
#define LOGIN_CODE 102
#define SIGNUP_CODE 103
#define LOGOUT_CODE 104

using Byte = unsigned char;
using Buffer = std::vector<Byte>;

//typedef struct GetRoomsResponse
//{
//	unsigned int status;
//	std::vector<RoomData> rooms;
//} GetRoomsResponse;

typedef struct GetPlayersInRoomResponse
{
	std::vector<std::string> rooms;
} GetPlayersInRoomResponse;

class JsonResponsePacketSerializer
{
public:
	typedef struct ErrorResponse
	{
		std::string message;
	} ErrorResponse;

	typedef struct LoginResponse
	{
		IRequestHandler::RequestResult status;
	} LoginResponse;

	typedef struct SignupResponse
	{
		unsigned int status;
	} SignupResponse;

	typedef struct LogoutResponse
	{
		unsigned int status;
	} LogoutResponse;

	typedef struct LogoutResponse
	{
		unsigned int status;
	} LogoutResponse;

	static Buffer serializeResponse(ErrorResponse response);
	static Buffer serializeResponse(LoginResponse response);
	static Buffer serializeResponse(SignupResponse response);
	static Buffer serializeResponse(LogoutResponse response);
	/*Buffer serializeResponse(GetRoomsResponse response);
	Buffer serializerResponse(GetPlayersInRoomResponse response);
	Buffer serializeResponse(JoinRoomResponse response);
	Buffer serializeResponse(CreateRoomResponse response);
	Buffer serializeResponse(getHighScoreResponse response);
	Buffer serializeResponse(getPersonalStatsResponse response);
	Buffer serializeResponse(CloseRoomResponse response);
	Buffer serializeResponse(StartGameResponse response);
	Buffer serializeResponse(GetRoomStateResponse response);
	Buffer serializeResponse(LeaveRoomResponse response);
	Buffer serializeResponse(GetGameResultsResponse response);
	Buffer serializeResponse(SubmitAnswerResponse response);
	Buffer serializeResponse(GetQuestionResponse response);
	Buffer serializeResponse(LeaveGameResponse response);*/

private:
	static void buildBuffer(Buffer& buffer, const Byte& msgCode, const json& j);
};