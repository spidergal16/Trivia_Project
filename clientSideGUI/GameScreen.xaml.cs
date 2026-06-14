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
        private Brush _defaultAnswerColor;
        private int _questionNumber = 1;

        static readonly object _hasSentAnswerLock = new object();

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

            _defaultAnswerColor = option1.Background;

            _answerTimer = new DispatcherTimer();
            _answerTimer.Interval = TimeSpan.FromSeconds(1);
            _answerTimer.Tick += Timer_Tick;
        }

        private void LeaveGame(uint status)
        {
            if (status == 1)
            {
                _questionNumber++;
                var mainWindow = (MainWindow)Application.Current.MainWindow;

                mainWindow.MainFrame.Navigate(mainWindow.MainMenuPage);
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
        private async void checkHasSentAnswer(int questionNumber)
        {
            await Task.Delay(((int)_answerTimeout)*1000);

            lock (_hasSentAnswerLock)
            {
                if (questionNumber == _questionNumber)
                {
                    Communicator.CreateThreadForSend("", Constants.SUBMIT_WRONG_ANSWER_CODE);
                }
            }
        }

        public void handleGetQuestionResponse(string buffer)
        {
            GetQuestionResponse response = Deserializer.HandleGetQuestionResponse(buffer);

            Application.Current.Dispatcher.Invoke(() =>
            {
                checkHasSentAnswer(_questionNumber);

                if (response.answers == null || response.answers.Count < 4)
                {
                    lock (_hasSentAnswerLock)
                    {
                        _questionNumber++;
                    }
                    Communicator.CreateThreadForSend("", Constants.GET_GAME_RESULT_CODE);
                    var mainWindow = (MainWindow)Application.Current.MainWindow;
                    mainWindow.MainFrame.Navigate(mainWindow.AfterGamePage);
                    mainWindow.AfterGamePage.StartResultsUpdate();

                    return;
                }    

                _remainingTime = _answerTimeout;
                _answerTimer.Start();                

                // Displaying the question
                QuestionText.ClearValue(ContentProperty);
                QuestionText.Text = response.question;

                var shuffledAnswers = response.answers.ToList();
                Random rand = new Random();
                int n = shuffledAnswers.Count;

                while(n > 1)
                {
                    n--;
                    int k = rand.Next(n + 1);
                    var tempVal = shuffledAnswers[k];
                    shuffledAnswers[k] = shuffledAnswers[n];
                    shuffledAnswers[n] = tempVal;
                }

                // Displaying the options
                option1.Content = shuffledAnswers[0].Value;
                option1.Tag = shuffledAnswers[0].Key;

                option2.Content = shuffledAnswers[1].Value;
                option2.Tag = shuffledAnswers[1].Key;

                option3.Content = shuffledAnswers[2].Value;
                option3.Tag = shuffledAnswers[2].Key;

                option4.Content = shuffledAnswers[3].Value;
                option4.Tag = shuffledAnswers[3].Key;

                // Reseting the background colors
                Button[] answerButtons = { option1, option2, option3, option4 };
                foreach (Button button in answerButtons)
                {
                    button.Background = _defaultAnswerColor;
                    button.IsHitTestVisible = true;
                }
            });
        }

        public async void HandleSubmitAnswerResponse(string buffer)
        {
            SubmitAnswerResponse response = Deserializer.HandleSubmitAnswerResponse(buffer);

            lock (_hasSentAnswerLock)
            {
                _questionNumber++;
            }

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
            });

            await Task.Delay(2000);            

            Communicator.CreateThreadForSend("", Constants.GET_QUESTION_CODE);
        }

        public void LeaveButton_Click(object sender, EventArgs e)
        {
            _answerTimer.Stop();

            Communicator.CreateThreadForSend("", Constants.LEAVE_GAME_CODE);
        }

        public void SubmitAnswer_Click(object sender, EventArgs e)
        {
            Button answerButton = sender as Button;

            if (answerButton != null && answerButton.Tag != null)
            {
                _answerTimer.Stop();

                // Disable the buttons to prevent double clicking an answer
                Button[] answerButtons = { option1, option2, option3, option4 };
                foreach(Button button in answerButtons)
                {
                    button.IsHitTestVisible = false;
                }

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
