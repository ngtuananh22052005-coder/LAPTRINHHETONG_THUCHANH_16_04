#include <iostream>
#include <fstream>
#include <thread>
#include <string>
#include <chrono>

using namespace std;

string st;

// ===== TASK1 =====
void task1() {
    ofstream fout("vidu.txt", ios::app);

    while (true) {
        getline(cin, st);

        fout << st << endl;
        fout.flush();

        if (st == "quit") break;
    }

    fout.close();
}

// ===== TASK2 (FIX LẶP) =====
void task2() {
    int lastLine = 0; // số dòng đã đọc

    while (true) {
        ifstream fin("vidu.txt");

        string line;
        int currentLine = 0;

        while (getline(fin, line)) {
            currentLine++;

            // 👉 chỉ in dòng mới
            if (currentLine > lastLine) {
                cout << "Doc: " << line << endl;

                if (line == "quit") {
                    cout << "Tong so dong: " << currentLine << endl;
                    fin.close();
                    return;
                }
            }
        }

        lastLine = currentLine; // cập nhật

        fin.close();
        this_thread::sleep_for(chrono::milliseconds(500));
    }
}

// ===== MAIN =====
int main() {
    thread t1(task1);
    thread t2(task2);

    t1.join();
    t2.join();

    return 0;
}