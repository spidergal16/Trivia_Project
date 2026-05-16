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
        const int CREATE_ROOM_ID = Constants.CREATE_ROOM_CODE;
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
                int.TryParse(QuestionsAmountInput.Text, out maxPlayersCount);

            if (!success)
            {
                MessageBox.Show("Invalid input");
                return;
            }

            string json = Serializer.SerializeCreateRoom(RoomNameInput.Text, maxPlayersCount, maxAnswerTime, QuestionsCount);
            Communicator.CreateThreadForSend(json, CREATE_ROOM_ID);
            MessageBox.Show(json);
        }

        public void handleCreateRoomRequest(string buffer)
        {
            var mainWindow = (MainWindow)Application.Current.MainWindow;
            var roomPage = mainWindow.MainFrame.Content as InRoomScreen;
            NavigationService.Navigate(roomPage);
        }

        private void BackButton_Click(object sender, RoutedEventArgs e)
        {
            var mainWindow = (MainWindow)Application.Current.MainWindow;
            var mainMenuPage = mainWindow.MainFrame.Content as MainMenu;
            NavigationService.Navigate(mainMenuPage);
        }
    }
}
