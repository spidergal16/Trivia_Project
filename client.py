import socket

SERVER_IP = "127.0.0.1"
SERVER_PORT = 3333

def main():
    msgToSend = "hello"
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

    try:
        sock.sendall(msgToSend.encode())
        server_msg = sock.recv(1024).decode()
    except Exception as e:
        print("Error server disconnected or other error: ", e)

    print(server_msg)

    sock.close()
    
if __name__ == "__main__":
    main()