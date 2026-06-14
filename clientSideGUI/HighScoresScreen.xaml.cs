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
    /// Interaction logic for HighScoresScreen.xaml
    /// </summary>
    public partial class HighScoresScreen : Page
    {
        public HighScoresScreen()
        {
            InitializeComponent();
        }
        private void BackButton_Click(object sender, RoutedEventArgs e)
        {
            var mainWindow = (MainWindow)Application.Current.MainWindow;

            mainWindow.MainFrame.Navigate(mainWindow.MainMenuPage);
        }

        public void showHighScores(HighScoreResponse response)
        {
            BestScores.Items.Clear();

            foreach (string user in response.statistics)
            {
                BestScores.Items.Add(user);
            }
        }
    }
}
