using System;
using System.Collections.Generic;
using System.Linq;
using System.Net;
using System.Net.Sockets;
using System.Numerics;
using System.Runtime.CompilerServices;
using System.Text;
using System.Text.Json;
using System.Threading;
using System.Threading.Tasks;
using System.Windows;

namespace clientSideGUI
{
    public class Communicator
    {
        private Socket m_socket;
        private TcpClient client;
        NetworkStream clientStream;

        public Communicator()
        {
            this.client = new TcpClient();
            IPEndPoint serverEndPoint = new IPEndPoint(IPAddress.Parse("127.0.0.1"), 8826);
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
            int responseCodeInteger = 0;
            string responseContentStr = "";

            lock (this.clientStream)
            {
                // Convert data to bytes
                byte[] dataBytes = Encoding.ASCII.GetBytes(dataToSend);

                int dataLen = dataBytes.Length;
                byte[] dataLenByte = BitConverter.GetBytes(dataLen);
                byte codeBytes = BitConverter.GetBytes(code)[0];


                if (BitConverter.IsLittleEndian)
                {
                    Array.Reverse(dataLenByte);
                }

                // Compose final message in bytes
                byte[] formattedBytes = new byte[5 + dataBytes.Length];

                formattedBytes[0] = codeBytes;
                Buffer.BlockCopy(dataLenByte, 0, formattedBytes, 1, 4);
                Buffer.BlockCopy(dataBytes, 0, formattedBytes, 5, dataBytes.Length);

                // Send the message
                clientStream.Write(formattedBytes, 0, formattedBytes.Length);
                clientStream.Flush();

                // Receive the message code and len
                byte[] responseCode = new byte[1];
                byte[] responseLen = new byte[4];

                int bytesReadCode = clientStream.Read(responseCode, 0, 1);
                int bytesReadLen = clientStream.Read(responseLen, 0, 4);

                if (BitConverter.IsLittleEndian)
                {
                    Array.Reverse(responseCode);
                    Array.Reverse(responseLen);
                }

                int responseLenInteger = BitConverter.ToInt32(responseLen, 0);
                responseCodeInteger = (int)responseCode[0];

                // Receive the content of the message
                byte[] responseData = new byte[responseLenInteger];

                int bytesReadMessage = clientStream.Read(responseData, 0, responseLenInteger);

                responseContentStr = Encoding.ASCII.GetString(responseData);
            }

            Application.Current.Dispatcher.Invoke(() =>
            {

                var mainWindow = (MainWindow)Application.Current.MainWindow;

                // Handle each response code
                switch (responseCodeInteger)
                {
                    case Constants.LOGIN_CODE:
                        mainWindow.LoginAndSignupPage.handleLoginResponse(responseContentStr);
                        break;

                    case Constants.SIGNUP_CODE:
                        mainWindow.LoginAndSignupPage.handleSignupResponse(responseContentStr);
                        break;

                    case Constants.GET_PERSONAL_STATS_CODE:
                        mainWindow.PersonalStatisticsPage.handleStatisticsResponse(responseContentStr);
                        break;

                    case Constants.LOGOUT_CODE:
                        mainWindow.MainMenuPage.handleLogoutResponse(responseContentStr);
                        break;

                    case Constants.GET_ROOMS_CODE:
                        mainWindow.JoinRoomPage.handleGetRoomsResponse(responseContentStr);
                        break;

                    case Constants.GET_PLAYERS_IN_ROOM_CODE:
                        mainWindow.InRoomPage.handleGetPlayersResponse(responseContentStr);
                        break;

                    case Constants.JOIN_ROOM_CODE:
                        mainWindow.JoinRoomPage.handleJoinRoomRequest(responseContentStr);
                        break;

                    case Constants.CREATE_ROOM_CODE:
                        mainWindow.CreateRoomPage.handleCreateRoomRequest(responseContentStr);
                        break;

                    case Constants.GET_HIGH_SCORE_CODE:
                        mainWindow.StatisticsPage.HandleHighScoreResponse(responseContentStr);
                        break;

                    case Constants.LEAVE_ROOM_CODE:
                        mainWindow.InRoomPage.handleLeaveRoomResponse(responseContentStr);
                        break;

                    case Constants.CLOSE_ROOM_REQUEST:
                        mainWindow.InRoomPage.handleCloseRoomResponse(responseContentStr);
                        break;

                    case Constants.GET_ROOM_STATE_REQUEST:
                        mainWindow.InRoomPage.handleGetRoomStateResponse(responseContentStr);
                        break;

                    case Constants.START_GAME_REQUEST:
                        mainWindow.InRoomPage.handleStartGameResponse(responseContentStr);
                        break;

                    case Constants.LEAVE_GAME_CODE:
                        mainWindow.GameScreen.handleLeaveGameResponse(responseContentStr);
                        break;

                    case Constants.GET_QUESTION_CODE:
                        mainWindow.GameScreen.handleGetQuestionResponse(responseContentStr);
                        break;

                    case Constants.SUBMIT_ANSWER_CODE:
                        mainWindow.GameScreen.HandleSubmitAnswerResponse(responseContentStr);
                        break;

                    case Constants.GET_GAME_RESULT_CODE:
                        mainWindow.AfterGamePage.handleGameResultResponse(responseContentStr);
                        break;

                    default:
                        MessageBox.Show("invalid code: " + responseCodeInteger);
                        break;
                }
            });
        }
    }
}
