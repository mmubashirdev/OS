#include<iostream>
#include<fcntl.h>
#include<unistd.h>
using namespace std;

int main(){
  int fd;
  char message[] = "Hello, World!";
  fd = open("mypipe", O_WRONLY);
  if (fd == -1)
  {
    cout<<"Error opening FIFO"<<endl;
    return 1;
  }
  write(fd,message,sizeof(message));
  cout<<"Writer: Data sent successfully"<<endl;
  close(fd);
  return 0;
}