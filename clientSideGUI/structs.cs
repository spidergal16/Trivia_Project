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
        public string RoomName { get; set; }
        public int MaxPlayers { get; set; }
        public int QuestionsAmount { get; set; }
        public int QuestionsAnswerTime { get; set; }
    }

    public class StatisticsResponse
    {
        public int TotalGamesPlayed { get; set; }
        public int CorrectAnswers { get; set; }
        public int TotalAnswers { get; set; }
        public int AvgAnswerTime { get; set; }
    }

    public class HighScoreResponse
    {
        public int status { get; set; }
        public List<string> Statistics { get; set; }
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
