#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int array[MAX];
    int size;
} Array;

void initializeArray(Array *arr) {
    arr->size = 0;
}

void insert(Array *arr, int value) {
    if (arr->size < MAX) {
        arr->array[arr->size++] = value;
    }
}

void displayArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Array myArray;
    initializeArray(&myArray);

    for (int i = 0; i < 10; i++) {
        insert(&myArray, rand() % 100);
    }

    printf("Original Array: ");
    displayArray(&myArray);

    int max = myArray.array[0];
    for (int i = 1; i < myArray.size; i++) {
        if (myArray.array[i] > max) {
            max = myArray.array[i];
        }
    }

    printf("Maximum Element: %d\n", max);

    return 0;
}