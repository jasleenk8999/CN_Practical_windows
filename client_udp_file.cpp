
#include <iostream>
#include <fstream>
#include <cstring>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

#define PORT 8080
#define SIZE 1024

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock;
    char buffer[SIZE + 10];

    sockaddr_in server;
    int len = sizeof(server);

    sock = socket(AF_INET, SOCK_DGRAM, 0);

    // Set timeout
    DWORD timeout = 1000;

    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO,
               (char*)&timeout, sizeof(timeout));

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);

    // Change to your server's IP address
    inet_pton(AF_INET, "192.168.0.102",
              &server.sin_addr);

    cout << "UDP FILE TRANSFER CLIENT\n";
    cout << "==============================\n";
    cout << "Server IP   : 192.168.0.102\n";
    cout << "Server Port : 8080\n";

    string filename;

    cout << "\nEnter file name/path: ";
    cin >> filename;

    ifstream file(filename, ios::binary | ios::ate);

    if (!file)
    {
        cout << "File not found!\n";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    long filesize = file.tellg();
    file.seekg(0);

    cout << "\nFile opened successfully.\n";
    cout << "File size: " << filesize << " bytes\n";

    // Send file name
    sendto(sock, filename.c_str(), filename.size(), 0,
           (sockaddr*)&server, len);

    recvfrom(sock, buffer, SIZE, 0, nullptr, nullptr);

    cout << "File name sent.\n";
    cout << "Server is ready.\n";

    // Send file size
    string size = to_string(filesize);

    sendto(sock, size.c_str(), size.size(), 0,
           (sockaddr*)&server, len);

    recvfrom(sock, buffer, SIZE, 0, nullptr, nullptr);

    cout << "File size acknowledged.\n";
    cout << "\nTransferring file...\n";

    unsigned int seq = 0;
    int sent = 0;

    while (sent < filesize)
    {
        file.read(buffer + 6, SIZE);
        int bytes = file.gcount();

        unsigned int s = htonl(seq);
        unsigned short b = htons(bytes);

        memcpy(buffer, &s, 4);
        memcpy(buffer + 4, &b, 2);

        bool acknowledged = false;

        while (!acknowledged)
        {
            sendto(sock, buffer, bytes + 6, 0,
                   (sockaddr*)&server, len);

            unsigned int ack;

            int n = recvfrom(sock, (char*)&ack, 4, 0,
                             nullptr, nullptr);

            if (n == 4 && ntohl(ack) == seq)
                acknowledged = true;
        }

        sent += bytes;
        seq++;
    }

    // Send end packet
    unsigned int s = htonl(seq);
    unsigned short b = 0;

    memcpy(buffer, &s, 4);
    memcpy(buffer + 4, &b, 2);

    bool done = false;

    while (!done)
    {
        sendto(sock, buffer, 6, 0,
               (sockaddr*)&server, len);

        unsigned int ack;

        int n = recvfrom(sock, (char*)&ack, 4, 0,
                         nullptr, nullptr);

        if (n == 4 && ntohl(ack) == seq)
            done = true;
    }

    cout << "Sent: " << sent << " / "
         << filesize << " bytes\n";

    cout << "\n==============================\n";
    cout << "     FILE TRANSFER SUCCESSFUL\n";
    cout << "==============================\n";

    cout << "File: " << filename << endl;
    cout << "Total bytes sent: " << sent << endl;

    file.close();
    closesocket(sock);
    WSACleanup();

    return 0;
}
