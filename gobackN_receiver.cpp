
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

    int expectedSeq = 0;

    // Select a frame to lose for demonstration.
    int dropSeq;
    cout << "Enter frame number to drop (-1 for none): ";
    cin >> dropSeq;

    bool dropped = false;

    cout << "\nReceiver is waiting for frames...\n";

    char buffer[1024];

    while (true) {

        int clientSize = sizeof(client);

        int bytes = recvfrom(
            sock, buffer, sizeof(buffer) - 1, 0,
            (sockaddr*)&client, &clientSize
        );

        if (bytes <= 0)
            continue;

        buffer[bytes] = '\0';

        string message = buffer;

        if (message == "END") {
            cout << "\nTransmission completed!\n";
            break;
        }

        // Extract sequence number and data.
        size_t first = message.find('|');
        size_t second = message.find('|', first + 1);

        if (first == string::npos || second == string::npos)
            continue;

        int seq = stoi(message.substr(first + 1,
                                      second - first - 1));

        string data = message.substr(second + 1);

        cout << "\nReceived Frame: " << seq;
        cout << "\nData: " << data << endl;

        // Simulate loss of one selected frame.
        if (seq == dropSeq && !dropped) {
            cout << "Frame " << seq << " lost (simulated)!\n";
            dropped = true;
            continue;
        }

        if (seq == expectedSeq) {

            cout << "Frame accepted!\n";
            expectedSeq++;

        }
        else {

            cout << "Out of order frame. Discarded!\n";

        }

        // Send cumulative ACK.
        string ack = "ACK|" + to_string(expectedSeq);

        sendto(
            sock, ack.c_str(), ack.length(), 0,
            (sockaddr*)&client, clientSize
        );

        cout << "Sending " << ack << endl;
    }

    closesocket(sock);
    WSACleanup();

    return 0;
}