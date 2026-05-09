using System;
using System.Collections.Generic;
using System.Linq;
using System.Net;
using System.Net.Sockets;
using System.Runtime.CompilerServices;
using System.Text;
using System.Text.Json;
using System.Threading;
using System.Threading.Tasks;

namespace clientSideGUI
{
    class Communicator
    {
        private Socket m_socket;
        private TcpClient client;
        NetworkStream clientStream;

        public Communicator()
        {
            this.client = new TcpClient();
            IPEndPoint serverEndPoint = new IPEndPoint(IPAddress.Parse("127.0.0.1"), 8827);
            client.Connect(serverEndPoint);
            this.clientStream = client.GetStream();
            
            
        }

        public void CreateThreadForSend(String dataToSend, int code)
        {            
            Thread sendDataT = new Thread(() => SendData(dataToSend, code));
            sendDataT.Start();
        }
        private void SendData(String dataToSend, int code)
        {
            byte[] dataBytes = Encoding.ASCII.GetBytes(dataToSend);

            int dataLen = dataBytes.Length;
            byte[] dataLenByte = BitConverter.GetBytes(dataLen);
            byte[] codeBytes = BitConverter.GetBytes(code);


            if(BitConverter.IsLittleEndian)
            {
                Array.Reverse(dataLenByte);
                Array.Reverse(codeBytes);
            }

            byte[] formattedBytes = new byte[8 + dataBytes.Length];

            Buffer.BlockCopy(codeBytes, 0, formattedBytes, 0, 4);
            Buffer.BlockCopy(dataLenByte, 0, formattedBytes, 4, 4);
            Buffer.BlockCopy(dataBytes, 0, formattedBytes, 8, dataBytes.Length);                        

            clientStream.Write(formattedBytes, 0, formattedBytes.Length);
            clientStream.Flush();
            byte[] responseCode = new byte[4];
            byte[] responseLen = new byte[4];
            
            int bytesReadCode = clientStream.Read(responseCode, 0, 4);
            int bytesReadLen = clientStream.Read(responseLen, 0, 4);

            if(BitConverter.IsLittleEndian)
            {
                Array.Reverse(responseCode);
                Array.Reverse(responseLen);
            }

            int responseLenInteger = BitConverter.ToInt32(responseLen, 0);

            byte[] responseData = new byte[responseLenInteger];

            int bytesReadMessage = clientStream.Read(responseData, 0, responseLenInteger);

            string responseContentStr = Encoding.ASCII.GetString(responseData);

            Console.WriteLine(responseContentStr);
        }
    }
}
