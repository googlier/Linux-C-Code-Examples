#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
} Array;

Array* createArray() {
    Array* arr = (Array*)malloc(sizeof(Array));
    for (int i = 0; i < SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
    return arr;
}

void printArray(Array* arr) {
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

Array* reverseArray(Array* arr) {
    Array* reversed = (Array*)malloc(sizeof(Array));
    for (int i = 0; i < SIZE; i++) {
        reversed->data[i] = arr->data[SIZE - 1 - i];
    }
    return reversed;
}

int main() {
    srand(time(NULL));
    Array* original = createArray();
    printArray(original);
    Array* reversed = reverseArray(original);
    printArray(reversed);
    free(original);
    free(reversed);
    return 0;
}