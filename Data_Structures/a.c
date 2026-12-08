#include <stdio.h>
#include <stdlib.h>
struct node{
  int data;
  struct node *left;
  struct node *right;
};
struct node* insert(struct node *tree, int val);
void inOrder(struct node *tree);
struct node* searchElement(struct node *tree, int val);
struct node* deleteElement(struct node *tree, int val);
struct node* findLargestElement(struct node *tree);
int main(void){
  struct node *main = NULL;
  main = insert(main, 10);
  main = insert(main, 6);
  main = insert(main, 9);
  main = insert(main, 7);
  inOrder(main);
  printf("%d\n", findLargestElement(main)->data);
}
struct node* insert(struct node *tree, int val){
  struct node *new = malloc(sizeof(struct node));
  struct node *current = tree;
  struct node *parent = current;
  new -> data = val;
  new -> left = NULL;
  new -> right = NULL; 
  if (tree == NULL){
    tree = new;
    return tree;
  }  
  while(current != NULL){
    parent = current; 
    if (val >= current -> data){   
      current = current -> right; 
    }
    else if (val < current -> data){
      current = current -> left;
    }
  }
  if (val >= parent -> data){
    parent -> right = new;
  }
  else if (val < parent -> data){
    parent -> left = new;
  }
  return tree;
}
void inOrder(struct node *tree){
  if (tree == NULL){
    return;
  }
  if (tree != NULL){
    inOrder(tree->left);
    printf("%d\n", tree->data);
    inOrder(tree->right);
  }
}
struct node* searchElement(struct node *tree, int val){
  if (tree == NULL){
    return tree;
  }
  if (tree != NULL && val > tree -> data){
    return searchElement(tree->right, val);
  }
  else if (tree != NULL && val < tree -> data){
    return searchElement(tree->left, val);
  }
  else if (tree != NULL && val == tree -> data){
    return tree;
  }
}
struct node* deleteElement(struct node *tree, int val){
  if (tree == NULL){
    return tree;
  }
  if (val > tree -> data){
    return deleteElement(tree->right, val);
  }
  else if (val < tree -> data){
    return deleteElement(tree->left, val);
  }
  else if(val == tree -> data){
    if(tree -> right == NULL && tree -> left == NULL){
      free(tree);
      return NULL;
    }
    else if(tree -> right != NULL && tree -> left == NULL){
      struct node *tmp = tree -> right;
      free(tree);
      return tmp;
    }
    else if(tree -> right == NULL && tree -> left != NULL){
      struct node *tmp = tree -> left;
      free(tree);
      return tmp;
    }
    
  }
}     
struct node* findLargestElement(struct node *tree){
  struct node *temp = tree;
  if (tree == NULL){
    return tree;
  }
  while (tree != NULL){
    temp = tree;
    tree = tree -> right;
  }
  return temp;
}

