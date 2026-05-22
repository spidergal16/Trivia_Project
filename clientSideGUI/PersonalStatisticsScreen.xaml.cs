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
    public partial class PersonalStatisticsScreen : Page
    {
        private Communicator Communicator
        {
            get
            {
                return ((MainWindow)Application.Current.MainWindow).Communicator;
            }
        }

        public PersonalStatisticsScreen()
        {
            InitializeComponent();
        }

        private void BackButton_Click(object sender, RoutedEventArgs e)
        {
            var mainWindow = (MainWindow)Application.Current.MainWindow;

            NavigationService.Navigate(mainWindow.MainMenuPage);
        }

        public void handleStatisticsResponse(string buffer)
        {
            StatisticsResponse response = Deserializer.HandleStatisticsResponse(buffer);

            MessageBox.Show(response.statistics[0]);
            MessageBox.Show(response.statistics[1]);
            MessageBox.Show(response.statistics[2]);
            MessageBox.Show(response.statistics[3]);

            TotalGamesPlayed.Text = $"Total Games Played: {response.statistics[0]}";
            CorrectAnswers.Text = $"Total Wins: {response.statistics[1]}";
            TotalAnswers.Text = $"Total Losses: {response.statistics[2]}";
            AvgAnswerTime.Text = $"Total Draws: {response.statistics[3]}";
        }
    }
}
