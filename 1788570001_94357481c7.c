#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
} Array;

typedef struct {
    Array *array;
    int (*getRandomIndex)(void);
} RandomAccess;

int getRandomIndex(void) {
    return rand() % ARRAY_SIZE;
}

void initializeArray(Array *arr) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr->data[i] = i + 1;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Array arr;
    RandomAccess ra;
    ra.array = &arr;
    ra.getRandomIndex = getRandomIndex;

    initializeArray(&arr);
    printArray(&arr);

    for (int i = 0; i < 5; i++) {
        int index = ra.getRandomIndex();
        printf("Random index: %d, Value: %d\n", index, ra.array->data[index]);
    }

    return 0;
}