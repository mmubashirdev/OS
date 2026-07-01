#include<iostream>
#include<fcntl.h>
#include<unistd.h>
using namespace std;

int main(){
  int fd;
  char buffer[100];
  fd = open("mypipe", O_RDONLY);
  if (fd == -1)
  {
    cout<<"Error opening FIFO"<<endl;
    return 1;
  }
  read(fd,buffer,sizeof(buffer));
  cout<<"Reader: Data received: "<<buffer<<endl;
  close(fd);
  return 0;
}