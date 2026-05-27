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
        //private bool _keepRefresh;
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

        public void handleGetRoomsResponse(string buffer)
        {
            GetRoomsResponse response = Deserializer.HandleGetRoomsResponse(buffer);

            Application.Current.Dispatcher.Invoke(() =>
            {
                AvailableRoomsList.Items.Clear();

                foreach (RoomData room in response.rooms)
                {
                    if (room.isActive == 0)
                    {
                        AvailableRoomsList.Items.Add(room.name);
                        MessageBox.Show(room.name);
                    }
                }
            });
        }

        //public void CreateRefreshingThread()
        //{
        //    Thread refreshThread = new Thread(() => RefreshRoomsList());
        //    refreshThread.Start();            
        //}

        //public void setKeepRefresh(bool keepRefresh)
        //{
        //    this._keepRefresh = keepRefresh;
        //}

        private void JoinButton_Click(object sender, RoutedEventArgs e)
        {
            var mainWindow = (MainWindow)Application.Current.MainWindow;

            if (AvailableRoomsList.SelectedItem != null)
            {
                //this.setKeepRefresh(false);
                //mainWindow.InRoomPage.setKeepRefresh(true);
                RoomData selectedRoom = (RoomData)AvailableRoomsList.SelectedItem;
                MessageBox.Show(selectedRoom.name);
                //mainWindow.InRoomPage.CreateRefreshingThread();
            }
        }

        private void BackButton_Click(object sender, RoutedEventArgs e)
        {
            //this.setKeepRefresh(false);
            var mainWindow = (MainWindow)Application.Current.MainWindow;

            NavigationService.Navigate(mainWindow.MainMenuPage);
        }

        //private void RefreshRoomsList()
        //{
        //    while(_keepRefresh)
        //    {
        //        Communicator.CreateThreadForSend("", Constants.GET_ROOMS_CODE);
        //        Thread.Sleep(3000);
        //    }            
        //}
    }
}