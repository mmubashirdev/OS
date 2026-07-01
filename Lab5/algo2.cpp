#include <iostream>
#include <thread>
using namespace std;

bool flag[2] = {false, false};


void process0() {
    while (true) {
        flag[0] = true;     // I want to enter


        while (flag[1]); // wait p0

        // Critical Section
        cout << "Process 0 in critical section\n";

        flag[0] = false;    // leave

        // Remainder section
    }
}

void process1() {
    while (true) {
        flag[1] = true;


        while (flag[0]);  // wait p1

        // Critical Section
        cout << "Process 1 in critical section\n";

        flag[1] = false;
    }
}

int main() {
    thread t1(process0);
    thread t2(process1);

    t1.join();
    t2.join();

  return 0;
}