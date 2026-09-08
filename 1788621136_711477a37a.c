#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

void fillArray(int arr[], int size) {
    for(int i = 0; i < size; i++) {
        arr[i] = rand() % 100;
    }
}

void printArray(int arr[], int size) {
    for(int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    int arr[MAX_SIZE];
    int size = MAX_SIZE;

    fillArray(arr, size);
    printArray(arr, size);

    return 0;
}