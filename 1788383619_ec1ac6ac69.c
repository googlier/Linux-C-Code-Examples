#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int size;
} DynamicArray;

void init(DynamicArray *arr) {
    arr->size = 0;
}

void insert(DynamicArray *arr, int value) {
    if (arr->size < MAX_SIZE) {
        arr->data[arr->size++] = value;
    }
}

int removeElement(DynamicArray *arr, int value) {
    for (int i = 0; i < arr->size; i++) {
        if (arr->data[i] == value) {
            for (int j = i; j < arr->size - 1; j++) {
                arr->data[j] = arr->data[j + 1];
            }
            arr->size--;
            return 1;
        }
    }
    return 0;
}

void display(DynamicArray *arr) {
    printf("Array: ");
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    DynamicArray arr;
    init(&arr);

    for (int i = 0; i < 10; i++) {
        insert(&arr, rand() % 100);
    }

    display(&arr);

    int valueToRemove = arr.data[rand() % arr.size];
    if (removeElement(&arr, valueToRemove)) {
        printf("Removed %d from array\n", valueToRemove);
    } else {
        printf("Value not found in array\n");
    }

    display(&arr);

    return 0;
}