using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace clientSideGUI
{
    public class LoginData
    {
        public string username { get; set; }
        public string password { get; set; }
    }

    public class SignupData
    {
        public string username { get; set; }
        public string password { get; set; }
        public string email { get; set; }
    }

    public class SignupResponse
    {
        public int status { get; set; }
    }

    public class LoginResponse
    {
        public int status { get; set; }
    };

    public class CreateRoomData
    {
        public string roomName { get; set; }
        public int maxUsers { get; set; }
        public int questionCount { get; set; }
        public int questionTimeout { get; set; }
    }

    public class StatisticsResponse
    {
        public int totalGamesPlayed { get; set; }
        public int correctAnswers { get; set; }
        public int totalAnswers { get; set; }
        public int avgAnswerTime { get; set; }
    }

    public class HighScoreResponse
    {
        public int status { get; set; }
        public List<string> statistics { get; set; }
    }

    public class RoomData
    {
        public int id { get; set; }
        public string name { get; set; }
        public int maxPlayers { get; set; }
        public int numOfQuestionsInGame { get; set; }
        public int timePerQuestion { get; set; }
        public int isActive { get; set; }
    }
}
