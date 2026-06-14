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
    /// Interaction logic for GameScreen.xaml
    /// </summary>
    public partial class GameScreen : Page
    {
        private double _answerTimeout;
        private DispatcherTimer _answerTimer;
        private double _remainingTime;
        private Brush _deafultAnswerColor;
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

            _deafultAnswerColor = option1.Background;

            _answerTimer = new DispatcherTimer();
            _answerTimer.Interval = TimeSpan.FromSeconds(1);
            _answerTimer.Tick += Timer_Tick;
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
            MessageBox.Show("leave game request status:" + response.status);
            LeaveGame(response.status);
        }

        public void handleGetQuestionResponse(string buffer)
        {
            GetQuestionResponse response = Deserializer.HandleGetQuestionResponse(buffer);

            Application.Current.Dispatcher.Invoke(() =>
            {
                _remainingTime = _answerTimeout;
                _answerTimer.Start();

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
                    button.Background = _deafultAnswerColor;
                }


            });
        }

        public void HandleSubmitAnswerResponse(string buffer)
        {
            SubmitAnswerResponse response = Deserializer.HandleSubmitAnswerResponse(buffer);

            Application.Current.Dispatcher.Invoke(() =>
            {
                Button[] answerButtons = { option1, option2, option3, option4 };

                foreach (Button button in answerButtons)
                {
                    if (button.Tag != null)
                    {
                        uint answerId = Convert.ToUInt32(button.Tag);

                        if (answerId == response.correctAnswerId)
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

            if (answerButton != null && answerButton.Tag != null)
            {
                _answerTimer.Stop();
                uint answerId = Convert.ToUInt32(answerButton.Tag);
                string json = Serializer.SerializeSubmitAnswer(answerId);
                Communicator.CreateThreadForSend(json, Constants.SUBMIT_ANSWER_CODE);
            }
        }

        public void SetTimeout(double time)
        {
            this._answerTimeout = time;
        }

        private void Timer_Tick(object sender, EventArgs e)
        {
            _remainingTime--;

            QuestionTimer.Text = TimeSpan.FromSeconds(_remainingTime).ToString(@"mm\:ss");

            if (_remainingTime <= 0)
            {
                _answerTimer.Stop();
            }
        }
    }
}
