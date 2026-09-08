#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int* data;
    int size;
} Array;

void initializeArray(Array* arr) {
    arr->data = (int*)malloc(ARRAY_SIZE * sizeof(int));
    arr->size = ARRAY_SIZE;
}

void populateArray(Array* arr) {
    srand(time(NULL));
    for (int i = 0; i < arr->size; i++) {
        arr->data[i] = rand() % 100;
    }
}

int linearSearch(Array* arr, int target) {
    for (int i = 0; i < arr->size; i++) {
        if (arr->data[i] == target) {
            return i;
        }
    }
    return -1;
}

void displayArray(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

int main() {
    Array arr;
    initializeArray(&arr);
    populateArray(&arr);
    printf("Random Array: ");
    displayArray(&arr);
    int target = arr.data[rand() % arr.size];
    printf("Target: %d\n", target);
    int index = linearSearch(&arr, target);
    if (index != -1) {
        printf("Element found at index %d\n", index);
    } else {
        printf("Element not found\n");
    }
    free(arr.data);
    return 0;
}