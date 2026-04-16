#include <iostream>
#include <thread>
#include <chrono>
#include <ctime>
#include <mutex>

using namespace std;

char c;
bool done = false;
mutex mtx;

// ===== TIMER1 =====
void timer1() {
    while (!done) {
        cin >> c;

        {
            lock_guard<mutex> lock(mtx);
            cout << "\nKy tu: " << c
                 << " | HEX: " << hex << (int)c << dec << endl;
        }

        if (c == '!') {
            done = true;
            break;
        }
    }
}

// ===== TIMER2 =====
void timer2() {
    while (!done) {
        time_t now = time(0);
        tm* ltm = localtime(&now);

        {
            lock_guard<mutex> lock(mtx);
            cout << "\rTime: "
                 << 1900 + ltm->tm_year << "-"
                 << 1 + ltm->tm_mon << "-"
                 << ltm->tm_mday << " "
                 << ltm->tm_hour << ":"
                 << ltm->tm_min << ":"
                 << ltm->tm_sec
                 << "      " << flush;
        }

        // 🔥 QUAN TRỌNG: để chậm lại
        this_thread::sleep_for(chrono::seconds(1));
    }
}

// ===== MAIN =====
int main() {
    thread t1(timer1);
    thread t2(timer2);

    t1.join();
    t2.join();

    return 0;
}