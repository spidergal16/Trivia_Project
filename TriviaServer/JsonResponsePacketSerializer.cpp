#include "JsonResponsePacketSerializer.h"
#include <iostream>

void to_json(json& j, const RoomData& room)
{
    j = json{
        {"id", room.id},
        {"name", room.name},
        {"maxPlayers", room.maxPlayers},
        {"numOfQuestionsInGame", room.numOfQuestionsInGame},
        {"timePerQuestion", room.timePerQuestion},
        {"isActive", room.isActive},
        {"hasGameBegun", room.hasGameBegun}
    };
}

void to_json(json& j, const PlayerResults& results)
{
    j = json{
        {"username", results.username},
        {"correctAnswerCount", results.correctAnswerCount},
        {"wrongAnswerCount", results.wrongAnswerCount},
        {"averageAnswerTime", results.averageAnswerTime},
    };
}

void JsonResponsePacketSerializer::buildBuffer(Buffer& buffer, const Byte& msgCode, const json& j)
{
    buffer.push_back(msgCode);

    int length = 0;

    std::string jsonStr = j.dump();//convert the json object to string
	std::cout << "json string: " << jsonStr << std::endl;
    length = jsonStr.size();//get the length of the msg

    //we need to insert length to the buffer but length is an int and not unsigned char so we need to seperate that int into
    //four diffrent chars.inside the memory each number become binary and we want to seperate that number to 4 parts and
    //then each eight digits will be one part and each eight digits are exactly 1 byte. so to get each time only 8 digits we shift
    //the binary number x times to the right and then take only the first byte and insert it to the buffer for example:
    //we have the number 00000000 00000000 00000000 00001111 and we shift it 24 times to get only the higher part of the number and
    //we get 0 then we do the same but shift the number 16 times and 8 times and we also get 0 at the end we shift 0 times and get 1111
    for (int i = 3; i >= 0; --i)
    {
        buffer.push_back(static_cast<Byte>((length >> (i * 8)) & 0xFF));//the >> shift the numner and the & 0xFF gets only the first byte
    }

    //insert the string json at the end of the buffer (we cant just do push back for the whole string because push back
    //adds only 1 element at a time and a string is alot of chars so that line is a loop adding 1 char at a time)
    buffer.insert(buffer.end(), jsonStr.begin(), jsonStr.end());
}

Buffer JsonResponsePacketSerializer::serializeResponse(ErrorResponse response)
{
    Buffer buffer;
    Byte msgCode = static_cast<Byte>(ERROR_CODE);
    json j = json{ {"errorMsg", response.message} };
    
    buildBuffer(buffer, msgCode, j);

    return buffer;
}

Buffer JsonResponsePacketSerializer::serializeResponse(LoginResponse response)
{
    Buffer buffer;
    Byte msgCode = static_cast<Byte>(LOGIN_CODE);
    json j = json{ {"status", response.status} };

    buildBuffer(buffer, msgCode, j);

    return buffer;
}

Buffer JsonResponsePacketSerializer::serializeResponse(SignupResponse response)
{
    Buffer buffer;
    Byte msgCode = static_cast<Byte>(SIGNUP_CODE);
    json j = json{ {"status", response.status} };

    buildBuffer(buffer, msgCode, j);

    return buffer;
}

Buffer JsonResponsePacketSerializer::serializeResponse(LogoutResponse response)
{
    Buffer buffer;
    Byte msgCode = static_cast<Byte>(LOGOUT_CODE);
    json j = json{ {"status", response.status} };

    buildBuffer(buffer, msgCode, j);

    return buffer;
}

Buffer JsonResponsePacketSerializer::serializeResponse(GetRoomsResponse response)
{
    Buffer buffer;
    Byte msgCode = static_cast<Byte>(GET_ROOMS_CODE);
    json j = json{ {"status", response.status}, {"rooms", response.rooms} };

    buildBuffer(buffer, msgCode, j);

    return buffer;
}

Buffer JsonResponsePacketSerializer::serializeResponse(GetPlayersInRoomResponse response)
{
    Buffer buffer;
    Byte msgCode = static_cast<Byte>(GET_PLAYERS_IN_ROOM_CODE);
    json j = json{ {"room", response.room} };

    buildBuffer(buffer, msgCode, j);

    return buffer;
}

