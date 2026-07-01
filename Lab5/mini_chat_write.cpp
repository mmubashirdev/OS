#include<iostream>
#include<fcntl.h>
#include<unistd.h>

using namespace std;
int main(){
  int fd; 
  char message[100];
  cout<<"Enter message: ";
  cin>>message;
  fd = open("message", O_WRONLY);
  if (fd == -1)
  {
      cout<<"Error opening FIFO"<<endl;
      return 1;
  }
  write(fd, message, sizeof(message));
  cout<<"Student Data send"<<endl;
  close(fd);
  
  return 0;
}