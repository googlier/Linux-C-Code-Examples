#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int data[MAX_NUM];
    int size;
} DynamicArray;

void initialize(DynamicArray *arr) {
    arr->size = 0;
}

int add(DynamicArray *arr, int value) {
    if (arr->size >= MAX_NUM) {
        return -1;
    }
    arr->data[arr->size++] = value;
    return 0;
}

int removeElement(DynamicArray *arr, int value) {
    for (int i = 0; i < arr->size; i++) {
        if (arr->data[i] == value) {
            for (int j = i; j < arr->size - 1; j++) {
                arr->data[j] = arr->data[j + 1];
            }
            arr->size--;
            return 0;
        }
    }
    return -1;
}

int find(DynamicArray *arr, int value) {
    for (int i = 0; i < arr->size; i++) {
        if (arr->data[i] == value) {
            return i;
        }
    }
    return -1;
}

int main() {
    srand(time(0));
    DynamicArray arr;
    initialize(&arr);

    for (int i = 0; i < 10; i++) {
        int num = rand() % 100;
        add(&arr, num);
    }

    printf("Array elements: ");
    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.data[i]);
    }
    printf("\n");

    int searchValue = rand() % 100;
    int index = find(&arr, searchValue);
    if (index != -1) {
        printf("Found %d at index %d\n", searchValue, index);
    } else {
        printf("Element not found\n");
    }

    int removeValue = arr.data[rand() % arr.size];
    if (removeElement(&arr, removeValue) == 0) {
        printf("Removed %d\n", removeValue);
    } else {
        printf("Element not found\n");
    }

    printf("Updated array elements: ");
    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.data[i]);
    }
    printf("\n");

    return 0;
}