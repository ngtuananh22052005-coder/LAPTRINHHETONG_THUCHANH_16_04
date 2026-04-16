#include <iostream>
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

void nhapVaGui(SOCKET clientSocket) {
    while (true) {
        int n;
        cout << "Nhap n: ";
        cin >> n;

        // g?i n
        send(clientSocket, (char*)&n, sizeof(n), 0);

        if (n <= 0) {
            cout << "Thoat client..." << endl;
            break;
        }

        float* arr = new float[n];

        for (int i = 0; i < n; i++) {
            cout << "a[" << i << "] = ";
            cin >> arr[i];
        }

        // g?i m?ng
        send(clientSocket, (char*)arr, n * sizeof(float), 0);

        delete[] arr;
    }
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(5000);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(clientSocket, (sockaddr*)&server, sizeof(server));

    nhapVaGui(clientSocket);

    closesocket(clientSocket);
    WSACleanup();

    return 0;
}