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
    /// Interaction logic for StatisticsScreen.xaml
    /// </summary>
    public partial class StatisticsScreen : Page
    {
        private Communicator Communicator
        {
            get
            {
                return ((MainWindow)Application.Current.MainWindow).Communicator;
            }
        }

        public StatisticsScreen()
        {
            InitializeComponent();
        }

        private void BackButton_Click(object sender, RoutedEventArgs e)
        {
            var mainWindow = (MainWindow)Application.Current.MainWindow;

            NavigationService.Navigate(mainWindow.MainMenuPage);
        }

        private void PersonalStats_Click(object sender, RoutedEventArgs e)
        {
            Communicator.CreateThreadForSend("", Constants.GET_PERSONAL_STATS_CODE);            
            var mainWindow = (MainWindow)Application.Current.MainWindow;
            
            NavigationService.Navigate(mainWindow.PersonalStatisticsPage);
        }
        private void HighScores_Click(object sender, RoutedEventArgs e)
        {
            Communicator.CreateThreadForSend("", Constants.GET_HIGH_SCORE_CODE);            
            var mainWindow = (MainWindow)Application.Current.MainWindow;            
            NavigationService.Navigate(mainWindow.HighScoresPage);
        }

        public void HandleHighScoreResponse(string buffer)
        {
            HighScoreResponse response = Deserializer.HandleHighScoreResponse(buffer);
            var mainWindow = (MainWindow)Application.Current.MainWindow;
            mainWindow.HighScoresPage.showHighScores(response);

        }
    }
}
