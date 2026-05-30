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
    /// Interaction logic for InRoomScreen.xaml
    /// </summary>
    public partial class InRoomScreen : Page
    {
        private uint _roomId;
        private bool _keepRefresh;
        private Communicator Communicator
        {
            get
            {
                return ((MainWindow)Application.Current.MainWindow).Communicator;
            }
        }
        public InRoomScreen()
        {
            InitializeComponent();
        }
		private void BackButton_Click(object sender, RoutedEventArgs e)
		{
            _keepRefresh = false;

			var mainWindow = (MainWindow)Application.Current.MainWindow;

			NavigationService.Navigate(mainWindow.MainMenuPage);
		}

        public void handleGetPlayersResponse(string buffer)
        {
            GetPlayersInRoomResponse response = Deserializer.HandleGetPlayersInRoomResponse(buffer);

            Application.Current.Dispatcher.Invoke(() =>
            {
                ConnectedPlayersList.Items.Clear();                

                foreach (string player in response.room)
                {                    
                    if (player != null)
                    {
                        ConnectedPlayersList.Items.Add(player);
                    }
                }
            });
        }

        public void CreateRefreshingThread()
        {
            Thread refreshThread = new Thread(() => RefreshPlayersList());
            refreshThread.IsBackground = true;
            refreshThread.Start();
        }

        public void setKeepRefresh(bool keepRefresh)
        {
            this._keepRefresh = keepRefresh;
        }
        public void setRoomId(uint roomId)
        {
            this._roomId = roomId;
        }

        private void RefreshPlayersList()
        {
            while (_keepRefresh)
            {
                if (Application.Current == null || Application.Current.Dispatcher.HasShutdownStarted)
                {
                    break;
                }

                Application.Current.Dispatcher.Invoke(() =>
                {
                    string json = Serializer.SerializeGetPlayersInRoom(_roomId);
                    Communicator.CreateThreadForSend(json, Constants.GET_PLAYERS_IN_ROOM_CODE);

                });

                Thread.Sleep(3000);
            }
        }
    }
}
