#include <iostream>
#include <winsock2.h>
#include <windows.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

void xuLyClient(SOCKET clientSocket) {
    while (true) {
        int n;

        // nhận n
        int bytesReceived = recv(clientSocket, (char*)&n, sizeof(n), 0);
        if (bytesReceived <= 0) break;

        cout << "Nhan duoc n = " << n << endl;

        if (n <= 0) {
            cout << "Thoat server..." << endl;
            break;
        }

        float* arr = new float[n];

        // nhận mảng
        recv(clientSocket, (char*)arr, n * sizeof(float), 0);

        // tính trung bình
        float sum = 0;
        for (int i = 0; i < n; i++) {
            sum += arr[i];
        }

        cout << "Trung binh cong = " << sum / n << endl;

        delete[] arr;

        Sleep(1000); // timer 1 giây
    }
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(5000);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    bind(serverSocket, (sockaddr*)&server, sizeof(server));
    listen(serverSocket, 1);

    cout << "Server dang cho ket noi..." << endl;

    SOCKET clientSocket = accept(serverSocket, NULL, NULL);
    cout << "Client da ket noi!" << endl;

    xuLyClient(clientSocket);

    closesocket(clientSocket);
    closesocket(serverSocket);
    WSACleanup();

    return 0;
}