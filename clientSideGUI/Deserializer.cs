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
        public static LoginResponse HandleLoginResponse(string buffer)
        {
            MessageBox.Show(buffer);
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
    }
}
