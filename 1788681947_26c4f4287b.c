#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int data[MAX];
    int size;
} Array;

typedef struct {
    Array *array;
} ArrayHolder;

Array* createArray() {
    Array *arr = (Array*)malloc(sizeof(Array));
    arr->size = 0;
    return arr;
}

void addToArray(Array *arr, int value) {
    if (arr->size < MAX) {
        arr->data[arr->size++] = value;
    }
}

void destroyArray(Array *arr) {
    free(arr);
}

void displayArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

ArrayHolder* createArrayHolder() {
    ArrayHolder *holder = (ArrayHolder*)malloc(sizeof(ArrayHolder));
    holder->array = createArray();
    return holder;
}

void addToArrayHolder(ArrayHolder *holder, int value) {
    addToArray(holder->array, value);
}

void destroyArrayHolder(ArrayHolder *holder) {
    destroyArray(holder->array);
    free(holder);
}

int main() {
    srand(time(0));
    ArrayHolder *holder = createArrayHolder();

    for (int i = 0; i < 10; i++) {
        addToArrayHolder(holder, rand() % 100);
    }

    displayArray(holder->array);

    destroyArrayHolder(holder);

    return 0;
}