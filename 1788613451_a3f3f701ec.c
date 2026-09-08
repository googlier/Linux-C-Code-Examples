#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int main() {
    int arr[SIZE];
    srand(time(0));
    
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }
    
    int *max = &arr[0];
    for (int i = 1; i < SIZE; i++) {
        if (*max < arr[i]) {
            max = &arr[i];
        }
    }
    
    printf("The maximum number is: %d\n", *max);
    
    return 0;
}