Buffer JsonResponsePacketSerializer::serializeResponse(JoinRoomResponse response)
{
    Buffer buffer;
    Byte msgCode = static_cast<Byte>(JOIN_ROOM_CODE);
    json j = json{ {"status", response.status} };

    buildBuffer(buffer, msgCode, j);

    return buffer;
}

Buffer JsonResponsePacketSerializer::serializeResponse(CreateRoomResponse response)
{
    Buffer buffer;
    Byte msgCode = static_cast<Byte>(CREATE_ROOM_CODE);
    json j = json{ {"status", response.status}, {"roomId", response.roomId} };

    buildBuffer(buffer, msgCode, j);

    return buffer;
}

Buffer JsonResponsePacketSerializer::serializeResponse(getHighScoreResponse response)
{
    Buffer buffer;
    Byte msgCode = static_cast<Byte>(GET_HIGH_SCORE_CODE);
    json j = json{ {"status", response.status}, {"statistics", response.statistics} };

    buildBuffer(buffer, msgCode, j);

    return buffer;
}

Buffer JsonResponsePacketSerializer::serializeResponse(getPersonalStatsResponse response)
{
    Buffer buffer;
    Byte msgCode = static_cast<Byte>(GET_PERSONAL_STATS_CODE);
    json j = json{ {"status", response.status}, {"statistics", response.statistics} };

    buildBuffer(buffer, msgCode, j);

    return buffer;
}

Buffer JsonResponsePacketSerializer::serializeResponse(CloseRoomResponse response)
{
    Buffer buffer;
    Byte msgCode = static_cast<Byte>(CLOSE_ROOM_REQUEST);
    json j = json{ {"status", response.status} };

    buildBuffer(buffer, msgCode, j);

    return buffer;
}

Buffer JsonResponsePacketSerializer::serializeResponse(StartGameResponse response)
{
    Buffer buffer;
    Byte msgCode = static_cast<Byte>(START_GAME_REQUEST);
    json j = json{ {"status", response.status} };

    buildBuffer(buffer, msgCode, j);

    return buffer;
}

Buffer JsonResponsePacketSerializer::serializeResponse(GetRoomStateResponse response)
{
    Buffer buffer;
    Byte msgCode = static_cast<Byte>(GET_ROOM_STATE_REQUEST);
    json j = json{ {"status", response.status}, {"hasGameBegun", response.hasGameBegun}, {"players", response.players}, {"questionsCount", response.questionsCount}, {"answerTimeout", response.answerTimeout} };

    buildBuffer(buffer, msgCode, j);

    return buffer;
}


Buffer JsonResponsePacketSerializer::serializeResponse(LeaveRoomResponse response)
{
    Buffer buffer;
    Byte msgCode = static_cast<Byte>(LEAVE_ROOM_CODE);
    json j = json{ {"status", response.status} };

    buildBuffer(buffer, msgCode, j);

    return buffer;
}

Buffer JsonResponsePacketSerializer::serializeResponse(GetGameResultsResponse response)
{
    Buffer buffer;
    Byte msgCode = static_cast<Byte>(GET_GAME_RESULTS_CODE);
    json j = json{ {"status", response.status}, {"results", response.results}};

    buildBuffer(buffer, msgCode, j);

    return buffer;
}

Buffer JsonResponsePacketSerializer::serializeResponse(SubmitAnswerResponse response)
{
    Buffer buffer;
    Byte msgCode = static_cast<Byte>(SUBMIT_ANSWER_CODE);
    json j = json{ {"status", response.status}, {"correctAnswerId", response.correctAnswerId} };

    buildBuffer(buffer, msgCode, j);

    return buffer;
}

Buffer JsonResponsePacketSerializer::serializeResponse(GetQuestionResponse response)
{
    Buffer buffer;
    Byte msgCode = static_cast<Byte>(GET_QUESTION_CODE);

    std::map<std::string, std::string> mapForSerialize;
    for (const auto& answerPair : response.answers)
    {
        mapForSerialize[std::to_string(answerPair.first)] = answerPair.second;
    }

    json j = json{ {"status", response.status}, {"question", response.question}, {"answers", mapForSerialize}};

    buildBuffer(buffer, msgCode, j);

    return buffer;
}

Buffer JsonResponsePacketSerializer::serializeResponse(LeaveGameResponse response)
{
    Buffer buffer;
    Byte msgCode = static_cast<Byte>(LEAVE_GAME_CODE);
    json j = json{ {"status", response.status} };

    buildBuffer(buffer, msgCode, j);

    return buffer;
}
