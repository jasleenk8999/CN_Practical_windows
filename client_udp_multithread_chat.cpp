
#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <string>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

volatile LONG running = 1;

// Function to receive messages
DWORD WINAPI receiveMessages(LPVOID param) {

    SOCKET sock = *(SOCKET*)param;

    char buffer[1024];

    while (InterlockedCompareExchange(&running, 1, 1)) {

        fd_set readfds;
        FD_ZERO(&readfds);
        FD_SET(sock, &readfds);

        timeval timeout;
        timeout.tv_sec = 1;
        timeout.tv_usec = 0;

        int ready = select(0, &readfds, NULL, NULL, &timeout);

        if (ready == SOCKET_ERROR) {
            break;
        }

        if (ready == 0) {
            continue;
        }

        sockaddr_in sender;
        int senderSize = sizeof(sender);

        int bytes = recvfrom(
            sock,
            buffer,
            sizeof(buffer),
            0,
            (sockaddr*)&sender,
            &senderSize
        );

        if (bytes == SOCKET_ERROR) {
            if (InterlockedCompareExchange(&running, 1, 1))
                cout << "\nReceive error.\n";
            break;
        }

        string message(buffer, bytes);

        cout << "\nServer: " << message << endl;

        if (message == "/exit") {
            cout << "Server requested to leave.\n";
        }

        cout << "You: " << flush;
    }

    return 0;
}

int main() {

    WSADATA wsa;
    SOCKET sock;
    sockaddr_in server;

    // Initialize Winsock
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        cout << "WSAStartup failed.\n";
        return 1;
    }

    // Create UDP socket
    sock = socket(AF_INET, SOCK_DGRAM, 0);

    if (sock == INVALID_SOCKET) {
        cout << "Socket creation failed.\n";
        WSACleanup();
        return 1;
    }

    // Get server IP
    string serverIP;

    cout << "Enter Server IP Address: ";
    cin >> serverIP;

    // Configure server address
    server.sin_family = AF_INET;
    server.sin_port = htons(5000);
    server.sin_addr.s_addr = inet_addr(serverIP.c_str());

    if (server.sin_addr.s_addr == INADDR_NONE) {
        cout << "Invalid IP address.\n";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    // Send initial message to server
    string startMessage = "CHAT_START";

    sendto(
        sock,
        startMessage.c_str(),
        (int)startMessage.length(),
        0,
        (sockaddr*)&server,
        sizeof(server)
    );

    cout << "\nConnected to UDP chat server!\n";
    cout << "Type /exit to leave the chat.\n";

    // Create receiving thread
    HANDLE receiver = CreateThread(
        NULL,
        0,
        receiveMessages,
        &sock,
        0,
        NULL
    );

    if (receiver == NULL) {
        cout << "Thread creation failed.\n";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    string message;

    // Main thread sends messages
    while (InterlockedCompareExchange(&running, 1, 1)) {

        cout << "You: ";

        if (!getline(cin, message))
            break;

        int result = sendto(
            sock,
            message.c_str(),
            (int)message.length(),
            0,
            (sockaddr*)&server,
            sizeof(server)
        );

        if (result == SOCKET_ERROR) {
            cout << "Message sending failed.\n";
            break;
        }

        if (message == "/exit")
            break;
    }

    // Stop communication
    InterlockedExchange(&running, 0);

    WaitForSingleObject(receiver, INFINITE);
    CloseHandle(receiver);

    closesocket(sock);
    WSACleanup();

    cout << "UDP Chat closed.\n";

    return 0;
}