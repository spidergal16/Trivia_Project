#include "JsonRequestPacketDeserializer.h"

#include "nlohmann/json.hpp"

JsonRequestPacketDeserializer::LoginRequest JsonRequestPacketDeserializer::deserializeLoginRequest(const std::vector<unsigned char>& buffer)
{    
    nlohmann::json jsonInfo;
    to_json(jsonInfo, buffer);

    LoginRequest loginInfo;

    loginInfo.password = jsonInfo.at("password");
    loginInfo.username = jsonInfo.at("username");
    
    return loginInfo;
}

JsonRequestPacketDeserializer::SignUpRequest JsonRequestPacketDeserializer::deserializeSignUpRequest(const std::vector<unsigned char>& buffer)
{
    nlohmann::json jsonInfo;
    to_json(jsonInfo, buffer);

    SignUpRequest signUpInfo;

    signUpInfo.email = jsonInfo.at("email");
    signUpInfo.password = jsonInfo.at("password");
    signUpInfo.username = jsonInfo.at("username");

    return signUpInfo;
}

JsonRequestPacketDeserializer::GetPlayersInRoomRequest JsonRequestPacketDeserializer::deserializeGetPlayersRequest(const std::vector<unsigned char>& buffer)
{
    nlohmann::json jsonInfo;
    to_json(jsonInfo, buffer);

    GetPlayersInRoomRequest getPlayersInfo;

    getPlayersInfo.roomId = jsonInfo.at("roomId");

    return getPlayersInfo;
}

JsonRequestPacketDeserializer::JoinRoomRequest JsonRequestPacketDeserializer::deserializeJoinRoomRequest(const std::vector<unsigned char>& buffer)
{
    nlohmann::json jsonInfo;
    to_json(jsonInfo, buffer);

    JoinRoomRequest joinRoomInfo;

    joinRoomInfo.roomId = jsonInfo.at("roomId");

    return joinRoomInfo;
}

JsonRequestPacketDeserializer::CreateRoomRequest JsonRequestPacketDeserializer::deserializeCreateRoomRequest(const std::vector<unsigned char>& buffer)
{
    nlohmann::json jsonInfo;
    to_json(jsonInfo, buffer);

    CreateRoomRequest createRoomInfo;

    createRoomInfo.maxUsers = jsonInfo.at("maxUsers");
    createRoomInfo.questionCount = jsonInfo.at("questionCount");
    createRoomInfo.questionTimeout = jsonInfo.at("questionTimeout");
    createRoomInfo.roomName = jsonInfo.at("roomName");

    return createRoomInfo;
}

JsonRequestPacketDeserializer::SubmitAnswerRequest JsonRequestPacketDeserializer::deserializeSubmitAnswerRequest(const std::vector<unsigned char>& buffer)
{
    nlohmann::json jsonInfo;
    to_json(jsonInfo, buffer);

    SubmitAnswerRequest submitAnswerInfo;

    submitAnswerInfo.answerId = jsonInfo.at("answerId");

    return submitAnswerInfo;
}

void JsonRequestPacketDeserializer::to_json(nlohmann::json& j, const std::vector<unsigned char>& buffer)
{ 
    if (buffer.size() < 5)
    {
        throw std::runtime_error("Invalid buffer size!");
    }

    j = nlohmann::json::parse(buffer.begin() + 5, buffer.end());
}
