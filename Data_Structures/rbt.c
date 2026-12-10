#include <stdio.h>
#include <stdlib.h>

enum Color { RED, BLACK };

struct node {
  int data;
  enum Color colour;
  struct node *left;
  struct node *right;
  struct node *parent;
};

////// FUNCTIONS /////
struct node *insert(struct node *root, int val);
void case1(struct node *n);

int main (void){
  struct node *main = NULL;
  main = insert(main, 5);
  
  
}
struct node *insert(struct node *root, int val){
  struct node *new = malloc(sizeof(struct node));
  new -> data = val;
  new -> colour = RED;
  new -> right = NULL;
  new -> left = NULL;
  new -> parent = NULL;
  if (root == NULL){   
    root = new;
    case1(root);
    return root;
  }
  else{
    struct node *tmp = root;
    struct node *back = tmp;
    while (tmp != NULL){
      if (val >= tmp -> data){
        back = tmp;
        tmp = tmp -> right;
      }
      else{
        back = tmp;
        tmp = tmp -> left;
      }
    }
    if (val >= back -> data){
      back -> right = new;
      new -> parent = back;
      case1(new);
      return root;
    }
    else{
      back -> left = new;
      new -> parent = back;
      case1(new);
      return root;
    }
  }
}
void case1(struct node *n){



}
