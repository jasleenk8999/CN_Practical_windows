
#include <iostream>
#include <string>
#include <winsock2.h>

using namespace std;

#pragma comment(lib, "ws2_32.lib")

#define PORT 5000

string calculateRemainder(string bits, string generator)
{
    string data = bits;

    for (int i = 0; i <= data.length() - generator.length(); i++)
    {
        if (data[i] == '1')
        {
            for (int j = 0; j < generator.length(); j++)
            {
                data[i + j] =
                    (data[i + j] == generator[j]) ? '0' : '1';
            }
        }
    }

    return data.substr(data.length() - generator.length() + 1);
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));

    listen(serverSocket, 1);

    cout << "Server waiting for client..." << endl;

    SOCKET clientSocket = accept(serverSocket, NULL, NULL);

    cout << "Client connected" << endl;

    char buffer[1024] = {0};

    int bytesReceived = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);

    if (bytesReceived <= 0)
    {
        closesocket(clientSocket);
        closesocket(serverSocket);
        WSACleanup();
        return 0;
    }

    string received(buffer, bytesReceived);

    // Remove newline if present
    while (!received.empty() &&
           (received.back() == '\n' || received.back() == '\r'))
    {
        received.pop_back();
    }

    if (received.length() != 16)
    {
        string msg = "Invalid codeword length\n";
        send(clientSocket, msg.c_str(), msg.length(), 0);

        closesocket(clientSocket);
        closesocket(serverSocket);
        WSACleanup();
        return 0;
    }

    for (int i = 0; i < received.length(); i++)
    {
        if (received[i] != '0' && received[i] != '1')
        {
            string msg = "Invalid codeword\n";
            send(clientSocket, msg.c_str(), msg.length(), 0);

            closesocket(clientSocket);
            closesocket(serverSocket);
            WSACleanup();
            return 0;
        }
    }

    string generator = "100000111";

    cout << "Received codeword: " << received << endl;

    string remainder = calculateRemainder(received, generator);

    cout << "CRC remainder: " << remainder << endl;

    if (remainder == "00000000")
    {
        cout << "No error detected" << endl;

        string dataBits = received.substr(0, 8);

        int ascii = stoi(dataBits, nullptr, 2);

        char ch = (char)ascii;

        cout << "Recovered data bits: " << dataBits << endl;
        cout << "ASCII value: " << ascii << endl;
        cout << "Recovered character: " << ch << endl;

        string msg = "CRC verification successful. Received: ";
        msg += ch;
        msg += "\n";

        send(clientSocket, msg.c_str(), msg.length(), 0);
    }
    else
    {
        cout << "Error detected in received data" << endl;

        string msg = "CRC verification failed. Error detected\n";
        send(clientSocket, msg.c_str(), msg.length(), 0);
    }

    closesocket(clientSocket);
    closesocket(serverSocket);

    WSACleanup();

    return 0;
}
