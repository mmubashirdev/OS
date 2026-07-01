#include<iostream>
#include<unistd.h>
#include<sys/wait.h>
using namespace std;

int main(){
  int pid = getpid();
  cout<<"Parent process PID "<<pid<<" running"<<endl;

  int child1 = fork();

  if(child1 > 0){
    cout<<"Parent process running and has created a child process"<<endl;
  }
  else if(child1 == 0){
    cout<<"Child process is running with a pid of "<<getpid()<<endl;
  }
  cout<<"Parent process terminated"<<endl;

  return 0;
}
