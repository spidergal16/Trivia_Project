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
        const int LOGIN_ID = 1;
        const int SIGNUP_ID = 2;
        private Communicator communicator;

        public MainWindow()
        {
            InitializeComponent();
            this.communicator = new Communicator();
        }

        private void LoginButton_Click(object sender, RoutedEventArgs e)
        {
            var data = new LoginData
            {
                Username = this.loginUsernameInput.Text,
                Password = this.loginPasswordInput.Text
            };

            string json = JsonSerializer.Serialize(data);
            communicator.CreateThreadForSend(json, LOGIN_ID);
            MessageBox.Show(json);
        }

        private void SignupButton_Click(object sender, RoutedEventArgs e)
        {
            var data = new SignupData
            {
                Username = this.signupUsernameInput.Text,
                Password = this.signupPasswordInput.Text,
                Email = this.signupEmailInput.Text
            };

            string json = JsonSerializer.Serialize(data);
            communicator.CreateThreadForSend(json, SIGNUP_ID);
            MessageBox.Show(json);
        }
    }

    public class LoginData
    {
        public string Username { get; set; }
        public string Password { get; set; }
    }

    public class SignupData
    {
        public string Username { get; set; }
        public string Password { get; set; }
        public string Email { get; set; }
    }
}



