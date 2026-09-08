#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int main() {
    srand(time(NULL));
    int arr[SIZE];
    int i, j, temp;

    for(i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    for(i = 0; i < SIZE-1; i++) {
        for(j = i+1; j < SIZE; j++) {
            if(arr[i] > arr[j]) {
                temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }

    printf("Sorted array: ");
    for(i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}