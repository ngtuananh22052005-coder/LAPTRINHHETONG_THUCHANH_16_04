#include <iostream>
#include <fstream>
#include <thread>

using namespace std;

// Hàm ghi file
void ghiFile() {
    ofstream fout("vidu.txt", ios::app); // mở file ghi nối

    char ch;
    while (true) {
        cin >> ch;

        fout << ch;   // ghi vào file
        fout.flush(); // đẩy dữ liệu ngay

        if (ch == '#') {
            break;
        }
    }

    fout.close();
}

int main() {
    thread t1(ghiFile); // chạy luồng
    t1.join();          // chờ kết thúc
    return 0;
}