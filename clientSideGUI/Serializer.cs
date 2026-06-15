using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Text.Json;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Controls;
using static System.Runtime.InteropServices.JavaScript.JSType;

namespace clientSideGUI
{
    public static class Serializer
    {
        public static string SerializeLogin(string username, string password)
        {
            LoginData data = new LoginData
            {
                username = username,
                password = password
            };

            return JsonSerializer.Serialize(data);
        }

        public static string SerializeSignup(string username, string password, string email)
        {
            SignupData data = new SignupData
            {
                username = username,
                password = password,
                email = email
            };

            return JsonSerializer.Serialize(data);
        }

        public static string SerializeCreateRoom(string roomName, int maxPlayers, int questionsAnswerTime, int questionsAmount)
        {
            CreateRoomData data = new CreateRoomData
            {
                roomName = roomName,
                maxUsers = maxPlayers,
                questionCount = questionsAmount,
                questionTimeout = questionsAnswerTime
            };

            return JsonSerializer.Serialize(data);
        }

        public static string SerializeJoinRoom(uint roomId)
        {
            JoinRoomRequest data = new JoinRoomRequest
            {
                roomId = roomId
            };

            return JsonSerializer.Serialize(data);
        }

        public static string SerializeGetPlayersInRoom(uint roomId)
        {
            GetPlayersInRoomRequest data = new GetPlayersInRoomRequest
            {
                roomId = roomId
            };

            return JsonSerializer.Serialize(data);
        }

        public static string SerializeSubmitAnswer(uint answerId)
        {
            SubmitAnswerRequest data = new SubmitAnswerRequest
            {
                answerId = answerId
            };

            return JsonSerializer.Serialize(data);
        }
    }
}
