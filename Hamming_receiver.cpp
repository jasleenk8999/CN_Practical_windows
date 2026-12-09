
#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

#define PORT 5000

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    // Create server socket
    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    bind(serverSocket, (sockaddr*)&server, sizeof(server));

    // Listen for client
    listen(serverSocket, 1);

    cout << "Server waiting for client..." << endl;

    // Accept client connection
    SOCKET clientSocket = accept(serverSocket, NULL, NULL);

    cout << "Client connected" << endl;

    // Receive codeword
    char buffer[1024] = {0};

    int bytes = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);

    if (bytes <= 0)
    {
        closesocket(clientSocket);
        closesocket(serverSocket);
        WSACleanup();
        return 0;
    }

    buffer[bytes] = '\0';

    string received(buffer);

    // Remove newline
    if (!received.empty() && received.back() == '\n')
        received.pop_back();

    if (!received.empty() && received.back() == '\r')
        received.pop_back();

    // Validate length
    if (received.length() != 12)
    {
        string msg = "Invalid Hamming code length\n";
        send(clientSocket, msg.c_str(), msg.length(), 0);

        closesocket(clientSocket);
        closesocket(serverSocket);
        WSACleanup();
        return 0;
    }

    int hamming[13] = {0};

    // Convert received string into integer bits
    for (int i = 1; i <= 12; i++)
    {
        char bit = received[i - 1];

        if (bit != '0' && bit != '1')
        {
            string msg = "Invalid codeword\n";
            send(clientSocket, msg.c_str(), msg.length(), 0);

            closesocket(clientSocket);
            closesocket(serverSocket);
            WSACleanup();
            return 0;
        }

        hamming[i] = bit - '0';
    }

    cout << "Received codeword: " << received << endl;

    // Calculate syndrome to detect error
    int errorPos = 0;

    for (int i = 0; i < 4; i++)
    {
        int pos = 1 << i;
        int parity = 0;

        for (int k = 1; k <= 12; k++)
        {
            if ((pos & k) != 0)
            {
                parity ^= hamming[k];
            }
        }

        if (parity == 1)
        {
            errorPos += pos;
        }
    }

    // Detect and correct error
    if (errorPos == 0)
    {
        cout << "No error detected" << endl;
    }
    else if (errorPos <= 12)
    {
        cout << "Error detected at position: " << errorPos << endl;

        hamming[errorPos] ^= 1;

        cout << "Corrected codeword: ";

        for (int i = 1; i <= 12; i++)
        {
            cout << hamming[i];
        }

        cout << endl;
    }
    else
    {
        string msg = "Invalid syndrome\n";
        send(clientSocket, msg.c_str(), msg.length(), 0);

        closesocket(clientSocket);
        closesocket(serverSocket);
        WSACleanup();
        return 0;
    }

    // Recover original ASCII value
    int recoveredAscii = 0;

    string dataBits = "";

    for (int i = 1; i <= 12; i++)
    {
        if ((i & (i - 1)) != 0)
        {
            dataBits += to_string(hamming[i]);

            recoveredAscii =
                (recoveredAscii << 1) | hamming[i];
        }
    }

    char recoveredChar = (char)recoveredAscii;

    cout << "Recovered data bits: " << dataBits << endl;
    cout << "Recovered ASCII value: " << recoveredAscii << endl;
    cout << "Recovered character: " << recoveredChar << endl;

    // Send response to client
    string response =
        "Hamming verification complete. Recovered character: ";

    response += recoveredChar;
    response += "\n";

    send(clientSocket, response.c_str(), response.length(), 0);

    // Close sockets
    closesocket(clientSocket);
    closesocket(serverSocket);

    WSACleanup();

    return 0;
}
