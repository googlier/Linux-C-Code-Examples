#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int size;
} Array;

void initArray(Array *arr) {
    arr->size = 0;
}

void addElement(Array *arr, int value) {
    if (arr->size < SIZE) {
        arr->data[arr->size++] = value;
    }
}

int linearSearch(Array *arr, int value) {
    for (int i = 0; i < arr->size; i++) {
        if (arr->data[i] == value) {
            return i;
        }
    }
    return -1;
}

int main() {
    srand(time(0));
    Array arr;
    initArray(&arr);

    for (int i = 0; i < 5; i++) {
        addElement(&arr, rand() % 100);
    }

    int searchValue = rand() % 100;
    int index = linearSearch(&arr, searchValue);

    if (index != -1) {
        printf("Value %d found at index %d\n", searchValue, index);
    } else {
        printf("Value %d not found\n", searchValue);
    }

    return 0;
}