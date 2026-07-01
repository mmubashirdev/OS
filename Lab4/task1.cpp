#include <iostream>
#include <unistd.h>
#include <sys/wait.h>

using namespace std;

int main() {
    int pid = getpid();
    cout << "Parent process PID " << pid << " started" << endl;

    int p1 = fork(); 

    if (p1 < 0) {
        return 1; 
    } 
    else if (p1 == 0) {
        
        cout << "I am child 1 with PID " << getpid() << " and parent PID " << getppid() << endl;
        cout << "Child 1 PID " << getpid() << " terminates" << endl;
    } 
    else {
        
        int p2 = fork(); 
        if (p2 == 0) {
            
            cout << "I am child 2 with PID " << getpid() << " and parent PID " << getppid() << endl;
            cout << "Child 2 PID " << getpid() << " terminates" << endl;
  
        } 
        else {
            
            cout << "Parent process PID " << pid << " created two children" << endl;
            
            cout << "Parent PID " << pid << " terminates" << endl;
        }
    }

    return 0;
}