#include <iostream>
#include <fstream>
#include <thread>
#include <iomanip>

using namespace std;

void docFile() {
    int countA = 0;

    while (true) {
        ifstream fin("vidu.txt");

        char ch;
        while (fin.get(ch)) { // đọc từng ký tự
            cout << "Ky tu: " << ch
                 << " | HEX: " << hex << (int)ch << endl;

            if (ch == 'A') countA++;

            if (ch == '#') {
                cout << "So ky tu 'A': " << dec << countA << endl;
                fin.close();
                return;
            }
        }

        fin.close();
    }
}

int main() {
    thread t2(docFile);
    t2.join();
    return 0;
}