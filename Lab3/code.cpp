#include<iostream>
#include<unistd.h>
using namespace std;
int main(){
  cout<<"Original process with pid: "<<getpid()<<" ppid: "<<getppid()<<endl;
  int pid = fork();
  if(pid!=0){
    sleep(5);
    cout<<"Parent process with pid: "<<getpid()<<" ppid: "<<getppid()<<endl;
  }
  else{
    cout<<"Child process with pid: "<<getpid()<<" ppid: "<<getppid()<<endl;
  }
  cout<<"pid "<<getpid()<<" terminates\n";
  return 0;
}