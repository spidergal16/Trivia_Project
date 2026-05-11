using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Text.Json;
using System.Threading.Tasks;

namespace clientSideGUI
{
    public static class Deserializer
    {
        public static SignupResponse HandleSignupResponse(string buffer)
        {
            SignupResponse response = JsonSerializer.Deserialize<SignupResponse>(buffer);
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
