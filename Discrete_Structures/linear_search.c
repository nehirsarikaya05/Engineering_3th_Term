#include <stdio.h>
int linear_search(int arr[], int n, int x);
int main(void){
    int arr[5] = {3, 6, 2, 7, 4};
    int loc =linear_search(arr, 5, 7);
    printf("%d\n", loc);
}
int linear_search(int arr[], int n, int x){
    int i = 0;
    while (i < n && arr[i] != x){
        i++;
    }
    if (i == n) return -1;
    else return i;
}
