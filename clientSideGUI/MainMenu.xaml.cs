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
    /// <summary>
    /// Interaction logic for MainMenu.xaml
    /// </summary>
    public partial class MainMenu : Page
    {
        private Communicator Communicator
        {
            get
            {
                return ((MainWindow)Application.Current.MainWindow).Communicator;
            }
        }

        public MainMenu()
        {
            InitializeComponent();
        }

        private void CreateRoomButton_Click(object sender, RoutedEventArgs e)
        {
            var mainWindow = (MainWindow)Application.Current.MainWindow;            
            NavigationService.Navigate(mainWindow.CreateRoomPage);
        }

        private void JoinRoomButton_Click(object sender, RoutedEventArgs e)
        {
            Communicator.CreateThreadForSend("", Constants.GET_ROOMS_CODE);
            var mainWindow = (MainWindow)Application.Current.MainWindow;
            
            NavigationService.Navigate(mainWindow.JoinRoomPage);
            //mainWindow.JoinRoomPage.setKeepRefresh(true);
            //mainWindow.JoinRoomPage.CreateRefreshingThread();
        }

        private void StatisticsButton_Click(object sender, RoutedEventArgs e)
        {
            var mainWindow = (MainWindow)Application.Current.MainWindow;
            
            NavigationService.Navigate(mainWindow.StatisticsPage);
        }
        private void LogoutButton_Click(object sender, RoutedEventArgs e)
        {
            Communicator.CreateThreadForSend("", Constants.LOGOUT_CODE);
        }

        public void handleLogoutResponse(string buffer)
        {
            LogoutResponse response = Deserializer.HandleLogoutResponse(buffer);

            if (response.status == 1)
            {
                var mainWindow = (MainWindow)Application.Current.MainWindow;
                NavigationService.Navigate(mainWindow.LoginAndSignupPage);
            }
            else
            {
                MessageBox.Show("failed");
            }
        }

        private void ExitButton_Click(object sender, RoutedEventArgs e)
        {
            Application.Current.Shutdown();
        }
    }
}
