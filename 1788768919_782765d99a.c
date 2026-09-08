#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
    int length;
} DynamicArray;

void initialize(DynamicArray *arr) {
    arr->length = 0;
}

void add(DynamicArray *arr, int value) {
    if (arr->length < SIZE) {
        arr->data[arr->length++] = value;
    } else {
        printf("Array is full\n");
    }
}

int get(DynamicArray *arr, int index) {
    if (index >= 0 && index < arr->length) {
        return arr->data[index];
    } else {
        printf("Index out of bounds\n");
        return -1;
    }
}

void swap(DynamicArray *arr, int i, int j) {
    int temp = arr->data[i];
    arr->data[i] = arr->data[j];
    arr->data[j] = temp;
}

void sort(DynamicArray *arr) {
    for (int i = 0; i < arr->length - 1; i++) {
        for (int j = 0; j < arr->length - i - 1; j++) {
            if (arr->data[j] > arr->data[j + 1]) {
                swap(arr, j, j + 1);
            }
        }
    }
}

int main() {
    srand(time(0));
    DynamicArray arr;
    initialize(&arr);

    for (int i = 0; i < 15; i++) {
        add(&arr, rand() % 100);
    }

    sort(&arr);

    printf("Sorted array: ");
    for (int i = 0; i < arr.length; i++) {
        printf("%d ", get(&arr, i));
    }
    printf("\n");

    return 0;
}