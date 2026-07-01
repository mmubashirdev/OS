#include<iostream>
#include<unistd.h>
#include<sys/wait.h>
#include<cstdlib>

using namespace std;

int main(){
  int pid;

  pid = fork();
  if(pid == -1){
    perror("Bad fork");
    exit(1);
  }
  if(pid == 0){
    cout<<"Child working..."<<endl;
    sleep(5);
    cout<<"Child process with PID "<<getpid()<<" terminates"<<endl;
  }else{
    wait(NULL);
    cout<<"Parent resumes"<<endl;
  }
}