import socket
import threading
import json

SERVER_IP = "127.0.0.1"
SERVER_PORT = 8826
CS_PORT = 8827

LOGIN_CODE = 102
SIGN_UP_CODE = 103

cs_sock = None

def buildMsg(msg, code):
    buffer = turnIntToBytes(code, 1) + turnIntToBytes(len(msg), 4) + msg.encode()
    return buffer

def turnIntToBytes(num, bytes):
    return num.to_bytes(bytes, byteorder='big')

def buildSignUpMsg():
    username = input("enter username: ")
    password = input("enter password: ")
    mail = input("enter your gmail: ")

    template = '{"username": "' + username + '", "password": "' + password + '", "email": "' + mail + '"}'
    return buildMsg(template, SIGN_UP_CODE)

def buildLoginMsg():
    username = input("enter username: ")
    password = input("enter password: ")

    template = '{"username": "' + username + '", "password": "' + password + '"}'
    return buildMsg(template, LOGIN_CODE)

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

def sendMsgToServer():
    serverMsg = ""
    sock = None

    cs_thread = threading.Thread(target=communicateWithCs)

    cs_thread.daemon = True
    cs_thread.start()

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
            sock.sendall(msgToSend)
            msgCodeBytes = sock.recv(1)
            msgCode = int.from_bytes(msgCodeBytes, byteorder='big')

            msgLengthBytes = sock.recv(4)
            msgLength = int.from_bytes(msgLengthBytes, byteorder='big')

            serverMsgBytes = sock.recv(msgLength)
            serverMsg = serverMsgBytes.decode()
            print(msgCode)
            print(msgLength)
            print(serverMsg)

            if cs_sock is not None:
                msgToCs = msgCodeBytes + msgLengthBytes + serverMsgBytes
                cs_sock.sendall(msgToCs)
                cs_sock.close()
                cs_sock = None

        except Exception as e:
            print("Error server disconnected or other error: ", e)

def communicateWithCs():
    server_sock = None

    # Set up server socket
    try:
        server_sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    except Exception as e:
        print("Error while trying to create the socket: ", e)

    # Bind the server sock to the address
    server_address = (SERVER_IP, CS_PORT)
    server_sock.bind(server_address)
    server_sock.listen(1)

    while True:
        # Accept a client
        cs_sock, client_addr = server_sock.accept()

        # Receive the data from the client, and parse it
        data_code_bytes = cs_sock.recv(4)
        data_len_bytes = cs_sock.recv(4)

        data_code = int.from_bytes(data_code_bytes, byteorder='big')
        data_len = int.from_bytes(data_len_bytes, byteorder='big')

        data_content_bytes = cs_sock.recv(data_len)
        data_content = data_content_bytes.decode()

        print("Code:", data_code, "\nLength:", data_len, "\nContent:", data_content)
        buffer = data_code_bytes + data_len_bytes + data_content_bytes

def main():
    serverMsg = ""
    sock = None

    cs_thread = threading.Thread(target=communicateWithCs)

    cs_thread.daemon = True
    cs_thread.start()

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
            sock.sendall(msgToSend)
            msgCodeBytes = sock.recv(1)
            msgCode = int.from_bytes(msgCodeBytes, byteorder='big')

            msgLengthBytes = sock.recv(4)
            msgLength = int.from_bytes(msgLengthBytes, byteorder='big')

            serverMsgBytes = sock.recv(msgLength)
            serverMsg = serverMsgBytes.decode()
            print(msgCode)
            print(msgLength)
            print(serverMsg)

            if cs_sock is not None:
                msgToCs = msgCodeBytes + msgLengthBytes + serverMsgBytes
                cs_sock.sendall(msgToCs)
                cs_sock.close()
                cs_sock = None

        except Exception as e:
            print("Error server disconnected or other error: ", e)

    sock.close()
if __name__ == "__main__":
    main()
