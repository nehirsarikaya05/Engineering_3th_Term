////  Bu kitabı şeytan mı yazdı? RED BLACK TREE  ////
////  FINAL Sprints for Data Structure Lesson   ////
////   Handcoded by chipmaker 𖢥 (ne yazık ki)   ////

#include <stdio.h>
#include <stdlib.h>

enum Color { RED, BLACK };
struct node {
  int data;
  struct node *left;
  struct node *right;
  struct node *parent;
  enum Color colour;
};
////// FUNCTIONS //////
struct node *createNode(int val);
void printVisual(struct node *root, int level);
struct node *insertElement(struct node *tree, int val); 
struct node *searchElement(struct node *tree, int val);
struct node *findSmallestElement(struct node *tree);
struct node *findLargestElement(struct node *tree);
struct node *deleteElement(struct node *tree, int val);
//////HELPERS//////////
struct node *grandparent(struct node *n);
struct node *uncle(struct node *n);
struct node *sibling(struct node *n);
///// ROTATORS /////////
struct node *rotateLeft(struct node *x);
struct node *rotateRight(struct node *x);
////// FIXUP //////////////
struct node *insertFixup(struct node *tree, struct node *n);
int main(void){
  struct node *main = NULL;
  main = insertElement(main, 9);   ///            9
  main = insertElement(main, 17);  ///     6            17
  main = insertElement(main, 18);  ///   n   8       14   18
  main = insertElement(main, 14);  ///  n n 7 n    11  n n  n 
  main = insertElement(main, 11);  ///
  main = insertElement(main, 6);   ///
  main = insertElement(main, 8);   /// 
  main = insertElement(main, 7);   ///
  printVisual(main, 0);
  ////////////////////////
  struct node *find = searchElement(main, 14);
  printf("%d\n", find -> data);
  printf("%d\n", findSmallestElement(main)->data);
  printf("%d\n", findLargestElement(main)->data);
}

struct node *createNode(int val){
  struct node *new = malloc(sizeof(struct node));
  new -> data = val;
  new -> left = NULL;
  new -> right = NULL;
  new -> parent = NULL;
  new -> colour = RED;
  return new;
}

void printVisual(struct node *root, int level){
  if (root == NULL) return;
  if (root -> right != NULL){               
    printVisual(root -> right, level + 1);  
  }                                         
  for (int i = 0; i < level; i++){
    printf("   ");
  }
  if (!(root -> colour)) printf("🔴");
  else if (root -> colour) printf("⚫");
  printf("%d\n", root -> data);
  if (root -> left != NULL){
    printVisual(root -> left, level + 1);
  }
}

struct node *insertElement(struct node *tree, int val){
  if (tree == NULL){
    struct node *new = createNode(val);
    new = insertFixup(new, new);
    return new;
  }
  struct node *current = tree;
  struct node *back = tree;
  while (current != NULL){
    if (val >= current -> data){
      back = current;
      current = current -> right;
    }
    else if (val < current -> data){
      back = current;
      current = current -> left;
    }
  }
  current = createNode(val);
  current -> parent = back;
  if (val >= back -> data) back -> right = current; 
  else if (val < back -> data) back -> left = current; 
  return insertFixup(tree, current);
}

struct node *searchElement(struct node *tree, int val){
  if (tree == NULL){
    printf("There is no %d.\n", val);
    return tree;
  }
  if (val == tree -> data){
    printf("There is %d.\n", val);
    return tree;
  }
  if (val > tree -> data){
    return searchElement(tree -> right, val);    //// burda tree -> right
  }                                              //// niye patates oldu araştır
  else{                                  
    return searchElement(tree -> left, val);     ///         
  }       
}

struct node *findSmallestElement(struct node *tree){
  if (tree == NULL) return tree;
  if (tree -> left == NULL){
   return tree;
  }
  return findSmallestElement(tree -> left);
}

struct node *findLargestElement(struct node *tree){
  if (tree == NULL) return tree;
  if (tree -> right == NULL){
   return tree;
  }
  return findLargestElement(tree -> right);
}

struct node *grandparent(struct node *n){
  if (n != NULL && n -> parent != NULL){ 
    return n -> parent -> parent;
  }
  return NULL;
}

struct node *uncle(struct node *n){
  if (grandparent(n) != NULL){
    struct node *g = grandparent(n);
    if (g -> left == n -> parent) return g -> right;
    if (g -> right == n -> parent) return g -> left;
  }
  return NULL;
}

struct node *sibling(struct node *n){
  if (n != NULL && n -> parent != NULL){
    if (n == n -> parent -> left) return n -> parent -> right;
    if (n == n -> parent -> right) return n -> parent -> left;
  }
  return NULL;
}

struct node *rotateLeft(struct node *x){   
  if (x == NULL){
    return x;
  }
  if (x -> right == NULL){
    return x;
  }
  struct node *r = x -> right;
  r -> parent = x -> parent;
  if (r -> parent != NULL){
    if (r -> parent -> left == x) r -> parent -> left = r;
    else if (r -> parent -> right == x) r -> parent -> right = r;
  }
  x -> right = r -> left;
  if (x -> right != NULL) x -> right -> parent = x;
  r -> left = x;
  x -> parent = r;
  return r;
}

struct node *rotateRight(struct node *x){
  if (x == NULL || x -> left == NULL) return x;
  struct node *l = x -> left;
  l -> parent = x -> parent;
  if (l -> parent != NULL){
    if (l -> parent -> right == x) l -> parent -> right = l;
    else if (l -> parent -> left == x) l -> parent -> left = l;
  }
  x -> left = l -> right;
  if (x -> left != NULL) x -> left -> parent = x;
  l -> right = x;
  x -> parent = l;
  return l;
} 

struct node *insertFixup(struct node *tree, struct node *n){
  if (n -> parent == NULL){   ///// BEN KOK MUYUM?
    n -> colour = BLACK;
    return n;
  }
  if (n -> parent -> colour == BLACK){  ///// BEN KOK DEGILIM KIRMIZIYIM
    return tree;         ////// BABA SIYAH SORUN YOK CASE BITTI
  }
  /////// buraya kadar geldiysem kok değilim 
  /////// ben kırmızıyım ve babam kırmızı
  struct node *u = uncle(n); 
  if (u != NULL && u->colour == RED){
    ///// DEDEM SIYAH DEDEMIN IKI OĞLU KIRMIZI VE BEN ONUN KIRMIZI TORUNUYUM
    //// HOP daldan dala tek siyah olmalı siyah countı değiştirmeyelim
    n -> parent -> colour = BLACK;
    u -> colour = BLACK;
    struct node *g = grandparent(n);
    g -> colour = RED;
    ///// sırayı bozmuş olmayalım kadir şekerci olayı gibi olmasın
    return insertFixup(tree, g);
  }
  //////ZIGZAGLAR //////
  struct node *g = grandparent(n);
  if (n == n -> parent -> right && g -> left == n -> parent){
    n = rotateLeft(n->parent);
    n = n -> left;
  }
  if (n == n->parent->left && g -> right == n -> parent){
    n = rotateRight(n->parent);
    n = n -> right;
  }
  /////// YUZDE YUZ DUZ CIZGI /////////
  struct node *cs5 = NULL;
  g -> colour = RED;
  n -> parent -> colour = BLACK;
  if (n == n->parent->left && n->parent == g->left){
    cs5 = rotateRight(g);
  }
  else{
    cs5 = rotateLeft(g);
  }
  if (g == tree) tree = cs5;
  return tree;
}
////   Handcoded by chipmaker 𖢥 ////
