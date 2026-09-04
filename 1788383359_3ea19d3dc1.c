#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int array[MAX];
    int count;
} Array;

void initArray(Array *arr) {
    arr->count = 0;
}

void insert(Array *arr, int value) {
    if (arr->count < MAX) {
        arr->array[arr->count++] = value;
    }
}

void shuffleArray(Array *arr) {
    srand(time(NULL));
    for (int i = arr->count - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr->array[i];
        arr->array[i] = arr->array[j];
        arr->array[j] = temp;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->count; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

int main() {
    Array arr;
    initArray(&arr);
    insert(&arr, 10);
    insert(&arr, 20);
    insert(&arr, 30);
    insert(&arr, 40);
    insert(&arr, 50);

    shuffleArray(&arr);

    printArray(&arr);

    return 0;
}