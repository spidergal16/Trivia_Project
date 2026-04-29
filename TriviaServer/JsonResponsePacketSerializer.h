#pragma once
#include <vector>
#include <string>

#include "nlohmann/json.hpp"
using json = nlohmann::json;

#define ERROR_CODE 200
#define LOGIN_CODE 102
#define SIGNUP_CODE 103
#define LOGOUT_CODE 104
#define GET_ROOMS_CODE 105
#define GET_PLAYERS_IN_ROOM_CODE 106
#define JOIN_ROOM_CODE 107
#define CREATE_ROOM_CODE 108
#define GET_HIGH_SCORE_CODE 109

using Byte = unsigned char;
using Buffer = std::vector<Byte>;

typedef struct RoomData
{
	unsigned int id;
	std::string name;
	unsigned int maxPlayers;
	unsigned int numOfQuestionsInGame;
	unsigned int timePerQuestion;
	unsigned int isActive;
} RoomData;

typedef struct ErrorResponse
{
	std::string message;
} ErrorResponse;

typedef struct LoginResponse
{
	unsigned int status;
} LoginResponse;

typedef struct SignupResponse
{
	unsigned int status;
} SignupResponse;

typedef struct LogoutResponse
{
	unsigned int status;
} LogoutResponse;

typedef struct GetRoomsResponse
{
	unsigned int status;
	std::vector<RoomData> rooms;
} GetRoomsResponse;

typedef struct GetPlayersInRoomResponse
{
	std::vector<std::string> room;
} GetPlayersInRoomResponse;

typedef struct JoinRoomResponse
{
	unsigned int status;
} JoinRoomResponse;

typedef struct CreateRoomResponse
{
	unsigned int status;
} CreateRoomResponse;

typedef struct getHighScoreResponse
{
	unsigned int status;
	std::vector<std::string> statistics;
} getHighScoreResponse;

class JsonResponsePacketSerializer
{
public:
	typedef struct ErrorResponse
	{
		std::string message;
	} ErrorResponse;

	typedef struct LoginResponse
	{
		unsigned int status;
	} LoginResponse;

	typedef struct SignupResponse
	{
		unsigned int status;
	} SignupResponse;

	typedef struct LogoutResponse
	{
		unsigned int status;
	} LogoutResponse;

	static Buffer serializeResponse(ErrorResponse response);
	static Buffer serializeResponse(LoginResponse response);
	static Buffer serializeResponse(SignupResponse response);
	static Buffer serializeResponse(LogoutResponse response);
	static Buffer serializeResponse(GetRoomsResponse response);
	static Buffer serializerResponse(GetPlayersInRoomResponse response);
	static Buffer serializeResponse(JoinRoomResponse response);
	static Buffer serializeResponse(CreateRoomResponse response);
	static Buffer serializeResponse(getHighScoreResponse response);
	/*Buffer serializeResponse(getPersonalStatsResponse response);
	Buffer serializeResponse(CloseRoomResponse response);
	Buffer serializeResponse(StartGameResponse response);
	Buffer serializeResponse(GetRoomStateResponse response);
	Buffer serializeResponse(LeaveRoomResponse response);
	Buffer serializeResponse(GetGameResultsResponse response);
	Buffer serializeResponse(SubmitAnswerResponse response);
	Buffer serializeResponse(GetQuestionResponse response);
	Buffer serializeResponse(LeaveGameResponse response);*/

private:
<<<<<<< HEAD
	void buildBuffer(Buffer& buffer, const Byte& msgCode, const json& j);
=======
	static void buildBuffer(Buffer& buffer, const Byte& msgCode, const json& j);
>>>>>>> 71525d531f6cd55b5327db74e15c14c7a59f5ffc
};