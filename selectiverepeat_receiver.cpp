
#include <iostream>
#include <string>
#include <vector>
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

    int dropSeq;

    cout << "Enter frame number to drop (-1 for none): ";
    cin >> dropSeq;

    bool dropped = false;

    cout << "\nReceiver is waiting for sender...\n";

    char buffer[1024];

    int totalFrames = 0;
    int windowSize = 0;
    int base = 0;

    vector<bool> received;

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

        // Receive initial information.
        if (message.find("START|") == 0) {

            size_t pos = message.find('|', 6);

            totalFrames = stoi(message.substr(6, pos - 6));
            windowSize = stoi(message.substr(pos + 1));

            received.assign(totalFrames, false);

            cout << "\nTotal Frames: " << totalFrames;
            cout << "\nWindow Size: " << windowSize << endl;

            string ready = "READY";

            sendto(
                sock, ready.c_str(), ready.length(), 0,
                (sockaddr*)&client, clientSize
            );

            continue;
        }

        if (message == "END") {
            cout << "\nAll frames received successfully!\n";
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

        // Simulate loss of one frame.
        if (seq == dropSeq && !dropped) {

            cout << "Frame " << seq << " lost (simulated)!\n";

            dropped = true;
            continue;
        }

        // Check whether frame belongs to receive window.
        if (seq >= base && seq < base + windowSize &&
            seq < totalFrames) {

            if (!received[seq]) {

                received[seq] = true;

                cout << "Frame accepted and buffered!\n";

            }
            else {

                cout << "Duplicate frame received!\n";

            }

            // Send individual acknowledgement.
            string ack = "ACK|" + to_string(seq);

            sendto(
                sock, ack.c_str(), ack.length(), 0,
                (sockaddr*)&client, clientSize
            );

            cout << "Sending " << ack << endl;

            // Move receiver window forward
            // when consecutive frames are available.
            while (base < totalFrames && received[base]) {
                cout << "Frame " << base
                     << " delivered to upper layer!\n";
                base++;
            }

        }
        else if (seq < base && seq < totalFrames) {

            // Acknowledge an already delivered duplicate.
            string ack = "ACK|" + to_string(seq);

            sendto(
                sock, ack.c_str(), ack.length(), 0,
                (sockaddr*)&client, clientSize
            );

            cout << "Duplicate frame. Resending " << ack << endl;
        }
        else {

            cout << "Frame outside receive window. Discarded!\n";

        }
    }

    closesocket(sock);
    WSACleanup();

    return 0;
}