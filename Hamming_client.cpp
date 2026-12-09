#include <iostream>
#include <string>
#include <sstream>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

#define PORT 5000

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    cout << "Enter an ASCII character: ";
    string input;
    getline(cin, input);

    char ch = input[0];
    int ascii = (unsigned char)ch;

    int m = 8;
    int r = 4;
    int n = m + r;

    int data[8];

    // Convert ASCII into 8 bits
    for (int i = 0; i < m; i++)
    {
        data[i] = (ascii >> (7 - i)) & 1;
    }

    int hamming[13] = {0};

    int j = 0;

    // Insert data bits into non-parity positions
    for (int i = 1; i <= n; i++)
    {
        if ((i & (i - 1)) != 0)
        {
            hamming[i] = data[j];
            j++;
        }
    }

    // Calculate parity bits
    for (int i = 0; i < r; i++)
    {
        int pos = 1 << i;
        int parity = 0;

        for (int k = 1; k <= n; k++)
        {
            if ((pos & k) != 0)
            {
                parity ^= hamming[k];
            }
        }

        hamming[pos] = parity;
    }

    string codeword = "";

    for (int i = 1; i <= n; i++)
    {
        codeword += to_string(hamming[i]);
    }

    cout << "ASCII value: " << ascii << endl;

    cout << "Data bits: ";

    for (int i = 0; i < m; i++)
    {
        cout << data[i];
    }

    cout << endl;

    cout << "Hamming code: " << codeword << endl;

    int errorPos;

    cout << "Enter error position (0 for no error, 1-12 to flip): ";
    cin >> errorPos;

    if (errorPos < 0 || errorPos > 12)
    {
        cout << "Invalid error position";
        WSACleanup();
        return 0;
    }

    // Introduce error
    if (errorPos != 0)
    {
        int bit = errorPos - 1;

        codeword[bit] = (codeword[bit] == '0') ? '1' : '0';

        cout << "Codeword with error: " << codeword << endl;
    }

    // Create TCP socket
    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    if (connect(sock, (sockaddr*)&server, sizeof(server)) == SOCKET_ERROR)
    {
        cout << "Connection failed";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    // Send codeword
    string message = codeword + "\n";

    send(sock, message.c_str(), message.length(), 0);

    cout << "Codeword sent to server" << endl;

    // Receive server response
    char buffer[1024] = {0};

    int bytes = recv(sock, buffer, sizeof(buffer) - 1, 0);

    if (bytes > 0)
    {
        buffer[bytes] = '\0';
        cout << "Server response: " << buffer << endl;
    }

    closesocket(sock);
    WSACleanup();

    return 0;
}
