#include<iostream>
#include<fcntl.h>
#include<unistd.h>
#include<algorithm>
#include<cstring>

using namespace std;

int main(){
    int fd;
    char buffer[100];

    fd = open("message", O_RDONLY);
    if (fd == -1){
        cout << "Error opening FIFO" << endl;
        return 1;
    }

    ssize_t bytesRead = read(fd, buffer, sizeof(buffer) - 1);
    if (bytesRead < 0){
        cout << "Error reading FIFO" << endl;
        close(fd);
        return 1;
    }

    buffer[bytesRead] = '\0';

    cout << "Message Received: " << buffer << endl;

    reverse(buffer, buffer + strlen(buffer));

    cout << "Message Reversed: " << buffer << endl;

    close(fd);
    return 0;
}