#include <iostream>
#include <sys/ipc.h>
#include <sys/msg.h>

using namespace std;

// Message structure
struct Message {
    long type;
    char text[100];
};

int main() {

    Message msg;

    // Create key
    key_t key = ftok("progfile", 1);

    // Create queue
    int queueId = msgget(key, 0666 | IPC_CREAT);

    // Input message
    cout << "Enter message: ";
    cin.getline(msg.text, 100);

    msg.type = 1;

    // Send message
    msgsnd(queueId, &msg, sizeof(msg.text), 0);

    cout << "Message Sent\n";

    // Receive message
    msgrcv(queueId, &msg, sizeof(msg.text), 1, 0);

    cout << "Received Message: " << msg.text << endl;

    // Delete queue
    msgctl(queueId, IPC_RMID, NULL);

    return 0;
}