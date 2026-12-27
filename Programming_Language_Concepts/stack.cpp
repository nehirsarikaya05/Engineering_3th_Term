#include <iostream>
/// ADT OOP slaytları için örnek çalışma ///
/// g++ -std=c++20 -Wall -Wextra stack.cpp -o a
/// ./a
class Stack{
  private:
    struct Node{
      int data;
      Node *next;
    };
    Node *topPtr;
    int size;
  public:
    /// constructor
    Stack(){
      topPtr = nullptr;
      size = 0;
    }
    /// destructor
    ~Stack(){
      Node *current;
      while (topPtr != nullptr){
        current = topPtr;
        topPtr = topPtr -> next;
        delete current;
      }
    }
    /// functions
    void push(int num){
      Node *newNode = new Node;
      newNode -> data = num;
      newNode -> next = topPtr;
      topPtr = newNode;
      size++;
    }
    int pop(){
      if (topPtr != nullptr){
        Node *dlt = topPtr;
        topPtr = topPtr -> next;
        int val = dlt -> data;
        size--;
        delete dlt;
        return val;
      }
      return -1;
    }
    void display(){
      Node *current = topPtr;
      std::cout << "STACK: " << '\n';
      while (current != nullptr){
        std::cout << current->data << '\n';
        current = current -> next;
      }
    }
};
int main(){
  Stack s;
  s.push(10);
  s.push(20);
  s.push(30);
  s.push(40);
  s.push(50);
  s.display();
  int x = s.pop();
  std::cout << "Deleted item:" << x << '\n';
  s.display();
  return 0;
}


