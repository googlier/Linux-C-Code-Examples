#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
} Array;

void fillArray(Array *arr) {
    srand(time(0));
    for (int i = 0; i < SIZE; i++) {
        arr->data[i] = rand() % 100;
    }
}

int linearSearch(Array *arr, int target) {
    for (int i = 0; i < SIZE; i++) {
        if (arr->data[i] == target) {
            return i;
        }
    }
    return -1;
}

int main() {
    Array arr;
    int target, result;

    fillArray(&arr);

    printf("Array elements:\n");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr.data[i]);
    }
    printf("\n");

    printf("Enter target value to search: ");
    scanf("%d", &target);

    result = linearSearch(&arr, target);

    if (result != -1) {
        printf("Element found at index %d\n", result);
    } else {
        printf("Element not found\n");
    }

    return 0;
}