#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in server, client;
    server.sin_family = AF_INET;
    server.sin_port = htons(5000);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(sock, (sockaddr*)&server, sizeof(server));

    cout << "Receiver is waiting for frames...\n";

    int expectedSeq = 0;
    char buffer[100];

    while (true) {
        int clientSize = sizeof(client);

        int bytes = recvfrom(sock, buffer, sizeof(buffer) - 1, 0,
            (sockaddr*)&client, &clientSize);

        if (bytes <= 0)
            continue;

        buffer[bytes] = '\0';

        string message = buffer;

        if (message == "END") {
            cout << "Transmission completed!\n";
            break;
        }

        int seq = message[0] - '0';
        string data = message.substr(1);

        cout << "\nReceived Frame: " << seq;
        cout << "\nData: " << data << endl;

        if (seq == expectedSeq) {
            cout << "New frame accepted!\n";
            expectedSeq = 1 - expectedSeq;
        }
        else {
            cout << "Duplicate frame received!\n";
        }

        int ack = expectedSeq;

        string ackMessage = "ACK" + to_string(ack);

        sendto(sock, ackMessage.c_str(), ackMessage.length(), 0,
            (sockaddr*)&client, clientSize);

        cout << "Sending " << ackMessage << endl;
    }

    closesocket(sock);
    WSACleanup();

    return 0;
}