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
            var createRoomPage = mainWindow.MainFrame.Content as CreateRoomPage;
            NavigationService.Navigate(createRoomPage);
        }

        private void JoinRoomButton_Click(object sender, RoutedEventArgs e)
        {
            var mainWindow = (MainWindow)Application.Current.MainWindow;
            var joinRoomPage = mainWindow.MainFrame.Content as JoinRoom;
            NavigationService.Navigate(joinRoomPage);
        }

        private void StatisticsButton_Click(object sender, RoutedEventArgs e)
        {
            Communicator.CreateThreadForSend("", Constants.GET_PERSONAL_STATS_CODE);
            MessageBox.Show("sent statistics request");
            var mainWindow = (MainWindow)Application.Current.MainWindow;
            var personalStatsPage = mainWindow.MainFrame.Content as PersonalStatisticsScreen;
            NavigationService.Navigate(personalStatsPage);
        }
        private void ExitButton_Click(object sender, RoutedEventArgs e)
        {
            Application.Current.Shutdown();
        }
    }
}
