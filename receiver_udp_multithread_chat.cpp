
#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <string>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

volatile LONG running = 1;

SOCKET serverSocket;
sockaddr_in clientAddress;

CRITICAL_SECTION addressLock;
bool clientKnown = false;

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

        // Remember the client's address
        EnterCriticalSection(&addressLock);
        clientAddress = sender;
        clientKnown = true;
        LeaveCriticalSection(&addressLock);

        if (message == "CHAT_START") {
            cout << "\nClient connected: "
                 << inet_ntoa(sender.sin_addr) << endl;
            cout << "You: " << flush;
            continue;
        }

        cout << "\nClient: " << message << endl;

        if (message == "/exit") {
            cout << "Client requested to leave.\n";
        }

        cout << "You: " << flush;
    }

    return 0;
}

int main() {

    WSADATA wsa;
    sockaddr_in server;

    // Initialize Winsock
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        cout << "WSAStartup failed.\n";
        return 1;
    }

    // Create UDP socket
    serverSocket = socket(AF_INET, SOCK_DGRAM, 0);

    if (serverSocket == INVALID_SOCKET) {
        cout << "Socket creation failed.\n";
        WSACleanup();
        return 1;
    }

    // Configure server address
    server.sin_family = AF_INET;
    server.sin_port = htons(5000);
    server.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    if (bind(serverSocket, (sockaddr*)&server,
             sizeof(server)) == SOCKET_ERROR) {

        cout << "Bind failed. Port may already be in use.\n";
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    InitializeCriticalSection(&addressLock);

    cout << "UDP Chat Server started on port 5000.\n";
    cout << "Waiting for client...\n";

    // Create receiving thread
    HANDLE receiver = CreateThread(
        NULL,
        0,
        receiveMessages,
        &serverSocket,
        0,
        NULL
    );

    if (receiver == NULL) {
        cout << "Thread creation failed.\n";
        DeleteCriticalSection(&addressLock);
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    // Wait for the client's initial message
    while (InterlockedCompareExchange(&running, 1, 1)) {

        EnterCriticalSection(&addressLock);
        bool connected = clientKnown;
        LeaveCriticalSection(&addressLock);

        if (connected)
            break;

        Sleep(100);
    }

    string message;

    // Main thread sends messages
    while (InterlockedCompareExchange(&running, 1, 1)) {

        cout << "You: ";

        if (!getline(cin, message))
            break;

        sockaddr_in destination;
        bool connected;

        EnterCriticalSection(&addressLock);
        connected = clientKnown;
        destination = clientAddress;
        LeaveCriticalSection(&addressLock);

        if (!connected) {
            cout << "No client connected.\n";
            continue;
        }

        int result = sendto(
            serverSocket,
            message.c_str(),
            (int)message.length(),
            0,
            (sockaddr*)&destination,
            sizeof(destination)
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

    closesocket(serverSocket);
    DeleteCriticalSection(&addressLock);

    WSACleanup();

    cout << "UDP Chat Server closed.\n";

    return 0;
}