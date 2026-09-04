#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int main() {
    srand(time(0));
    int arr[SIZE];
    int temp, i, j, k;
    
    for(i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }
    
    for(i = 0; i < SIZE - 1; i++) {
        for(j = 0; j < SIZE - i - 1; j++) {
            if(arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
    
    printf("Sorted array: \n");
    for(i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    
    return 0;
}