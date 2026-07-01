#include<iostream>
using namespace std;
int main(){
	int num1=0,num2=0,num3=0,sum=0;
	double avg=0;
	cout<<"Enter number 1: ";
	cin>>num1;
	cout<<"Enter number 2: ";
	cin>>num2;
	cout<<"Enter number 3: ";
	cin>>num3;

	if (1<=num1 && num1<=300 && 1<=num2 && num2<=300 && 1<=num3 && num3<=300)
	{

	if(num1>num2){
		if(num1>num3){
			cout<<num1<<" is the largest number"<<endl;
		}else{
			cout<<num3<<" is the largest number"<<endl;
		}
	}
	else if(num2>num1){
		if(num2>num3){
			cout<<num2<<" is the largest number"<<endl;
		}else{
			cout<<num3<<" is the largest number"<<endl;
		}
	}else{
		if(num1==num3){
			cout<<"All three numbers are the same"<<endl;
		}else{
			cout<<num3<<" is the largest number"<<endl;
		}
	}
	
	if(num1<num2){
		if(num1<num3){
			cout<<num1<<" is the smallest"<<endl;
		}else{
			cout<<num3<<" is the smallest"<<endl;
		}
	}
	else if(num2<num1){
		if(num2<num3){
			cout<<num2<<" is the smallest"<<endl;
		}else{
			cout<<num3<<" is the smallest"<<endl;
		}
	}else{
		if(num1==num3){
			cout<<"All three numbers are the same"<<endl;
		}else{
			cout<<num3<<" is the smallest"<<endl;
		}
	}
}else{
	cout<<"Number is out of range"<<endl;
}

	sum = num1+num2+num3;
	avg = sum/3.0;

	cout<<"Sum of "<<num1<<" + "<<num2<<" + "<<num3<<" = "<<sum<<endl;
	cout<<"Average of "<<num1<<","<<num2<<","<<num3<<" = "<<avg<<endl;

	return 0;
}
