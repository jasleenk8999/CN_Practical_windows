#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0);

    // Set timeout of 3 seconds
    int timeout = 3000;

    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO,
        (char*)&timeout, sizeof(timeout));

    sockaddr_in receiver;
    receiver.sin_family = AF_INET;
    receiver.sin_port = htons(5000);

    string ip;

    cout << "Enter receiver IP address: ";
    cin >> ip;

    receiver.sin_addr.s_addr = inet_addr(ip.c_str());
    int n;
    cout << "Enter number of frames: ";
    cin >> n;

    int seq = 0;

    cin.ignore();

    for (int i = 1; i <= n; i++) {

        string data;

        cout << "\nEnter data for Frame " << i << ": ";
        getline(cin, data);

        string message = to_string(seq) + data;

        int attempts = 0;
        bool acknowledged = false;

        while (attempts < 5 && !acknowledged) {

            cout << "\nSending Frame " << seq << endl;

            sendto(sock, message.c_str(), message.length(), 0,
                (sockaddr*)&receiver, sizeof(receiver));

            char buffer[100];

            sockaddr_in server;
            int serverSize = sizeof(server);

            int bytes = recvfrom(sock, buffer, sizeof(buffer) - 1, 0,
                (sockaddr*)&server, &serverSize);

            if (bytes == SOCKET_ERROR) {
                cout << "Timeout! ACK not received.\n";
                cout << "Retransmitting Frame " << seq << endl;
                attempts++;
            }
            else {
                buffer[bytes] = '\0';

                string ack = buffer;

                cout << "Received: " << ack << endl;

                if (ack == "ACK" + to_string(1 - seq)) {
                    cout << "Frame transmitted successfully!\n";
                    acknowledged = true;
                }
                else {
                    cout << "Incorrect ACK received. Retrying...\n";
                    attempts++;
                }
            }
        }

        if (!acknowledged) {
            cout << "Maximum retries reached. Transmission failed!\n";
            closesocket(sock);
            WSACleanup();
            return 1;
        }

        // Change sequence number after receiving correct ACK
        seq = 1 - seq;
    }

    string endMessage = "END";

    sendto(sock, endMessage.c_str(), endMessage.length(), 0,
        (sockaddr*)&receiver, sizeof(receiver));

    cout << "\nAll frames transmitted successfully!\n";

    closesocket(sock);
    WSACleanup();

    return 0;
}