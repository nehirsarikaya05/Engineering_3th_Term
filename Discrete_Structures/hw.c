
#include <stdio.h>
int count = 0;
int inv_count = 0;
int valid_count = 0;
int first_valid[8];
int found = 0;
void build_pairs(int k, int place[], int used[]);
int is_invalid(int place[]);
void print(void);
void test_case(char arr[], char label[]);
int main(void) {
    int place[8];
    int used[8] = {0};
    build_pairs(0, place, used);
    print();
    return 0;
}
void build_pairs(int k, int place[], int used[]) {
    if (k == 8) {
        count++;
        if (is_invalid(place)){
            inv_count++;
        }
        else{
            valid_count++;
            if (!found){
                for (int i = 0; i < 8; i++){
                    first_valid[i] = place[i];
                }
                found = 1;
            }
        }
        return;
    }
    for (int s = 0; s < 8; s++) {
        if (used[s]) continue;
        place[k] = s;
        used[s] = 1;
        build_pairs(k + 1, place, used);
        used[s] = 0;
    }
}
int is_invalid(int place[]){
    for (int i = 0; i < 8; i += 2){
        if ((place[i] == 0 && place[i+1] == 1) ||
            (place[i] == 1 && place[i+1] == 0)){
            return 1;
        }
    }
    return 0;
}
void test_case(char arr[], char label[]){
    int str[8];
    for (int i = 0; i < 8; i++){
        str[i] = arr[i] - 'A';
    }
    printf("%s: ", label);
    if (is_invalid(str)){
        printf("INVALID\n");
    }
    else{
        printf("VALID\n");
    }
}
void print(void){
    printf("Total seat count: %d\n", count);
    printf("Invalid seat count: %d\n", inv_count);
    printf("Valid seat count: %d\n", valid_count);

    printf("Valid example:\n");
    for (int i = 0; i < 8; i += 2){
        printf("%c %c\n", first_valid[i] + 'A', first_valid[i+1] + 'A');
    }

    printf("\nTest cases:\n");

    char valid_arr[] = {'A','C','B','D','E','H','F','G'};
    char invalid_arr[] = {'A','B','C','D','E','F','G','H'};

    test_case(valid_arr, "Valid test");
    test_case(invalid_arr, "Invalid test");
}

