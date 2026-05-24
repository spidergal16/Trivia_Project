#pragma once
#include <string>
#include <vector>
#include "Structs.h"
#include "nlohmann/json.hpp"

class JsonRequestPacketDeserializer
{
public:
	static LoginRequest deserializeLoginRequest(const std::vector<unsigned char>& buffer);
	static SignUpRequest deserializeSignUpRequest(const std::vector<unsigned char>& buffer);

	static GetPlayersInRoomRequest deserializeGetPlayersRequest(const std::vector<unsigned char>& buffer);
	static JoinRoomRequest deserializeJoinRoomRequest(const std::vector<unsigned char>& buffer);
	static CreateRoomRequest deserializeCreateRoomRequest(const std::vector<unsigned char>& buffer);

	static SubmitAnswerRequest deserializeSubmitAnswerRequest(const std::vector<unsigned char>& buffer);

	static void to_json(nlohmann::json& j, const std::vector<unsigned char>& buffer);	
};