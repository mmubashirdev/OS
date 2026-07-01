#include <iostream>
#include <cstdlib>
#include <unistd.h>
#include <sys/wait.h>

using namespace std;

int main() {

    pid_t childpid = fork();

    if (childpid == -1) {
        cout << "Failed to fork" << endl;
        return 1;
    }

    if (childpid == 0) {   // Child process
        execl("/bin/ls", "ls", "-l", nullptr);
        cout << "Child failed to exec ls" << endl;
        return 1;
    }
    if (childpid!=wait(nullptr)){
        cout << "Failed to wait for child process" << endl;
        return 1;
    }
    return 0;
    

}