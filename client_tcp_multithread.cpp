
#include <iostream>
#include <cstring>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <thread>

using namespace std;

#pragma comment(lib, "ws2_32.lib")

#define PORT 8080

void sendMsg(SOCKET sock)
{
    char msg[1024];

    while (true)
    {
        cin.getline(msg, 1024);

        if (strcmp(msg, "exit") == 0)
            break;

        send(sock, msg, strlen(msg), 0);
    }
}

void receiveMsg(SOCKET sock)
{
    char msg[1024];

    while (true)
    {
        memset(msg, 0, sizeof(msg));

        int n = recv(sock, msg, sizeof(msg) - 1, 0);

        if (n <= 0)
            break;

        cout << "\nServer: " << msg << endl;
    }
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock;
    sockaddr_in address{};

    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock == INVALID_SOCKET)
    {
        cout << "Socket creation failed\n";
        WSACleanup();
        return 1;
    }

    address.sin_family = AF_INET;
    address.sin_port = htons(PORT);

    inet_pton(AF_INET, "127.0.0.1", &address.sin_addr);

    if (connect(sock, (sockaddr*)&address, sizeof(address)) == SOCKET_ERROR)
    {
        cout << "Connection failed\n";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    cout << "Connected to server!\n";

    thread t1(sendMsg, sock);
    thread t2(receiveMsg, sock);

    t1.join();

    shutdown(sock, SD_SEND);

    t2.join();

    closesocket(sock);

    WSACleanup();

    return 0;
}
