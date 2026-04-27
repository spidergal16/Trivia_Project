import socket
import json

SERVER_IP = "127.0.0.1"
SERVER_PORT = 8826

LOGIN_CODE = 2
SIGN_UP_CODE = 3

def buildMsg(msg):
    buffer = turnIntToBytes(LOGIN_CODE, 1) + "" + turnIntToBytes(len(msg), 4) + msg
    return buffer

def turnIntToBytes(num, bytes):
    return num.to_bytes(bytes, byteorder='big')

def buildSignUpMsg():
    username = input("enter username: ")
    password = input("enter password: ")
    mail = input("enter your gmail: ")

    template = '{username: "' + username + '", password: "' + password + '", mail: ' + mail + '}'
    return buildMsg(template)

def buildLoginMsg():
    username = input("enter username: ")
    password = input("enter password: ")

    template = '{username: "' + username + '", password: "' + password + '"}'
    return buildMsg(template)

def showMenu():
    print("1 - signup")
    print("2 - login")
    choice = 0

    try:
        choice = int(input("enter your choice: "))
    except Exception as e:
        print("invalid choice: ", e)

    if choice == 1:
        return buildSignUpMsg()
    elif choice == 2:
        return buildLoginMsg()
    else:
        return None

def main():
    username = ""
    password = ""
    msgToSend = ""
    serverMsg = ""
    sock = None

    # Create a TCP/IP socket
    try:
        sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    except Exception as e:
        print("Error while trying to create the socket: ", e)

    # Connect to the server
    server_address = (SERVER_IP, SERVER_PORT)
    try:
        sock.connect(server_address)
    except Exception as e:
        print("Error while trying to connect to the server: ", e)

    while msgToSend != None:
        msgToSend = showMenu()
        try:
            sock.sendall(msgToSend.encode())
            msgCode = sock.recv(1).decode()
            msgLength = sock.recv(4).decode()
            serverMsg = sock.recv(int(msgLength)).decode()
            print(msgCode)
            print(msgLength)
            print(serverMsg)
        except Exception as e:
            print("Error server disconnected or other error: ", e)

    sock.close()
if __name__ == "__main__":
    main()