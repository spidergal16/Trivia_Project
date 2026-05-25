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

        private void JoinButton_Click(object sender, RoutedEventArgs e)
        {
            if (AvailableRoomsList.SelectedItem != null)
            {
                RoomData selectedRoom = (RoomData)AvailableRoomsList.SelectedItem;
                MessageBox.Show(selectedRoom.name);
            }
        }

        private void BackButton_Click(object sender, RoutedEventArgs e)
        {
            var mainWindow = (MainWindow)Application.Current.MainWindow;

            NavigationService.Navigate(mainWindow.MainMenuPage);
        }
    }
}