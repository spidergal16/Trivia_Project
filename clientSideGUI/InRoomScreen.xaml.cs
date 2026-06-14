﻿using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Data;
using System.Windows.Documents;
using System.Windows.Input;
using System.Windows.Media;
using System.Windows.Media.Imaging;
using System.Windows.Navigation;
using System.Windows.Shapes;

namespace clientSideGUI
{
    /// <summary>
    /// Interaction logic for InRoomScreen.xaml
    /// </summary>
    public partial class InRoomScreen : Page
    {
        private uint _roomId;
        private bool _keepRefresh;
        private bool IsAdmin = false;
        private Communicator Communicator
        {
            get
            {
                return ((MainWindow)Application.Current.MainWindow).Communicator;
            }
        }
        public InRoomScreen()
        {
            InitializeComponent();
        }
		private void BackButton_Click(object sender, RoutedEventArgs e)
		{
            _keepRefresh = false;

            if (IsAdmin)
            {
                Communicator.CreateThreadForSend("", Constants.CLOSE_ROOM_REQUEST);
            }
            else
            {
                Communicator.CreateThreadForSend("", Constants.LEAVE_ROOM_CODE);
            }
		}

        private void leaveRoom(uint status)
        {
            if (status == 1)
            {
                _keepRefresh = false;
                var mainWindow = (MainWindow)Application.Current.MainWindow;
                mainWindow.MainFrame.Navigate(mainWindow.MainMenuPage);
            }
            else
            {
                CreateRefreshingThread();
                MessageBox.Show("Failed to leave room");
            }
        }

        public void handleLeaveRoomResponse(string buffer)
        {
            LeaveRoomResponse response = Deserializer.HandleLeaveRoomResponse(buffer);
            leaveRoom(response.status);
        }

        public void handleCloseRoomResponse(string buffer)
        {
            MessageBox.Show("buffer: " + buffer);
            CloseRoomResponse response = Deserializer.HandleCloseRoomResponse(buffer);
            MessageBox.Show("status " + response.status);
            leaveRoom(response.status);
        }

        public void handleGetPlayersResponse(string buffer)
        {
            GetPlayersInRoomResponse response = Deserializer.HandleGetPlayersInRoomResponse(buffer);

            Application.Current.Dispatcher.Invoke(() =>
            {
                ConnectedPlayersList.Items.Clear();                

                foreach (string player in response.room)
                {                    
                    if (player != null)
                    {
                        ConnectedPlayersList.Items.Add(player);
                    }
                }
            });
        }

        public void handleGetRoomStateResponse(string buffer)
        {
            GetRoomStateResponse response = Deserializer.HandleGetRoomStateResponse(buffer);
            var mainWindow = (MainWindow)Application.Current.MainWindow;

            if (response.status == 0)
            {
                leaveRoom(1);
                return;
            }

            if(response.hasGameBegun)
            {
                _keepRefresh = false;
                mainWindow.MainFrame.Navigate(mainWindow.GameScreen);
                Communicator.CreateThreadForSend("", Constants.GET_QUESTION_CODE);
                return;
            }

            mainWindow.GameScreen.SetTimeout(response.answerTimeout);

            Application.Current.Dispatcher.Invoke(() =>
            {
                ConnectedPlayersList.Items.Clear();

                foreach (string player in response.players)
                {
                    if (player != null)
                    {
                        ConnectedPlayersList.Items.Add(player);
                    }
                }
            });
        }

        public void CreateRefreshingThread()
        {
            Thread refreshThread = new Thread(() => RefreshPlayersList());
            refreshThread.IsBackground = true;
            refreshThread.Start();
        }

        public void setKeepRefresh(bool keepRefresh)
        {
            this._keepRefresh = keepRefresh;
        }
        public void setRoomId(uint roomId)
        {
            this._roomId = roomId;
        }

        private void RefreshPlayersList()
        {
            while (_keepRefresh)
            {
                if (Application.Current == null || Application.Current.Dispatcher.HasShutdownStarted)
                {
                    break;
                }

                Application.Current.Dispatcher.Invoke(() =>
                {
                    string json = Serializer.SerializeGetPlayersInRoom(_roomId);
                    Communicator.CreateThreadForSend(json, Constants.GET_ROOM_STATE_REQUEST);
                });

                Thread.Sleep(3000);
            }
        }

        public void setIsAdmin(bool isAdmin)
        {
            this.IsAdmin = isAdmin;
        }

        public void showStartButton()
        {
            if(this.IsAdmin)
            {
                this.StartButton.Visibility = Visibility.Visible;
            }

            else
            {
                this.StartButton.Visibility = Visibility.Collapsed;
            }
        }

        private void StartButton_Click(object sender, RoutedEventArgs e)
        {
            _keepRefresh = false;

            if (IsAdmin)
            {
                Communicator.CreateThreadForSend("", Constants.START_GAME_REQUEST);
            }            
        }

        public void handleStartGameResponse(string buffer)
        {
            StartRoomResponse response = Deserializer.HandleStartRoomResponse(buffer);

            var mainWindow = (MainWindow)Application.Current.MainWindow;

            mainWindow.MainFrame.Navigate(mainWindow.GameScreen);
            Communicator.CreateThreadForSend("", Constants.GET_QUESTION_CODE);
        }
    }
}
