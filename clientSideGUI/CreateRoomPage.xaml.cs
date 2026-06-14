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
    /// Interaction logic for CreateRoomPage.xaml
    /// </summary>
    public partial class CreateRoomPage : Page
    {        
        private Communicator Communicator
        {
            get
            {
                return ((MainWindow)Application.Current.MainWindow).Communicator;
            }
        }
        public CreateRoomPage()
        {
            InitializeComponent();
        }
        private void CreateRoomButton_Click(object sender, RoutedEventArgs e)
        {
            int maxPlayersCount = 0;
            int QuestionsCount = 0;
            int maxAnswerTime = 0;

            bool success = int.TryParse(MaxPLayersInput.Text, out maxPlayersCount) &&
                int.TryParse(QuestionsAnswerTimeInput.Text, out maxAnswerTime) &&
                int.TryParse(QuestionsAmountInput.Text, out QuestionsCount);

            if (!success)
            {
                MessageBox.Show("Invalid input");
                return;
            }

            string json = Serializer.SerializeCreateRoom(RoomNameInput.Text, maxPlayersCount, maxAnswerTime, QuestionsCount);
            Communicator.CreateThreadForSend(json, Constants.CREATE_ROOM_CODE);
            MessageBox.Show(json);
        }

        public void handleCreateRoomRequest(string buffer)
        {
            CreateRoomResponse response = Deserializer.HandleCreateRoomResponse(buffer);

            Application.Current.Dispatcher.Invoke(() =>
            {
                var mainWindow = (MainWindow)Application.Current.MainWindow;

                mainWindow.InRoomPage.setRoomId(response.roomId);

                mainWindow.MainFrame.Navigate(mainWindow.InRoomPage);
                mainWindow.InRoomPage.setKeepRefresh(true);
                mainWindow.InRoomPage.CreateRefreshingThread();
                mainWindow.InRoomPage.setIsAdmin(true);
                mainWindow.InRoomPage.showStartButton();
            });
        }

        private void BackButton_Click(object sender, RoutedEventArgs e)
        {
            var mainWindow = (MainWindow)Application.Current.MainWindow;

            mainWindow.MainFrame.Navigate(mainWindow.MainMenuPage);
        }
    }
}
