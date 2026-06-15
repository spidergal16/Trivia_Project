using System;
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
    public partial class JoinRoom : Page
    {
        private bool _keepRefresh;
        private Communicator Communicator
        {
            get
            {
                return ((MainWindow)Application.Current.MainWindow).Communicator;
            }
        }
        public JoinRoom()
        {            
            InitializeComponent();            
        }

        public void CreateRefreshingThread()
        {
            Thread refreshThread = new Thread(() => RefreshRoomsList());
            refreshThread.IsBackground = true;
            refreshThread.Start();
        }

        public void setKeepRefresh(bool keepRefresh)
        {
            this._keepRefresh = keepRefresh;
        }


        public void handleGetRoomsResponse(string buffer)
        {            
            GetRoomsResponse response = Deserializer.HandleGetRoomsResponse(buffer);

            Application.Current.Dispatcher.Invoke(() =>
            {                
                AvailableRoomsList.Items.Clear();

                AvailableRoomsList.DisplayMemberPath = "name";

                foreach (RoomData room in response.rooms)
                {
                    if (room.isActive == 1 && room.hasGameBegun == false)
                    {
                        AvailableRoomsList.Items.Add(room);                        
                    }
                }
            });
        }

        private void JoinButton_Click(object sender, RoutedEventArgs e)
        {
            if (AvailableRoomsList.SelectedItem != null)
            {
                this._keepRefresh = false;
                var mainWindow = (MainWindow)Application.Current.MainWindow;

                RoomData roomData = (RoomData)AvailableRoomsList.SelectedItem;

                mainWindow.InRoomPage.setRoomId(roomData.id);

                string json = Serializer.SerializeJoinRoom(roomData.id);
                Communicator.CreateThreadForSend(json, Constants.JOIN_ROOM_CODE);                
            }
        }

        private void BackButton_Click(object sender, RoutedEventArgs e)
        {
            this._keepRefresh = false;
            var mainWindow = (MainWindow)Application.Current.MainWindow;

            mainWindow.MainFrame.Navigate(mainWindow.MainMenuPage);
        }

        public void handleJoinRoomRequest(string buffer)
        {
            JoinRoomResponse response = Deserializer.HandleJoinRoomResponse(buffer);
            if (response.status == 0)
            {
                CreateRefreshingThread();
                MessageBox.Show("Failed to join room");
                return;
            }

            MessageBox.Show("good, should refresh room");

            var mainWindow = (MainWindow)Application.Current.MainWindow;

            mainWindow.MainFrame.Navigate(mainWindow.InRoomPage);
            mainWindow.InRoomPage.setKeepRefresh(true);
            mainWindow.InRoomPage.CreateRefreshingThread();
            mainWindow.InRoomPage.setIsAdmin(false);
            mainWindow.InRoomPage.showStartButton();
        }

        private void RefreshRoomsList()
        {
            while (_keepRefresh)
            {
                if(Application.Current == null ||  Application.Current.Dispatcher.HasShutdownStarted)
                {
                    break;
                }

                Application.Current.Dispatcher.Invoke(() =>
                {
                    Communicator.CreateThreadForSend("", Constants.GET_ROOMS_CODE);
                    
                });

                Thread.Sleep(3000);
            }
        }

    }
}