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
    /// Interaction logic for LoginAndSignup.xaml
    /// </summary>
    public partial class LoginAndSignup : Page
    {
        private Communicator Communicator
        {
            get
            {
                return ((MainWindow)Application.Current.MainWindow).Communicator;
            }
        }

        public LoginAndSignup()
        {
            InitializeComponent();
        }

        private void LoginButton_Click(object sender, RoutedEventArgs e)
        {
            string json = Serializer.SerializeLogin(loginUsernameInput.Text, loginPasswordInput.Text);
            Communicator.CreateThreadForSend(json, Constants.LOGIN_CODE);
            MessageBox.Show(json);
        }

        private void SignupButton_Click(object sender, RoutedEventArgs e)
        {
            string json = Serializer.SerializeSignup(signupUsernameInput.Text, signupPasswordInput.Text, signupEmailInput.Text);
            Communicator.CreateThreadForSend(json, Constants.SIGNUP_CODE);
            MessageBox.Show(json);
        }
        public void handleSignupResponse(string buffer)
        {
            SignupResponse response = Deserializer.HandleSignupResponse(buffer);
            //MessageBox.Show(response.status);
        }

        public void handleLoginResponse(string buffer)
        {
            LoginResponse response = Deserializer.HandleLoginResponse(buffer);
            if(response.status == 1)
            {
                MessageBox.Show("success");
                var mainWindow = (MainWindow)Application.Current.MainWindow;
                NavigationService.Navigate(mainWindow.MainMenuPage);
            }
            else if(response.status == 0)
            {
                MessageBox.Show("invalid user");
            }
        }
    }
}
