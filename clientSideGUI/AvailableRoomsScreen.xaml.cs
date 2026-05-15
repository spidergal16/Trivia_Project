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
            var mainMenuPage = mainWindow.MainFrame.Content as MainMenu;
            NavigationService.Navigate(mainMenuPage);
        }
    }
}