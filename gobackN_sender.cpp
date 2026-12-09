
#include <iostream>
#include <string>
#include <vector>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

void sendFrame(
    SOCKET sock,
    sockaddr_in receiver,
    int seq,
    string data
) {

    string message = "DATA|" + to_string(seq) + "|" + data;

    sendto(
        sock, message.c_str(), message.length(), 0,
        (sockaddr*)&receiver, sizeof(receiver)
    );

    cout << "Sending Frame: " << seq
         << " | Data: " << data << endl;
}

int main() {

    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0);

    // Set timeout to 3 seconds.
    int timeout = 3000;

    setsockopt(
        sock, SOL_SOCKET, SO_RCVTIMEO,
        (char*)&timeout, sizeof(timeout)
    );

    sockaddr_in receiver;

    receiver.sin_family = AF_INET;
    receiver.sin_port = htons(5000);

    string ip;

    cout << "Enter receiver IP address: ";
    cin >> ip;

    receiver.sin_addr.s_addr = inet_addr(ip.c_str());

    int n, windowSize;

    cout << "Enter number of frames: ";
    cin >> n;

    cout << "Enter window size: ";
    cin >> windowSize;

    if (n <= 0 || windowSize <= 0) {
        cout << "Invalid input!\n";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    vector<string> frames(n);

    cin.ignore();

    for (int i = 0; i < n; i++) {
        cout << "Enter data for Frame " << i << ": ";
        getline(cin, frames[i]);
    }

    int base = 0;
    int nextSeq = 0;

    int retries = 0;
    const int MAX_RETRIES = 10;

    while (base < n) {

        // Send frames within the current window.
        while (nextSeq < base + windowSize && nextSeq < n) {

            sendFrame(sock, receiver, nextSeq, frames[nextSeq]);

            nextSeq++;
        }

        char buffer[100];

        sockaddr_in server;
        int serverSize = sizeof(server);

        int bytes = recvfrom(
            sock, buffer, sizeof(buffer) - 1, 0,
            (sockaddr*)&server, &serverSize
        );

        if (bytes == SOCKET_ERROR) {

            cout << "\nTimeout! No ACK received.\n";
            cout << "Go-Back-N: Retransmitting outstanding frames!\n\n";

            retries++;

            if (retries >= MAX_RETRIES) {
                cout << "Maximum retries reached. Transmission failed!\n";
                closesocket(sock);
                WSACleanup();
                return 1;
            }

            // Retransmit every unacknowledged frame.
            for (int i = base; i < nextSeq; i++) {
                sendFrame(sock, receiver, i, frames[i]);
            }

        }
        else {

            buffer[bytes] = '\0';

            string ack = buffer;

            cout << "\nReceived: " << ack << endl;

            size_t pos = ack.find('|');

            if (pos != string::npos && ack.substr(0, pos) == "ACK") {

                int ackNo = stoi(ack.substr(pos + 1));

                if (ackNo > base && ackNo <= nextSeq) {

                    base = ackNo;

                    retries = 0;

                    cout << "Window moved forward!\n";
                    cout << "Next expected frame: " << base << endl;

                }
                else {
                    cout << "Duplicate ACK received!\n";
                }
            }
        }
    }

    string endMessage = "END";

    sendto(
        sock, endMessage.c_str(), endMessage.length(), 0,
        (sockaddr*)&receiver, sizeof(receiver)
    );

    cout << "\nAll frames transmitted successfully!\n";

    closesocket(sock);
    WSACleanup();

    return 0;
}