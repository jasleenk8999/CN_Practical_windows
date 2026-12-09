
#include <iostream>
#include <fstream>
#include <string>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

#define PORT 5050
#define SIZE 1024

void sendLine(SOCKET s, string msg)
{
    msg += "\n";
    send(s, msg.c_str(), msg.size(), 0);
}

string receiveLine(SOCKET s)
{
    string msg;
    char ch;

    while (recv(s, &ch, 1, 0) > 0 && ch != '\n')
        msg += ch;

    return msg;
}

void sendFile(SOCKET s, string name)
{
    ifstream file(name, ios::binary);

    if (!file)
    {
        sendLine(s, "ERROR");
        cout << "File not found!\n";
        return;
    }

    file.seekg(0, ios::end);
    long long size = file.tellg();
    file.seekg(0, ios::beg);

    sendLine(s, to_string(size));

    char buffer[SIZE];

    while (file.read(buffer, SIZE) || file.gcount() > 0)
    {
        int n = file.gcount();
        int sent = 0;

        while (sent < n)
        {
            int bytes = send(s, buffer + sent, n - sent, 0);

            if (bytes <= 0)
                return;

            sent += bytes;
        }
    }

    cout << "File sent: " << name << endl;
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET server = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in address{};

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (server == INVALID_SOCKET)
    {
        cout << "Socket creation failed!\n";
        WSACleanup();
        return 1;
    }

    if (bind(server, (sockaddr*)&address, sizeof(address)) == SOCKET_ERROR)
    {
        cout << "Bind failed!\n";
        closesocket(server);
        WSACleanup();
        return 1;
    }

    listen(server, 5);

    cout << "Server waiting...\n";

    SOCKET client = accept(server, NULL, NULL);

    if (client == INVALID_SOCKET)
    {
        cout << "Accept failed!\n";
        closesocket(server);
        WSACleanup();
        return 1;
    }

    cout << "Client connected!\n";

    while (true)
    {
        string name = receiveLine(client);

        if (name.empty() || name == "EXIT")
            break;

        sendFile(client, name);
    }

    cout << "Client disconnected!\n";

    closesocket(client);
    closesocket(server);
    WSACleanup();

    return 0;
}
