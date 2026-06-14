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
    /// Interaction logic for AfterGamePage.xaml
    /// </summary>
    public partial class AfterGamePage : Page
    {        
        private Communicator Communicator
        {
            get
            {
                return ((MainWindow)Application.Current.MainWindow).Communicator;
            }
        }

        public AfterGamePage()
        {
            InitializeComponent();
        }

        private void BackButton_Click(object sender, RoutedEventArgs e)
        {
            var mainWindow = (MainWindow)Application.Current.MainWindow;

            NavigationService.Navigate(mainWindow.MainMenuPage);
        }

        public void handleGameResultResponse(string buffer)
        {
            GetGameResultsResponse response = Deserializer.HandleGetGameResultResponse(buffer);

            var mainWindow = (MainWindow)Application.Current.MainWindow;

            NavigationService.Navigate(mainWindow.AfterGamePage);

            Application.Current.Dispatcher.Invoke(() =>
            {
                foreach (PlayerResults result in response.results)
                {
                    string resultString = $"{result.username}: Correct: {result.correctAnswerCount}, Wrong: {result.wrongAnswerCount}, AvgTime: {result.averageAnswerTime}";
                    PlayersStatsList.Items.Add(resultString);
                }
            });
        }
    }
}
