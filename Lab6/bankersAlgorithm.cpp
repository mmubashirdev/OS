#include<iostream>
using namespace std;

int main(){
  // Processes: P0, P1, P2, P3, P4
  // Total Resources
  // Allocation Matrix
  // Maximum Matrix
  // Available Resources = total - allocation
  // Remaining = Maximum - Allocation

  int totalResources[3] = {10, 5, 7};

  int allocation[5][3] = {
    {0, 1, 0},
    {2, 0, 0},
    {3, 0, 2},
    {2, 1, 1},
    {0, 0, 2}
  };
  int maximum[5][3] = {
    {7, 5, 3},
    {3, 2, 2},
    {9, 0, 2},
    {2, 2, 2},
    {4, 3, 3}
  };
  int available[3] = {3, 3, 2};

  int need[5][3];

  int remaining[5][3];
  for(int i=0; i<5; i++){
    for(int j=0; j<3; j++){
      remaining[i][j] = maximum[i][j] - allocation[i][j];
    }
  }
  cout<<"Remaining: "<<endl;
  for(int i=0; i<5; i++){
    for(int j=0; j<3; j++){
      cout<<remaining[i][j]<<" ";
    }
    cout<<endl;
  }

  // Safe Sequence
  int safeSequence[5];
  bool finished[5] = {false, false, false, false, false};

  // total Processes
  int totalProcesses = 5;
  int initialProcesses = totalProcesses;

  while(totalProcesses > 0){
    bool checkSafeSequence = false;
    for(int i=0; i<5; i++){
      if (!finished[i]) {
        bool canAllocate = true;
        for(int j=0; j<3; j++){
          if(remaining[i][j] > available[j]){
            canAllocate = false;
            break;
          }
        }
        if(canAllocate){
          for(int j=0; j<3; j++){
            available[j] +=allocation[i][j];
          }
          safeSequence[initialProcesses - totalProcesses] = i;
          totalProcesses--;
          finished[i] = true;
          checkSafeSequence = true;
        }
      }
    }
    if(!checkSafeSequence){
      cout<<"Safe Sequence not found"<<endl;
      return 0;
    }
  }

  cout<<"Safe Sequence: ";
  for(int i=0; i<5; i++){
    cout<<"P"<<safeSequence[i]<<" ";
  }
  cout<<endl;

  return 0;
} 