
#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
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

void receiveFile(SOCKET s, string name)
{
    string response = receiveLine(s);

    if (response == "ERROR")
    {
        cout << "File not found!\n";
        return;
    }

    long long size = stoll(response);

    ofstream file("received_" + name, ios::binary);

    if (!file)
    {
        cout << "Cannot create file!\n";
        return;
    }

    char buffer[SIZE];

    while (size > 0)
    {
        int n = recv(s, buffer,
                     (int)min(size, (long long)SIZE), 0);

        if (n <= 0)
        {
            cout << "Transfer failed!\n";
            file.close();
            return;
        }

        file.write(buffer, n);
        size -= n;
    }

    file.close();

    cout << "File received successfully!\n";
    cout << "Saved as received_" << name << endl;
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server{};

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(s, (sockaddr*)&server, sizeof(server)) == SOCKET_ERROR)
    {
        cout << "Connection failed!\n";
        closesocket(s);
        WSACleanup();
        return 1;
    }

    cout << "Connected to server!\n";

    int choice;

    while (true)
    {
        cout << "\n1. Audio File Transfer";
        cout << "\n2. Video File Transfer";
        cout << "\n3. Exit";
        cout << "\nEnter choice: ";

        cin >> choice;

        if (choice == 3)
        {
            sendLine(s, "EXIT");
            break;
        }

        if (choice == 1 || choice == 2)
        {
            string name;

            if (choice == 1)
                cout << "Enter audio filename: ";
            else
                cout << "Enter video filename: ";

            cin >> name;

            sendLine(s, name);
            receiveFile(s, name);
        }
        else
        {
            cout << "Invalid choice!\n";
        }
    }

    closesocket(s);
    WSACleanup();

    return 0;
}
