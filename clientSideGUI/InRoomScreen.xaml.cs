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
            this.setKeepRefresh(false);
            var mainWindow = (MainWindow)Application.Current.MainWindow;

			NavigationService.Navigate(mainWindow.MainMenuPage);            
		}

        public void setKeepRefresh(bool keepRefresh)
        {
            this._keepRefresh = keepRefresh;
        }

        public void CreateRefreshingThread()
        {
            Thread refreshThread = new Thread(() => RefreshRoom());
            refreshThread.Start();
        }

        private void RefreshRoom()
        {
            while (_keepRefresh)
            {
                Communicator.CreateThreadForSend("", Constants.GET_PLAYERS_IN_ROOM_CODE);
                Communicator.CreateThreadForSend("", Constants.GET_ROOM_STATE_REQUEST);
                Thread.Sleep(3000);
            }
        }
    }
}
