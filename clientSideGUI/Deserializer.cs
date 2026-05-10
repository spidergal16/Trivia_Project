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
    }
}
