#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int data[MAX_NUM];
    int size;
} Array;

void initArray(Array *arr) {
    arr->size = 0;
}

void addElement(Array *arr, int value) {
    if (arr->size < MAX_NUM) {
        arr->data[arr->size++] = value;
    }
}

int* findElement(Array *arr, int value) {
    for (int i = 0; i < arr->size; i++) {
        if (arr->data[i] == value) {
            return &arr->data[i];
        }
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    Array arr;
    initArray(&arr);

    for (int i = 0; i < 10; i++) {
        int num = rand() % 100;
        addElement(&arr, num);
    }

    int target = rand() % 100;
    int *result = findElement(&arr, target);

    if (result != NULL) {
        printf("Element %d found at index %ld\n", target, result - arr.data);
    } else {
        printf("Element %d not found\n", target);
    }

    return 0;
}