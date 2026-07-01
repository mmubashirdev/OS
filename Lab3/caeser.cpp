#include<iostream>
using namespace std;
int main(){
  string plainText;
  cout<<"Enter the plain text: ";
  cin>>plainText;
  int key = 3;
  string cipherText = "";
  for(int i = 0; i < plainText.length(); i++){
    if(plainText[i] >= 'a' && plainText[i] <= 'z'){
      cipherText += char((plainText[i] - 'a' + key) % 26 + 'a');
    }
    else if(plainText[i] >= 'A' && plainText[i] <= 'Z'){
      cipherText += char((plainText[i] - 'A' + key) % 26 + 'A');
    }
    else{
      cipherText += plainText[i];
    }
  }
  cout<<"Encryption\n"<<endl;
  cout<<"The cipher text is: "<<cipherText<<endl;

  string decryptedText = "";
  for(int i = 0; i < cipherText.length(); i++){
    if(cipherText[i] >= 'a' && cipherText[i] <= 'z'){
      decryptedText += char((cipherText[i] - 'a' - key + 26) % 26 + 'a');
    }
    else if(cipherText[i] >= 'A' && cipherText[i] <= 'Z'){
      decryptedText += char((cipherText[i] - 'A' - key + 26) % 26 + 'A');
    }
    else{
      decryptedText += cipherText[i];
    }
  }
  cout<<"Decryption\n"<<endl;
  cout<<"The decrypted text is: "<<decryptedText<<endl;
  return 0;
}