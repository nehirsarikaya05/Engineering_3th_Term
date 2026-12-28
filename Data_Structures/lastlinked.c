#include <stdio.h>
#include <stdlib.h>
struct node{
    int data;
    struct node *next;
    struct node *last;
};
struct node *insert(struct node *start);
void display(struct node *start);
int main(void){
    int count = 0;
    scanf("%d", &count);
    struct node *main = NULL;
    for (int i = 0; i < count; i++){
        main = insert(main);
    }
    display(main);
}
struct node *insert(struct node *start){
    int val = 0;
    scanf("%d", &val);
    struct node *new = (struct node *)malloc(sizeof(struct node));
    new -> data = val;
    new -> next = NULL;
    new -> last = NULL;
    if (start == NULL) return new;
    struct node *traverse = start;
    while (traverse -> next != NULL){
        traverse = traverse -> next;
    }
    traverse -> next = new;
    traverse = start;
    while (traverse -> next != NULL){
        traverse -> last = new;
        traverse = traverse -> next;
    }
    return start;
}
void display(struct node *start){
    if (start == NULL) return;
    while (start != NULL){
        printf("%d\n", start -> data);
        start = start -> next;
    }
}