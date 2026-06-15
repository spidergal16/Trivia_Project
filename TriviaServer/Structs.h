#pragma once
#include <string>
#include <vector>
#include <ctime>
#include <chrono>
#include "Question.h"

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
#define CLOSE_ROOM_REQUEST 112
#define START_GAME_REQUEST 113
#define GET_ROOM_STATE_REQUEST 114
#define LEAVE_ROOM_REQUEST 115
#define LEAVE_GAME_CODE 116
#define GET_QUESTION_CODE 117
#define SUBMIT_ANSWER_CODE 118
#define GET_GAME_RESULTS_CODE 119
#define SUBMIT_WRONG_ANSWER_CODE 120
#define SIGNOUT_REQ 121

enum MessageType
{
	MT_CLIENT_LOG_IN = 200,
	MT_CLIENT_UPDATE = 204,
	MT_CLIENT_FINISH = 207,
	MT_CLIENT_EXIT = 208,
	MT_SERVER_UPDATE = 101,
};

struct RoomData
{
	unsigned int id;
	std::string name;
	unsigned int maxPlayers;
	unsigned int numOfQuestionsInGame;
	unsigned int timePerQuestion;
	unsigned int isActive;
	bool hasGameBegun;
};

struct PlayerResults
{
	std::string username;
	unsigned int correctAnswerCount;
	unsigned int wrongAnswerCount;
	double averageAnswerTime;
};

struct ErrorResponse
{
	std::string message;
};

struct LoginResponse
{
	unsigned int status;
};

struct SignupResponse
{
	unsigned int status;
};

struct LogoutResponse
{
	unsigned int status;
};

struct GetRoomsResponse
{
	unsigned int status;
	std::vector<RoomData> rooms;
};

struct GetPlayersInRoomResponse
{
	std::vector<std::string> room;
};

struct JoinRoomResponse
{
	unsigned int status;
};

struct CreateRoomResponse
{
	unsigned int status;
	unsigned int roomId;
};

struct getHighScoreResponse
{
	unsigned int status;
	std::vector<std::string> statistics;
};

struct LoginRequest
{
	std::string username;
	std::string password;
};

struct SignUpRequest
{
	std::string username;
	std::string password;
	std::string email;
};

struct GetPlayersInRoomRequest
{
	unsigned int roomId;
};

struct JoinRoomRequest
{
	unsigned int roomId;
};

struct CreateRoomRequest
{
	std::string roomName;
	unsigned int maxUsers;
	unsigned int questionCount;
	unsigned int questionTimeout;
};

struct SubmitAnswerRequest
{
	unsigned int answerId;
};

struct RequestInfo
{
	unsigned char id;
	time_t receivalTime;
	std::vector<unsigned char> buffer;
};

struct RequestResult
{
	std::vector<unsigned char> response;
	IRequestHandler* newHandler;
};

struct getPersonalStatsResponse
{
	unsigned int status;
	std::vector<std::string> statistics;
};

struct CloseRoomResponse
{
	unsigned int status;
};

struct StartGameResponse
{
	unsigned int status;
};

struct GetRoomStateResponse
{
	unsigned int status;
	bool hasGameBegun;
	std::vector<std::string> players;
	unsigned int questionsCount;
	int answerTimeout;
};

struct LeaveRoomResponse
{
	unsigned int status;
};

struct LeaveGameResponse
{
	unsigned int status;
};

struct GetQuestionResponse
{
	unsigned int status;
	std::string question;
	std::map<unsigned int, std::string> answers;
};

struct SubmitAnswerResponse
{
	unsigned int status;
	unsigned int correctAnswerId;
};

struct GetGameResultsResponse
{
	unsigned int status;
	std::vector<PlayerResults> results;
};

struct GameData
{
	Question currentQuestion;
	unsigned int correctAnswerCount;
	unsigned int wrongAnswerCount;
	double averageAnswerTime;

	std::chrono::time_point<std::chrono::steady_clock> questionSentTime;
};