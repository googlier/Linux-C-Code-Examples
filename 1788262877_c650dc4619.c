#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} Array;

void insert(Array *arr, int value) {
    if (arr->size >= MAX_SIZE) {
        printf("Array is full\n");
        return;
    }
    arr->data[arr->size++] = value;
}

int search(Array *arr, int value) {
    for (int i = 0; i < arr->size; i++) {
        if (arr->data[i] == value) {
            return i;
        }
    }
    return -1;
}

int main() {
    srand(time(NULL));
    Array arr = {0};
    int value;

    for (int i = 0; i < 10; i++) {
        value = rand() % 100;
        insert(&arr, value);
    }

    value = rand() % 100;
    int index = search(&arr, value);

    if (index != -1) {
        printf("Value %d found at index %d\n", value, index);
    } else {
        printf("Value %d not found\n", value);
    }

    return 0;
}