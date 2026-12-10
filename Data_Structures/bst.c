////      BINARY SEARCH TREE & FUNCTIONS        /////
////   FINAL Sprints for Data Structure Lesson ////
////         Handcoded by chipmaker 𖢥         ////
#include <stdio.h>
#include <stdlib.h>
struct node{
  int data;
  struct node *left;
  struct node *right;
};
struct node *createNode(int val); 
struct node *insert(struct node *root, int val);
void printTree(struct node *root, int depth);
void inOrder(struct node *root);
struct node *search(struct node *root, int val);
struct node *delete(struct node *root, int key);
int main(void){
  struct node *root = NULL;
  root = createNode(15);
  root = insert(root, 9);
  root = insert(root, 18);
  root = insert(root, 21);
  root = insert(root, 17);
  root = insert(root, 14);
  root = insert(root, 13);
  root = insert(root, 7);
  printf(" HORIZONTAL TREE  \n");
  printTree(root, 0);
  printf("\nORDERED NODES:\n");
  inOrder(root);
  printf("\n%d\n", search(root, 17)->data);
  printf("\n%d\n", search(root, 21)->data);
  printf("\n%p\n", search(root, 4));
  root = delete(root, 14);
  root = delete(root, 21);
  printf("\n HORIZONTAL TREE  \n");
  printTree(root, 0);
}
struct node *createNode(int val){
  struct node *new = malloc(sizeof(struct node));
  new -> data = val;
  new -> left = NULL;
  new -> right = NULL;
  return new;
}
struct node *insert(struct node *root, int val){
  if (root == NULL){
    struct node *new = createNode(val);
    return new;
  }
  else{
    if (val >= root -> data){
     root -> right = insert(root->right, val);
    }
    else if (val < root -> data){
      root -> left = insert(root->left, val);
    }
    return root;
  }
}
void printTree(struct node *root, int depth){
  if (root == NULL){
    return;
  }
  else{
    printTree(root -> right, depth+1);
    for (int i = 0; i < depth*3; i++){
      printf(" ");
    }
    printf("%d\n\n", root -> data);
    printTree(root -> left, depth+1);
  }
}
void inOrder(struct node *root){
  if (root == NULL){
    return;
  }
  else{
    inOrder(root -> left);
    printf("%d\n", root -> data);
    inOrder(root -> right);
    return;
  }
}
struct node *search(struct node *root, int val){
  struct node *current = root;
  while (current != NULL){
    if (val == current -> data){
      return current;
    }
    else if (val > current -> data){
      current = current -> right;
    }
    else{
      current = current -> left;
    }
  }
  return NULL;
}
struct node *delete(struct node *root, int key){
  if (root == NULL){
    return root;
  }
  else{
    if (key == root -> data){
      if (root -> right == NULL && root -> left == NULL){
        free(root);
        return NULL;
      }
      else if(root -> right == NULL && root -> left != NULL){
        struct node *tmp = root;
        root = root -> left;
        free(tmp);
        return root;
      }
      else if(root -> right != NULL && root -> left == NULL){
        struct node *tmp = root;
        root = root -> right;
        free(tmp);
        return root;
      }
      else if(root -> right != NULL && root -> left != NULL){
        struct node *tmp = root -> right;
        while (tmp -> left != NULL){
          tmp = tmp -> left;
        }
        root -> data = tmp -> data;
        root -> right = delete(root -> right, tmp -> data);
        return root;
      }
    }
    else if (key > root -> data){
      root -> right = delete(root -> right, key);
      return root;
    }
    else{
      root -> left = delete(root -> left, key);
      return root;
    }
  }
}
////         Handcoded by chipmaker 𖢥         ////
