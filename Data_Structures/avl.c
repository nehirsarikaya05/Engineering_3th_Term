#include <stdio.h>
#include <stdlib.h>
/// O(logn)
/// additional balance factor
/// every node has it
/// left sub - right sub
/// -1, 0 or 1
/// if not rebalance it!
/// 1 left heavy
/// 0 equal
/// -1 right heavy
/// AVL tree, than deletion or insertion
/// to rebalance it ROTATION for critical node
/// LL RR RL LR
/// insert as BST than rotate
/// inserted leaf is always balanced (0 child)
/// posibilities: A) it was right heavy, insertion to left
/// than balanced OR it was left heavy, insertion to right 
/// than balanced... B) it was balanced after insertion
/// l-heavy or r-heavy... C) the node was l-r heavy and 
/// insertion to heavy side than the node is unbalanced.. 
/// THIS NODE CALLED AS CRITICAL NODE
/// the nearest unbalanced node to INSERTED NODE
/// now we now critical node so what is the rotation TYPE
/// LL rotation pattern: CRI NODE(x) - HERHANGI BI ADAM(L) - INSERTED NODE(L)
/// RR rotation pattern: CRI NODE(x) - HERHANGI BI ADAM(R) - INSERTED NODE(R)
/// RL rotation pattern: CRI NODE(x) - HERHANGI BI ADAM(R) - INSERTED NODE(L)
/// LR rotation pattern: CRI NODE(x) - HERHANGI BI ADAM(L) - INSERTED NODE(R)

////// LEEETTTSS CODEEE IT //////
///// STRUCT DEFINITION /////
struct node{
  int data;
  int balance;
  struct node *left;
  struct node *parent;
  struct node *right;
};
/////// FUNCTION DECLERATIONS //////
struct node *createNode(int num);
struct node *insert(struct node *root, int num);
struct node *rotateRR(struct node *critical);
struct node *rotateLL(struct node *critical);
struct node *rotateLR(struct node *critical);
struct node *rotateRL(struct node *critical);
void display(struct node *root, int level);
/////// MAIN /////////
int main(void){
  struct node *main = createNode(5);
  main -> right = createNode(6);
  main -> right -> right = createNode(7);
  display(main, 0);
  rotateRR(main);
}
//////// FUNCTION DEFINITIONS //////
struct node *createNode(int num){
  struct node *new = malloc(sizeof(struct node));
  new -> data = num;
  new -> balance = 0;
  new -> left = NULL;
  new -> right = NULL;
  new -> parent = NULL;
  return new;
}
/////////////////////////////////////
struct node *rotateRR(struct node *critical){
  if (critical == NULL){
    return critical;
  }
  if (critical -> balance == -2){
    struct node *tmp = critical; 
    critical = critical -> right;         
    critical -> left = tmp;         
    critical -> parent = tmp -> parent;
    tmp -> right = NULL;
    tmp -> parent = critical;
    critical -> balance = 0;
    critical -> right -> balance = 0;
    tmp -> balance = 0;  
  }
  return critical;
}
///////////////////////////////////
void display(struct node *root, int level){
  if (root == NULL){
    return;
  }
  display(root->right, level + 1);
  for (int i = 0; i < level*2; i++){
    printf(" ");
  } 
  printf("%d\n", root -> data);

  display(root->left, level + 1);
  for (int i = 0; i < level*2; i++){
    printf(" ");
   
    } 
