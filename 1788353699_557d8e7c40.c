#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int size;
    int *array;
} Array;

void insert(Array *arr, int value) {
    if (arr->size >= MAX_SIZE) return;
    arr->array[arr->size++] = value;
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->array[i]);
    }
    printf("\n");
}

int main() {
    Array arr = {0, NULL};
    arr.array = (int *)malloc(MAX_SIZE * sizeof(int));
    if (arr.array == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    int n, value;
    printf("Enter number of elements: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("Enter element %d: ", i + 1);
        scanf("%d", &value);
        insert(&arr, value);
    }

    printf("Original array: ");
    printArray(&arr);

    free(arr.array);
    return 0;
}