#include "JsonRequestPacketDeserializer.h"

#include "nlohmann/json.hpp"

LoginRequest JsonRequestPacketDeserializer::deserializeLoginRequest(std::vector<unsigned char> buffer)
{    


    LoginRequest loginInfo;
    
}

void JsonRequestPacketDeserializer::to_json(nlohmann::json& j, const std::vector<unsigned char> buffer)
{   
    unsigned int dataLen = (static_cast<unsigned int>(buffer[2]) << 24) |
        (static_cast<unsigned int>(buffer[3]) << 16) |
        (static_cast<unsigned int>(buffer[4]) << 8) |
        (static_cast<unsigned int>(buffer[5]));


}
