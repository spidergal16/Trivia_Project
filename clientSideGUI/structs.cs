using System;
using System.Collections.Generic;
using System.Linq;
using System.Numerics;
using System.Text;
using System.Threading.Tasks;
using System.Xml.Linq;

namespace clientSideGUI
{
    public class RoomData
    {
        public uint id { get; set; }
        public string name { get; set; }
        public uint maxPlayers { get; set; }
        public uint numOfQuestionsInGame { get; set; }
        public uint timePerQuestion { get; set; }
        public uint isActive { get; set; }
        public bool hasGameBegun { get; set; }

        public string DisplayText => $"{name} (roomId: {id})";
    }    

    public class GetRoomsResponse
    {
        public uint status { get; set; }
        public List<RoomData> rooms { get; set; }
    }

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

    public class LogoutResponse
    {
        public int status { get; set; }
    }

    public class LoginResponse
    {
        public int status { get; set; }
    }

    public class CreateRoomResponse
    {
        public uint status { get; set; }
        public uint roomId { get; set; }
    }


    public class CreateRoomData
    {
        public string roomName { get; set; }
        public int maxUsers { get; set; }
        public int questionCount { get; set; }
        public int questionTimeout { get; set; }
    }

    public class StatisticsResponse
    {
        public int status { get; set; }
        public List<string> statistics { get; set; } = new();
    }

    public class HighScoreResponse
    {
        public int status { get; set; }
        public List<string> Statistics { get; set; }
    }

    public class JoinRoomRequest
    {
        public uint roomId { get; set; }
    }

    public class JoinRoomResponse
    {
        public uint status { get; set; }
    }

    public class GetPlayersInRoomRequest
    {
        public uint roomId { get; set; }
    }

    public class GetPlayersInRoomResponse
    {
        public List<string> room { get; set; }
    }

    public class CloseRoomResponse
    {
        public uint status { get; set; }
    };

    public class LeaveRoomResponse
    {
        public uint status { get; set; }
    };

    public class GetRoomStateResponse
    {
        public uint status { get; set; }
        public bool hasGameBegun { get; set; }
        public List<string> players { get; set; }
        public uint questionsCount { get; set; }
        public uint answerTimeout { get; set; }
    }

    public class LeaveGameResponse
    {
        public uint status { get; set; }
    }

    public class GetQuestionResponse
    {
        public uint status { get; set; }
        public string question { get; set; }
        public Dictionary<uint, string> answers { get; set; }
    }

    public class SubmitAnswerResponse
    {
        public uint status { get; set; }
        public uint correctAnswerId { get; set; }
    }

    public class SubmitAnswerRequest
    {
        public uint answerId { get; set; }
    }

    public class PlayerResults
    {
        public string username {  get; set; }
        public uint correctAnswerCount { get; set; }
        public uint wrongAnswerCount {  get; set; }
        public double averageAnswerTime {  get; set; }
    }


    public class GetGameResultsResponse
    {
        public uint status { get; set; }
        public List<PlayerResults> results { get; set; }
    }

    public class StartRoomResponse
    {
        public uint status { get; set; }
    }
}
