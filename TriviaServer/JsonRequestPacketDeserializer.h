#pragma once
#include <string>
#include <vector>

#include "nlohmann/json.hpp"

class JsonRequestPacketDeserializer
{
public:
	typedef struct LoginRequest
	{
		std::string username;
		std::string password;
	} LoginRequest;

	typedef struct SignUpRequest
	{
		std::string username;
		std::string password;
		std::string email;
	} SignUpRequest;

	typedef struct GetPlayersInRoomRequest
	{
		unsigned int roomId;
	} GetPlayersInRoomRequest;

	typedef struct JoinRoomRequest
	{
		unsigned int roomId;
	} JoinRoomRequest;

	typedef struct CreateRoomRequest
	{
		std::string roomName;
		unsigned int maxUsers;
		unsigned int questionCount;
		unsigned int questionTimeout;
	} CreateRoomRequest;

	typedef struct SubmitAnswerRequest
	{
		unsigned int answerId;
	} SubmitAnswerRequest;

	static LoginRequest deserializeLoginRequest(const std::vector<unsigned char>& buffer);
	static SignUpRequest deserializeSignUpRequest(const std::vector<unsigned char>& buffer);

	static GetPlayersInRoomRequest deserializeGetPlayersRequest(const std::vector<unsigned char>& buffer);
	static JoinRoomRequest deserializeJoinRoomRequest(const std::vector<unsigned char>& buffer);
	static CreateRoomRequest deserializeCreateRoomRequest(const std::vector<unsigned char>& buffer);

	static SubmitAnswerRequest deserializeSubmitAnswerRequest(const std::vector<unsigned char>& buffer);

	static void to_json(nlohmann::json& j, const std::vector<unsigned char>& buffer);	
};