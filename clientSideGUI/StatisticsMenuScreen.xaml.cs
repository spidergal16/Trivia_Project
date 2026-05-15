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
            var mainMenuPage = mainWindow.MainFrame.Content as MainMenu;
            NavigationService.Navigate(mainMenuPage);
        }

        public void handleStatisticsResponse(string buffer)
        {
            StatisticsResponse response = Deserializer.HandleStatisticsResponse(buffer);
            TotalGamesPlayedText.Text = $"Total Games Played: {response.TotalGamesPlayed}";
            CorrectAnswersText.Text = $"Total Wins: {response.CorrectAnswers}";
            TotalAnswersText.Text = $"Total Losses: {response.TotalAnswers}";
            AvgAnswerTimeText.Text = $"Total Draws: {response.AvgAnswerTime}";
        }

        public void handleHighScoreResponse(string buffer)
        {
            HighScoreResponse response = Deserializer.HandleHighScoreResponse(buffer);
            MessageBox.Show(string.Join(Environment.NewLine, response.Statistics));
        }
    }
}
