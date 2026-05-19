#include<stdio.h>
int factorial(int num){
    int fact = 1;
    for(int i=1;i<=num;i++){
        fact = fact *i;

    }
    return fact;
}
int main(){
    int num;
    scanf("%d",&num);
    int sum=0;
    int org = num;
    while(num > 0){
       sum = sum + factorial(num % 10);
       num = num/10;
    }
  if(sum == org){
    printf("[+]The number is strong.");
  }else{
    printf("[+]Not strong");
  }
}