
#include <iostream>
#include <fstream>
#include <cstring>
#include <string>
#include <winsock2.h>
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

    sockaddr_in server, client;
    int len = sizeof(client);

    sock = socket(AF_INET, SOCK_DGRAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(sock, (sockaddr*)&server, sizeof(server));

    cout << "UDP FILE TRANSFER SERVER\n";
    cout << "==============================\n";
    cout << "Server started on port: " << PORT << endl;
    cout << "Waiting for client...\n";

    // Receive file name
    int n = recvfrom(sock, buffer, SIZE, 0,
                     (sockaddr*)&client, &len);

    string filename(buffer, n);

    cout << "\nFile requested: " << filename << endl;

    string output = "received_" + filename;

    ofstream file(output, ios::binary);

    sendto(sock, "NAME_OK", 7, 0,
           (sockaddr*)&client, len);

    // Receive file size
    n = recvfrom(sock, buffer, SIZE, 0,
                 (sockaddr*)&client, &len);

    buffer[n] = '\0';
    long filesize = stol(buffer);

    sendto(sock, "READY", 5, 0,
           (sockaddr*)&client, len);

    cout << "Saving received file as: " << output << endl;
    cout << "File size: " << filesize << " bytes" << endl;

    int received = 0;
    unsigned int expected = 0;

    while (true)
    {
        n = recvfrom(sock, buffer, sizeof(buffer), 0,
                     (sockaddr*)&client, &len);

        unsigned int seq;
        unsigned short bytes;

        memcpy(&seq, buffer, 4);
        memcpy(&bytes, buffer + 4, 2);

        seq = ntohl(seq);
        bytes = ntohs(bytes);

        if (seq == expected)
        {
            if (bytes > 0)
            {
                file.write(buffer + 6, bytes);
                received += bytes;
                expected++;
            }
            else
            {
                unsigned int ack = htonl(seq);

                sendto(sock, &ack, 4, 0,
                       (sockaddr*)&client, len);
                break;
            }
        }

        unsigned int ack = htonl(seq);

        sendto(sock, &ack, 4, 0,
               (sockaddr*)&client, len);
    }

    file.close();

    cout << "Received: " << received
         << " / " << filesize << " bytes\n";

    cout << "\n==============================\n";
    cout << "    FILE RECEIVED SUCCESSFULLY\n";
    cout << "==============================\n";

    cout << "Original file: " << filename << endl;
    cout << "Saved as: " << output << endl;
    cout << "Total bytes: " << received << endl;

    closesocket(sock);
    WSACleanup();

    return 0;
}
