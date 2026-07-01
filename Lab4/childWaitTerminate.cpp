#include<iostream>
#include<unistd.h>
#include<sys/wait.h>
#include<cstdlib>

using namespace std;

int main(){
  int pid;
  int status;

  cout<<"Hello World!"<<endl;

  pid = fork();
  if (pid == -1)
  {
    perror("bad fork");
    exit(1);
  }
  if (pid == 0)
  {
    cout<<"I am the child process, my pid is "<<getpid()<<" PID: "<<pid<<endl;
  }else{
    cout<<"I am the parent process, my pid is "<<getpid()<<" PID: "<<pid<<endl;
    wait(&status);
    cout<<"Child process terminated with status "<<status<<" PID: "<<pid<<endl;
  }
  
  
}