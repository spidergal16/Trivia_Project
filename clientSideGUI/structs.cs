using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace clientSideGUI
{
    public class LoginData
    {
        public string Username { get; set; }
        public string Password { get; set; }
    }

    public class SignupData
    {
        public string Username { get; set; }
        public string Password { get; set; }
        public string Email { get; set; }
    }

    public class SignupResponse
    {
        public string Status { get; set; }
    }

    public class CreateRoomData
    {
        public string RoomName { get; set; }
        public int MaxPlayers { get; set; }
        public int QuestionsAmount { get; set; }
        public int QuestionsAnswerTime { get; set; }
    }
}
