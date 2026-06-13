using Microsoft.VisualBasic;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Text.Json;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Interop;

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
        
        public static JoinRoomResponse HandleJoinRoomResponse(string buffer)
        {
            JoinRoomResponse response = JsonSerializer.Deserialize<JoinRoomResponse>(buffer);
            return response;
        }

        public static CreateRoomResponse HandleCreateRoomResponse(string buffer)
        {
            CreateRoomResponse response = JsonSerializer.Deserialize<CreateRoomResponse>(buffer);
            return response;
        }

        public static LeaveRoomResponse HandleLeaveRoomResponse(string buffer)
        {
            LeaveRoomResponse response = JsonSerializer.Deserialize<LeaveRoomResponse>(buffer);
            return response;
        }

        public static CloseRoomResponse HandleCloseRoomResponse(string buffer)
        {
            CloseRoomResponse response = JsonSerializer.Deserialize<CloseRoomResponse>(buffer);
            return response;
        }

        public static GetRoomStateResponse HandleGetRoomStateResponse(string buffer)
        {
            GetRoomStateResponse response = JsonSerializer.Deserialize<GetRoomStateResponse>(buffer);
            return response;
        }

        public static LeaveGameResponse HandleLeaveGameResponse(string buffer)
        {
            MessageBox.Show(buffer);
            LeaveGameResponse response = JsonSerializer.Deserialize<LeaveGameResponse>(buffer);
            return response;
        }

        public static GetQuestionResponse HandleGetQuestionResponse(string buffer)
        {
            GetQuestionResponse response = JsonSerializer.Deserialize<GetQuestionResponse>(buffer);
            return response;
        }

        public static SubmitAnswerResponse HandleSubmitAnswerResponse(string buffer)
        {
            SubmitAnswerResponse response = JsonSerializer.Deserialize<SubmitAnswerResponse>(buffer);
            return response;
        }

        public static GetGameResultsResponse HandleGetGameResultResponse(string buffer)
        {
            GetGameResultsResponse response = JsonSerializer.Deserialize<GetGameResultsResponse>(buffer);
            return response;
        }

        public static StartRoomResponse HandleStartRoomResponse(string buffer)
        {
            StartRoomResponse response = JsonSerializer.Deserialize<StartRoomResponse>(buffer);
            return response;
        }
    }
}
