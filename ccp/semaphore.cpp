#include<iostream>
#include<thread>
#include<vector>
#include<semaphore>

using namespace std;

counting_semaphore<3> semaphore(3);

void use_resource(int id){
  semaphore.acquire();
  cout << "Thread " << id << " is using the resource." <<endl;
  this_thread::sleep_for(chrono::seconds(1));
  cout << "Thread " << id << " is releasing the resource." <<endl;
  semaphore.release();
}

int main(){
  vector<thread> threads;
  for(int i=0; i<10; i++){
    threads.emplace_back(use_resource, i);
  }

  for(auto& t : threads){
    t.join();
  }
}