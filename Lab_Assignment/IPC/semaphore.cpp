#include <iostream>
#include <thread>
#include <semaphore.h>

using namespace std;

sem_t s;

// DOWN operation
void DOWN() {
    sem_wait(&s);
}

// UP operation
void UP() {
    sem_post(&s);
}

void process(int id) {

    DOWN();

    cout << "Process " << id << " is running\n";

    for (int i = 1; i <= 3; i++) {
        cout << "Process " << id << " working...\n";
    }

    cout << "Process " << id << " finished\n";

    UP();
}

int main() {

    // Initialize semaphore
    sem_init(&s, 0, 1);

    thread t1(process, 1);
    thread t2(process, 2);

    t1.join();
    t2.join();

    sem_destroy(&s);

    return 0;
}