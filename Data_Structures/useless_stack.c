////// MIDTERM SPRINTS FOR DATA STRUCTURES LESSON ////
////// USELESS STACK REVERSE CODE (too foolish) ////
////         Handcoded by chipmaker 𖢥         ////
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX 10
int arr[MAX];
int *top = arr;
void createStack(int num);
void push(int val);
int pop();
int main(void){
  for (int i = 0; i < MAX; i++){
    arr[i] = -1;
  }
  int num = 0;
  do{
    printf("Please enter the count:");
    scanf("%d", &num);
    if ((num < 0) || (num > 10)) printf("Invalid num.\n");
  }while((num < 0) || (num > 10));
  createStack(num);
}
void createStack(int num){
  int temp[MAX];
  int val = -1;
  printf("Please enter positive integers: "); 
  for (int i = 0; i < num; i++){
    scanf("%d", &val);
    if (val < 0) continue;
    push(val);
  }
  top--;
  for (int i=0; i<num; i++){
    temp[i] = pop();
    printf("%d\t", temp[i]);
  }
}
void push(int val){
  *top = val;
  top++;
}
int pop(){
  int val = *top;
  *top = -1;
  top--;
  return val;
}
////         Handcoded by chipmaker 𖢥         ////
