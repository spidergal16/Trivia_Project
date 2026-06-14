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
using System.Windows.Threading;

namespace clientSideGUI
{
    /// <summary>
    /// Interaction logic for AfterGamePage.xaml
    /// </summary>
    public partial class AfterGamePage : Page
    {
        private DispatcherTimer _updateResultsTimer;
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

            _updateResultsTimer = new DispatcherTimer();
            _updateResultsTimer.Interval = TimeSpan.FromSeconds(2);
            _updateResultsTimer.Tick += SendScoresRequest;
        }        

        private void BackButton_Click(object sender, RoutedEventArgs e)
        {
            _updateResultsTimer.Stop();

            var mainWindow = (MainWindow)Application.Current.MainWindow;

            mainWindow.MainFrame.Navigate(mainWindow.MainMenuPage);
            Communicator.CreateThreadForSend("", Constants.LEAVE_GAME_CODE);
        }

        public void handleGameResultResponse(string buffer)
        {
            GetGameResultsResponse response = Deserializer.HandleGetGameResultResponse(buffer);           

            Application.Current.Dispatcher.Invoke(() =>
            {
                PlayersStatsList.Items.Clear();

                foreach (PlayerResults result in response.results)
                {
                    string resultString = $"{result.username}: Correct: {result.correctAnswerCount}, Wrong: {result.wrongAnswerCount}, AvgTime: {result.averageAnswerTime}";
                    PlayersStatsList.Items.Add(resultString);
                }
            });
        }

        private void SendScoresRequest(object sender, EventArgs e)
        {
            Communicator.CreateThreadForSend("", Constants.GET_GAME_RESULT_CODE);
        }

        public void StartResultsUpdate()
        {
            _updateResultsTimer.Start();

            Communicator.CreateThreadForSend("", Constants.GET_GAME_RESULT_CODE);
        }
    }
}
