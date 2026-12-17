////  HUFFMAN TREE ALGORITHM (çok sarmadı ya)  ////
////  FINAL Sprints for Data Structure Lesson  ////
////       Samsung S8+ tan merhabalar           /////
////         Handcoded by chipmaker 𖢥          ////
#include <stdio.h>
#include <stdlib.h>

// Boilerplate is created by Gemini.
 
struct node {
    char data;
    int weight;
    struct node *left;
    struct node *right;
};


struct pq_node {
    struct node *tree_node;
    struct pq_node *next;
};


struct node *create_node(char data, int weight);
struct pq_node *insert_pq(struct pq_node *head, struct node *tree_node);
struct node *get_min_node(struct pq_node *head);
struct pq_node *delete_min(struct pq_node *head);
int count_pq(struct pq_node *head);
struct node *build_huffman_tree(char chars[], int weights[], int n);
void print_codes(struct node *root, int arr[], int top);
int weighted_path_length(struct node *root, int depth);

int main(void){
    char chars[] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J'};
    int weights[] = {7, 9, 11, 14, 18, 21, 27, 29, 35, 40};
    int n = sizeof(chars) / sizeof(chars[0]);
    int code_arr[100];
    struct node *root = build_huffman_tree(chars, weights, n);
    printf("Huffman Codes:\n");
    print_codes(root, code_arr, 0);
    printf("\nWPL: %d\n", weighted_path_length(root, 0));
}

struct node *create_node(char data, int weight) {
    struct node *new = malloc(sizeof(struct node));
    new -> data = data;
    new -> weight = weight;
    new -> left = NULL;
    new -> right = NULL;
    return new;
}

struct pq_node *insert_pq(struct pq_node *head, struct node *tree_node) {
  if (tree_node == NULL) {
      return head;
  }
  if (head == NULL || tree_node->weight < head->tree_node->weight) {
    struct pq_node *new = malloc(sizeof(struct pq_node));
    new->tree_node = tree_node;
    new->next = head;
    return new;
  }
  struct pq_node *current = head;
  while (current->next != NULL && tree_node->weight >= current->next->tree_node->weight) {
    current = current->next;
  }
  struct pq_node *tmp = current->next;
  struct pq_node *new = malloc(sizeof(struct pq_node));
  new->tree_node = tree_node;
  new->next = tmp;
  current->next = new;
  return head;
}

struct node *get_min_node(struct pq_node *head) {
  if (head == NULL){
    return NULL;
  }
  return head -> tree_node;
}


struct pq_node *delete_min(struct pq_node *head) {
  if (head == NULL){
    return NULL;
  }
  struct pq_node *tmp = head -> next;
  free(head);
  return tmp;
}

int count_pq(struct pq_node *head) {
  int count = 0;
  while (head != NULL){
    head = head -> next;
    count++;
  }
  return count;
}


struct node *build_huffman_tree(char chars[], int weights[], int n) {
  struct pq_node *head = NULL;
  for (int i = 0; i < n; i++){
    head = insert_pq(head, create_node(chars[i], weights[i]));
  }
  while(count_pq(head) > 1){
    struct node *left = get_min_node(head);
    head = delete_min(head);
    struct node *right = get_min_node(head);
    head = delete_min(head);
    struct node *parent = create_node('-', left->weight + right -> weight);
    parent -> left = left;
    parent -> right = right;
    head = insert_pq(head, parent);
  }
  struct node *last = get_min_node(head);
  delete_min(head);
  return last;
}


void print_codes(struct node *root, int arr[], int top) {
  if (root == NULL) return;
  if (root -> left == NULL && root -> right == NULL){
    printf("%c: ", root -> data);
    for (int i = 0; i < top; i++){
      printf("%d", arr[i]);
    }
    printf("\n");
    return;
  }
  if (root -> left != NULL){
    arr[top] = 0;
    print_codes(root->left, arr, top + 1);
  }
  if (root -> right != NULL){
    arr[top] = 1;
    print_codes(root->right, arr, top + 1);
  }
}


int weighted_path_length(struct node *root, int depth) {
  if (root == NULL) return 0;
  if (root -> right == NULL && root -> left == NULL){
    return depth*root->weight;
  }
  return weighted_path_length(root->right, depth + 1) + weighted_path_length(root->left, depth + 1);
}
////         Handcoded by chipmaker 𖢥          ////
