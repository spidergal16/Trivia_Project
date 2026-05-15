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
        const int STATISTICS_ID = Constants.GET_PERSONAL_STATS_CODE;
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
            //NavigationService.Navigate(new CreateRoomPage());
        }

        private void JoinRoomButton_Click(object sender, RoutedEventArgs e)
        {
            //NavigationService.Navigate(new JoinRoomPage());
        }

        private void StatisticsButton_Click(object sender, RoutedEventArgs e)
        {
            Communicator.CreateThreadForSend("", STATISTICS_ID);
            MessageBox.Show("send statistics request");
        }
        private void ExitButton_Click(object sender, RoutedEventArgs e)
        {
            Application.Current.Shutdown();
        }
    }
}
