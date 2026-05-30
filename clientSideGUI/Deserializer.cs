using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Text.Json;
using System.Threading.Tasks;
using System.Windows;

namespace clientSideGUI
{
    public static class Deserializer
    {
        public static SignupResponse HandleSignupResponse(string buffer)
        {
            SignupResponse response = JsonSerializer.Deserialize<SignupResponse>(buffer);
            return response;
        }
        public static LogoutResponse HandleLogoutResponse(string buffer)
        {
            LogoutResponse response = JsonSerializer.Deserialize<LogoutResponse>(buffer);
            return response;
        }

        public static LoginResponse HandleLoginResponse(string buffer)
        {
            LoginResponse response = JsonSerializer.Deserialize<LoginResponse>(buffer);
            return response;
        }

        public static StatisticsResponse HandleStatisticsResponse(string buffer)
        {
            StatisticsResponse response = JsonSerializer.Deserialize<StatisticsResponse>(buffer);
            return response;
        }

        public static HighScoreResponse HandleHighScoreResponse(string buffer)
        {
            HighScoreResponse response = JsonSerializer.Deserialize<HighScoreResponse>(buffer);
            return response;
        }

        public static GetRoomsResponse HandleGetRoomsResponse(string buffer)
        {
            GetRoomsResponse response = JsonSerializer.Deserialize<GetRoomsResponse>(buffer);
            return response;
        }

        public static GetPlayersInRoomResponse HandleGetPlayersInRoomResponse(string buffer)
        {
            GetPlayersInRoomResponse response = JsonSerializer.Deserialize<GetPlayersInRoomResponse>(buffer);
            return response;
        }

        public static CreateRoomResponse HandleCreateRoomResponse(string buffer)
        {
            CreateRoomResponse response = JsonSerializer.Deserialize<CreateRoomResponse>(buffer);
            return response;
        }
    }
}
