////       PARANTHESIS CHECKER           /////
////  Midterm Sprints for Data Structure Lesson ////
////         Handcoded by chipmaker 𖢥         ////
#include <stdio.h>
#include <stdlib.h>
#define MAX 200
char stk[MAX];
int top = -1;
void push(char c){
  if (top == MAX - 1){
    printf("STACK OVERFLOW\n");
    return;
  }
  else{
    stk[++top] = c;
  }
}
void pop(){
  char s = stk[top];
  stk[top--] = '\0';
}
int main(void){
  int flag = 1;
  char a[MAX] = "";
  printf("Please enter your exp:\n");
  scanf("%s", a);
  for (int i = 0; a[i] != '\0'; i++){
    if (a[i] == '{' || a[i] == '[' || a[i] == '('){
      push(a[i]);
    }
    else if(a[i] == '}' || a[i] == ']' || a[i] == ')'){
      if (top == -1){
        printf("Invalid Expression.\n");
        return 0;
      }
      if(a[i] == '}' && stk[top] == '{') pop();
      else if(a[i] == ']' && stk[top] == '[') pop();
      else if(a[i] == ')' && stk[top] == '(') pop();
      else{
        flag = 0;
        printf("Invalid Expression.\n");
        return 0;
      }
    }
  }
  if (flag == 1 && top == -1){
    printf("Valid expression.\n"); 
  }
  else{
    printf("Invalid expression.\n");
  }
}
////         Handcoded by chipmaker 𖢥         ////
