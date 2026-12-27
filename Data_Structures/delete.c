////               DELETE FOR BST               ////
////  FINAL Sprints for Data Structure Lesson  ////
////   Preperation was created by gemini.       /////
////         Handcoded by chipmaker 𖢥          ////
////  These section is created by Gemini.
#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *left;
    struct node *right;
};

struct node *deleteElement(struct node *root, int val);

struct node *insert(struct node *root, int val) {
    if (root == NULL) {
        struct node *newNode = (struct node *)malloc(sizeof(struct node));
        newNode->data = val;
        newNode->left = NULL;
        newNode->right = NULL;
        return newNode;
    }
    if (val < root->data)
        root->left = insert(root->left, val);
    else if (val > root->data)
        root->right = insert(root->right, val);
    return root;
}

void inorder(struct node *root) {
    if (root == NULL) return;
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

int main() {
    struct node *root = NULL;

    root = insert(root, 50);
    root = insert(root, 30);
    root = insert(root, 70);
    root = insert(root, 20);
    root = insert(root, 40);
    root = insert(root, 60);
    root = insert(root, 80);

    printf("Silmeden once: ");
    inorder(root);
    printf("\n");

    root = deleteElement(root, 50);

    printf("50 silindikten sonra: ");
    inorder(root);
    printf("\n");

    return 0;
}
// End of Gemini code.

/* hand-coded */
struct node *deleteElement(struct node *root, int val) {
    if (root == NULL) return root;
    if (val < root->data) {
        root->left = deleteElement(root->left, val);
        return root;
    }
    else if (val > root->data) {
        root->right = deleteElement(root->right, val);
        return root;
    }
    if (val == root->data) {
        if (root->left == NULL && root->right == NULL) {
            free(root);
            return NULL;
        }
        else if (root->left == NULL && root->right != NULL) {
            struct node *tmp = root->right;
            free(root);
            return tmp;
        }
        else if (root->left != NULL && root->right == NULL) {
            struct node *tmp = root->left;
            free(root);
            return tmp;
        }
        else if (root->left != NULL && root->right != NULL) {
            struct node *tmp = root->right;
            struct node *current = tmp;
            struct node *parent = current;
            while (tmp != NULL) {
                parent = current;
                current = tmp;
                tmp = tmp->left;
            }
            root->data = current->data;
            parent->left = current->right;
            free(current);
            return root;
   }
   } 
    return root;

 }
////         Handcoded by chipmaker 𖢥          ////

