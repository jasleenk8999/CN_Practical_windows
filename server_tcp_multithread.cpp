
#include <iostream>
#include <cstring>
#include <winsock2.h>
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

        cout << "\nClient: " << msg << endl;
    }
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSock, clientSock;
    sockaddr_in address{};

    serverSock = socket(AF_INET, SOCK_STREAM, 0);

    if (serverSock == INVALID_SOCKET)
    {
        cout << "Socket failed\n";
        WSACleanup();
        return 1;
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(serverSock, (sockaddr*)&address, sizeof(address)) == SOCKET_ERROR)
    {
        cout << "Bind failed\n";
        closesocket(serverSock);
        WSACleanup();
        return 1;
    }

    if (listen(serverSock, 1) == SOCKET_ERROR)
    {
        cout << "Listen failed\n";
        closesocket(serverSock);
        WSACleanup();
        return 1;
    }

    cout << "Waiting for client...\n";

    clientSock = accept(serverSock, NULL, NULL);

    if (clientSock == INVALID_SOCKET)
    {
        cout << "Accept failed\n";
        closesocket(serverSock);
        WSACleanup();
        return 1;
    }

    cout << "Client connected!\n";

    thread t1(sendMsg, clientSock);
    thread t2(receiveMsg, clientSock);

    t1.join();

    shutdown(clientSock, SD_SEND);

    t2.join();

    closesocket(clientSock);
    closesocket(serverSock);

    WSACleanup();

    return 0;
}
