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

            mainWindow.MainFrame.Navigate(mainWindow.MainMenuPage);
        }

        public void handleStatisticsResponse(string buffer)
        {
            StatisticsResponse response = Deserializer.HandleStatisticsResponse(buffer);

            AvgAnswerTime.Text = $"{response.statistics[0]}";
            CorrectAnswers.Text = $"{response.statistics[1]}";
            TotalAnswers.Text = $"{response.statistics[2]}";
            TotalGamesPlayed.Text = $"{response.statistics[3]}";
        }
    }
}
