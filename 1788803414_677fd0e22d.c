#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
} Array;

Array createArray() {
    Array arr;
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        arr.data[i] = rand() % 100;
    }
    return arr;
}

void printArray(Array arr) {
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr.data[i]);
    }
    printf("\n");
}

int main() {
    Array arr = createArray();
    printArray(arr);
    return 0;
}