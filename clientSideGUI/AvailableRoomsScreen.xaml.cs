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
            AvailableRoomsList.DisplayMemberPath = "DisplayText";
            GetRoomsResponse response = Deserializer.HandleGetRoomsResponse(buffer);

            Application.Current.Dispatcher.Invoke(() =>
            {
                AvailableRoomsList.Items.Clear();

                foreach (RoomData room in response.rooms)
                {
                    if (room.isActive == 0)
                    {
                        AvailableRoomsList.Items.Add(room);
                        MessageBox.Show(room.name);
                    }
                }
            });
        }

        private void JoinButton_Click(object sender, RoutedEventArgs e)
        {
            if (AvailableRoomsList.SelectedItem != null)
            {
                RoomData roomData = (RoomData)AvailableRoomsList.SelectedItem;

                string json = Serializer.SerializeJoinRoom(roomData.id);
                Communicator.CreateThreadForSend(json, Constants.JOIN_ROOM_CODE);
                MessageBox.Show(json);
            }
        }

        private void BackButton_Click(object sender, RoutedEventArgs e)
        {
            var mainWindow = (MainWindow)Application.Current.MainWindow;

            NavigationService.Navigate(mainWindow.MainMenuPage);
        }

        public void handleJoinRoomRequest(string buffer)
        {
            var mainWindow = (MainWindow)Application.Current.MainWindow;

            NavigationService.Navigate(mainWindow.InRoomPage);
        }
    }
}