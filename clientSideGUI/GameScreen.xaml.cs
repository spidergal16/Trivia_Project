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
                // Displaying the question
                QuestionText.ClearValue(ContentProperty);
                QuestionText.Text = response.question;
                
                // Displaying the options
                option1.Content = response.answers.ElementAt(0).Value;
                option1.Tag = response.answers.ElementAt(0).Key;

                option2.Content = response.answers.ElementAt(1).Value;
                option2.Tag = response.answers.ElementAt(1).Key;

                option3.Content = response.answers.ElementAt(2).Value;
                option3.Tag = response.answers.ElementAt(2).Key;

                option4.Content = response.answers.ElementAt(3).Value;
                option4.Tag = response.answers.ElementAt(3).Key;

                // Reseting the background colors
                Button[] answerButtons = { option1, option2, option3, option4 };
                foreach (Button button in answerButtons)
                {
                    button.ClearValue(BackgroundProperty);
                }
            });
        }

        public void HandleSubmitAnswerResponse(string buffer)
        {
            SubmitAnswerResponse response = Deserializer.HandleSubmitAnswerResponse(buffer);

            Application.Current.Dispatcher.Invoke(() =>
            {
                Button[] answerButtons = { option1, option2, option3, option4 };

                foreach(Button button in answerButtons)
                {
                    if(button.Tag != null)
                    {
                        uint answerId = Convert.ToUInt32(button.Tag);

                        if(answerId == response.correctAnswerId)
                        {
                            button.Background = Brushes.Green;
                        }

                        else
                        {
                            button.Background = Brushes.Red;
                        }
                    }
                }


                MessageBox.Show($"The correct answerId is:  {response.correctAnswerId}");
            });
        }

        public void LeaveButton_Click(object sender, EventArgs e)
        {            
            Communicator.CreateThreadForSend("", Constants.LEAVE_GAME_CODE);
        }

        public void SubmitAnswer_Click(object sender, EventArgs e)
        {
            Button answerButton = sender as Button;

            if(answerButton != null && answerButton.Tag != null)
            {
                uint answerId = Convert.ToUInt32(answerButton.Tag);
                string json = Serializer.SerializeSubmitAnswer(answerId);
                Communicator.CreateThreadForSend(json, Constants.SUBMIT_ANSWER_CODE);
            }            
        }
    }
}
