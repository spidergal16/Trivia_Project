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
                Username = username,
                Password = password
            };

            return JsonSerializer.Serialize(data);
        }

        public static string SerializeSignup(string username, string password, string email)
        {
            SignupData data = new SignupData
            {
                Username = username,
                Password = password,
                Email = email
            };

            return JsonSerializer.Serialize(data);
        }

        public static string SerializeCreateRoom(string roomName, int maxPlayers, int questionsAnswerTime, int questionsAmount)
        {
            CreateRoomData data = new CreateRoomData
            {
                RoomName = roomName,
                MaxPlayers = maxPlayers,
                QuestionsAmount = questionsAmount,
                QuestionsAnswerTime = questionsAnswerTime
            };

            return JsonSerializer.Serialize(data);
        }
    }
}
