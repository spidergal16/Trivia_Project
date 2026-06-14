using System.Text;
using System.Text.Json;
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
    /// Interaction logic for MainWindow.xaml
    /// </summary>
    /// 
    public partial class MainWindow : Window
    {
        public Communicator Communicator { get; private set; }
        public LoginAndSignup LoginAndSignupPage { get; private set; }
        public MainMenu MainMenuPage { get; private set; }        
        public PersonalStatisticsScreen PersonalStatisticsPage { get; private set; }
        public CreateRoomPage CreateRoomPage { get; private set; }
        public StatisticsScreen StatisticsPage { get; private set; }
        public JoinRoom JoinRoomPage { get; private set; }     
        public HighScoresScreen HighScoresPage { get; private set; }
        public InRoomScreen InRoomPage { get; private set; }

        public GameScreen GameScreen { get; private set; }

        public AfterGamePage AfterGamePage { get; private set; }

        public MainWindow()
        {
            InitializeComponent();

            this.Communicator = new Communicator();

            LoginAndSignupPage = new LoginAndSignup();
            MainMenuPage = new MainMenu();
            PersonalStatisticsPage = new PersonalStatisticsScreen();
            CreateRoomPage = new CreateRoomPage();
            StatisticsPage = new StatisticsScreen();
            JoinRoomPage = new JoinRoom();
            HighScoresPage = new HighScoresScreen();
            InRoomPage = new InRoomScreen();
            GameScreen = new GameScreen();
            AfterGamePage = new AfterGamePage();

            MainFrame.Navigate(LoginAndSignupPage);
        }
    }
}



