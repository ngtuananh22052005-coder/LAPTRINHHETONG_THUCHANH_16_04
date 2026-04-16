#include <iostream>
#include <vector>
#include <thread>
#include <mutex>

using namespace std;

// ===== BIẾN TOÀN CỤC =====
vector<char> C;       // buffer lưu ký tự
mutex mtx;            // khóa
bool done = false;    // Task1 kết thúc

// ===== TASK1 =====
// Nhập ký tự
void task1() {
    char ch;
    while (true) {
        cin >> ch;

        mtx.lock();
        C.push_back(ch);
        mtx.unlock();

        if (ch == '!') {
            done = true;
            break;
        }
    }
}

// ===== TASK2 =====
// Hiển thị ký tự theo thứ tự nhập
void task2() {
    int index = 0;

    while (!done || index < C.size()) {
        mtx.lock();
        if (index < C.size()) {
            cout << "Task2 read: " << C[index] << endl;
            index++;
        }
        mtx.unlock();
    }
}

// ===== TASK3 =====
// Đếm số ký tự 'A'
void task3() {
    int countA = 0;

    for (char ch : C) {
        if (ch == 'A') {
            countA++;
        }
    }

    cout << "So ky tu 'A': " << countA << endl;
}

// ===== MAIN =====
int main() {
    // Task1 và Task2 chạy không đồng bộ (đa luồng)
    thread t1(task1);
    thread t2(task2);

    // Chờ Task1 và Task2 xong
    t1.join();
    t2.join();

    // Task3 chạy đồng bộ (sau Task1)
    task3();

    return 0;
}