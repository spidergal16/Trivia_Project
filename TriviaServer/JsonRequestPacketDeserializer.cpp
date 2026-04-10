#include "JsonRequestPacketDeserializer.h"

#include "nlohmann/json.hpp"

JsonRequestPacketDeserializer::LoginRequest JsonRequestPacketDeserializer::deserializeLoginRequest(std::vector<unsigned char> buffer)
{    
    nlohmann::json jsonInfo;
    to_json(jsonInfo, buffer);

    LoginRequest loginInfo;

    loginInfo.password = jsonInfo.at("password");
    loginInfo.username = jsonInfo.at("username");
    
    return loginInfo;
}

JsonRequestPacketDeserializer::SignUpRequest JsonRequestPacketDeserializer::deserializeSignUpRequest(std::vector<unsigned char> buffer)
{
    nlohmann::json jsonInfo;
    to_json(jsonInfo, buffer);

    SignUpRequest signUpInfo;

    signUpInfo.email = jsonInfo.at("email");
    signUpInfo.password = jsonInfo.at("password");
    signUpInfo.username = jsonInfo.at("username");

    return signUpInfo;
}

JsonRequestPacketDeserializer::GetPlayersInRoomRequest JsonRequestPacketDeserializer::deserializeGetPlayersRequest(std::vector<unsigned char> buffer)
{
    nlohmann::json jsonInfo;
    to_json(jsonInfo, buffer);

    GetPlayersInRoomRequest getPlayersInfo;

    getPlayersInfo.roomId = jsonInfo.at("roomId");

    return getPlayersInfo;
}

JsonRequestPacketDeserializer::JoinRoomRequest JsonRequestPacketDeserializer::deserializeJoinRoomRequest(std::vector<unsigned char> buffer)
{
    nlohmann::json jsonInfo;
    to_json(jsonInfo, buffer);

    JoinRoomRequest joinRoomInfo;

    joinRoomInfo.roomId = jsonInfo.at("roomId");

    return joinRoomInfo;
}

JsonRequestPacketDeserializer::CreateRoomRequest JsonRequestPacketDeserializer::deserializeCreateRoomRequest(std::vector<unsigned char> buffer)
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

JsonRequestPacketDeserializer::SubmitAnswerRequest JsonRequestPacketDeserializer::deserializeSubmitAnswerRequest(std::vector<unsigned char> buffer)
{
    nlohmann::json jsonInfo;
    to_json(jsonInfo, buffer);

    SubmitAnswerRequest submitAnswerInfo;

    submitAnswerInfo.answerId = jsonInfo.at("answerId");

    return submitAnswerInfo;
}

void JsonRequestPacketDeserializer::to_json(nlohmann::json& j, const std::vector<unsigned char> buffer)
{ 
    int i = 0;
    unsigned int dataLen = (static_cast<unsigned int>(buffer[2]) << 24) |
        (static_cast<unsigned int>(buffer[3]) << 16) |
        (static_cast<unsigned int>(buffer[4]) << 8) |
        (static_cast<unsigned int>(buffer[5]));

    std::string strJson = "";

    for (i = 6; i < buffer.size(); i++)
    {
        strJson += buffer[i];
    }

    auto jsonTemp = nlohmann::json::parse(strJson);    
    j = jsonTemp;
}
