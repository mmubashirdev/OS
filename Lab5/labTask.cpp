#include<iostream>
#include<fstream>
using namespace std;
int main(){
  ifstream file("text.txt");
  if(!file){
    cout<<"File not found";
    return 1;
  }
  int blanks = 0, lines = 0, characters = 0;
  char ch;
  while(file.get(ch)){
    if (ch==' ')
    {
      blanks++;
    }
    if (ch=='\n')
    {
      lines++;
    }
    characters++;
  }
  cout<<"Blanks: "<<blanks<<endl;
  cout<<"Lines: "<<lines<<endl;
  cout<<"Characters: "<<characters<<endl;
}