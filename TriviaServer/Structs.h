#pragma once
#include <string>
#include <vector>

class IRequestHandler;

class IRequestHandler;

#define PORT 8826
#define DB_FILE_NAME "TriviaDB.sqlite"

#define ERROR_CODE 200
#define LOGIN_CODE 102
#define SIGNUP_CODE 103
#define LOGOUT_CODE 104
#define GET_ROOMS_CODE 105
#define GET_PLAYERS_IN_ROOM_CODE 106
#define JOIN_ROOM_CODE 107
#define CREATE_ROOM_CODE 108
#define GET_HIGH_SCORE_CODE 109
#define LEAVE_ROOM_CODE 110
#define GET_PERSONAL_STATS_CODE 111

enum MessageType
{
	MT_CLIENT_LOG_IN = 200,
	MT_CLIENT_UPDATE = 204,
	MT_CLIENT_FINISH = 207,
	MT_CLIENT_EXIT = 208,
	MT_SERVER_UPDATE = 101,
};

static struct RoomData
{
	unsigned int id;
	std::string name;
	unsigned int maxPlayers;
	unsigned int numOfQuestionsInGame;
	unsigned int timePerQuestion;
	unsigned int isActive;
};

static struct ErrorResponse
{
	std::string message;
};

static struct LoginResponse
{
	unsigned int status;
};

static struct SignupResponse
{
	unsigned int status;
};

static struct LogoutResponse
{
	unsigned int status;
};

static struct GetRoomsResponse
{
	unsigned int status;
	std::vector<RoomData> rooms;
};

static struct GetPlayersInRoomResponse
{
	std::vector<std::string> room;
};

static struct JoinRoomResponse
{
	unsigned int status;
};

static struct CreateRoomResponse
{
	unsigned int status;
};

static struct getHighScoreResponse
{
	unsigned int status;
	std::vector<std::string> statistics;
};

static struct LoginRequest
{
	std::string username;
	std::string password;
};

static struct SignUpRequest
{
	std::string username;
	std::string password;
	std::string email;
};

static struct GetPlayersInRoomRequest
{
	unsigned int roomId;
};

static struct JoinRoomRequest
{
	unsigned int roomId;
};

static struct CreateRoomRequest
{
	std::string roomName;
	unsigned int maxUsers;
	unsigned int questionCount;
	unsigned int questionTimeout;
};

static struct SubmitAnswerRequest
{
	unsigned int answerId;
};

static struct RequestInfo
{
	unsigned char id;
	time_t receivalTime;
	std::vector<unsigned char> buffer;
};

static struct RequestResult
{
	std::vector<unsigned char> response;
	IRequestHandler* newHandler;
};

static struct getPersonalStatsResponse
{
	unsigned int status;
	std::vector<std::string> statistics;
};

static struct LeaveRoomResponse
{
	unsigned int status;
};