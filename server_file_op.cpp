
#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include <cstring>
#include <winsock2.h>
#include <ws2tcpip.h>

using namespace std;

#pragma comment(lib, "ws2_32.lib")

#define PORT 5050
#define BUFFER_SIZE 1024

void sendMsg(SOCKET s, string msg)
{
    msg += "\n";
    send(s, msg.c_str(), msg.size(), 0);
}

string receiveMsg(SOCKET s)
{
    string msg;
    char ch;

    while (recv(s, &ch, 1, 0) > 0 && ch != '\n')
        msg += ch;

    return msg;
}

void hello(SOCKET s)
{
    cout << "Client: " << receiveMsg(s) << endl;
    sendMsg(s, "Hello Client!");
}

void arithmetic(SOCKET s)
{
    string exp = receiveMsg(s);

    double a, b, result;
    char op;

    sscanf(exp.c_str(), "%lf %c %lf", &a, &op, &b);

    if (op == '+') result = a + b;
    else if (op == '-') result = a - b;
    else if (op == '*') result = a * b;
    else if (op == '/' && b != 0) result = a / b;
    else
    {
        sendMsg(s, "Invalid operation!");
        return;
    }

    sendMsg(s, "Result = " + to_string(result));
}

void trigonometry(SOCKET s)
{
    string req = receiveMsg(s);

    char fn[20];
    double angle, result;

    sscanf(req.c_str(), "%19s %lf", fn, &angle);

    angle = angle * 3.14159265358979323846 / 180;

    if (strcmp(fn, "sin") == 0) result = sin(angle);
    else if (strcmp(fn, "cos") == 0) result = cos(angle);
    else if (strcmp(fn, "tan") == 0) result = tan(angle);
    else
    {
        sendMsg(s, "Invalid function!");
        return;
    }

    sendMsg(s, "Result = " + to_string(result));
}

void fileTransfer(SOCKET s)
{
    string name = receiveMsg(s);

    ifstream file(name, ios::binary);

    if (!file)
    {
        sendMsg(s, "ERROR");
        return;
    }

    file.seekg(0, ios::end);
    int size = file.tellg();
    file.seekg(0, ios::beg);

    sendMsg(s, to_string(size));

    char buffer[BUFFER_SIZE];

    while (file.read(buffer, BUFFER_SIZE) || file.gcount() > 0)
    {
        int n = file.gcount();
        int sent = 0;

        while (sent < n)
        {
            int bytes = send(s, buffer + sent, n - sent, 0);

            if (bytes <= 0)
            {
                file.close();
                return;
            }

            sent += bytes;
        }
    }

    file.close();

    cout << "File sent successfully!\n";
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

    if (bind(server, (sockaddr*)&address, sizeof(address)) == SOCKET_ERROR)
    {
        cout << "Bind failed!\n";
        closesocket(server);
        WSACleanup();
        return 1;
    }

    listen(server, 5);

    cout << "Server waiting on port " << PORT << "...\n";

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
        string choice = receiveMsg(client);

        if (choice.empty() || choice == "5")
            break;

        if (choice == "1") hello(client);
        else if (choice == "2") fileTransfer(client);
        else if (choice == "3") arithmetic(client);
        else if (choice == "4") trigonometry(client);
        else sendMsg(client, "Invalid choice!");
    }

    cout << "Client disconnected!\n";

    closesocket(client);
    closesocket(server);

    WSACleanup();

    return 0;
}
