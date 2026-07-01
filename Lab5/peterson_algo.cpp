#include <iostream>
#include <thread>
using namespace std;

int turn = 0;

void process0() {
    while (true) {
        if (turn == 0) {
            cout << "Process 0 running\n";
            turn = 1;
        }
    }
}

void process1() {
    while (true) {
        if (turn == 1) {
            cout << "Process 1 running\n";
            turn = 0;
        }
    }
}

int main() {
    thread t1(process0);
    thread t2(process1);

    t1.join();
    t2.join();

    return 0;
}