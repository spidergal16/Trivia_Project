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
    /// Interaction logic for GameScreen.xaml
    /// </summary>
    public partial class GameScreen : Page
    {
        private uint _roomId;
        private bool _keepRefresh;
        private bool IsAdmin = false;
        private Communicator Communicator
        {
            get
            {
                return ((MainWindow)Application.Current.MainWindow).Communicator;
            }
        }
        public GameScreen()
        {
            InitializeComponent();
        }

        private void LeaveGame(uint status)
        {
            if (status == 1)
            {
                var mainWindow = (MainWindow)Application.Current.MainWindow;
                NavigationService.Navigate(mainWindow.MainMenuPage);
            }
            else
            {
                MessageBox.Show("Failed to leave game");
            }
        }

        public void handleLeaveGameResponse(string buffer)
        {
            LeaveGameResponse response = Deserializer.HandleLeaveGameResponse(buffer);
            LeaveGame(response.status);
        }

        public void handleGetQuestionResponse(string buffer)
        {
            GetQuestionResponse response = Deserializer.HandleGetQuestionResponse(buffer);

            Application.Current.Dispatcher.Invoke(() =>
            {
                QuestionText.ClearValue(ContentProperty);
                QuestionText.Text = response.question;

                Answer answer1 = new Answer(response.answers.ElementAt(0).Key, response.answers.ElementAt(0).Value);
                option1.ClearValue(ContentProperty);
                option1.Content = answer1;

                Answer answer2 = new Answer(response.answers.ElementAt(1).Key, response.answers.ElementAt(1).Value);
                option2.ClearValue(ContentProperty);
                option2.Content = answer2;

                Answer answer3 = new Answer(response.answers.ElementAt(2).Key, response.answers.ElementAt(2).Value);
                option3.ClearValue(ContentProperty);
                option3.Content = answer3;

                Answer answer4 = new Answer(response.answers.ElementAt(3).Key, response.answers.ElementAt(3).Value);
                option4.ClearValue(ContentProperty);
                option4.Content = answer4;
            });
        }

        public void HandleSubmitAnsweerResponse(string buffer)
        {
            SubmitAnswerResponse response = Deserializer.HandleSubmitAnswerResponse(buffer);

            Application.Current.Dispatcher.Invoke(() =>
            {
                MessageBox.Show("The correct answerId is: ", response.correctAnswerId.ToString());
            });
        }
    }
}
