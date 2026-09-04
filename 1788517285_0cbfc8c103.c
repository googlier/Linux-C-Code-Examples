#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int data[MAX_NUM];
    int size;
} Array;

void fillArray(Array *arr, int num) {
    arr->size = num;
    srand(time(NULL));
    for (int i = 0; i < num; i++) {
        arr->data[i] = rand() % 100;
    }
}

void printArray(Array *arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void selectionSort(Array *arr) {
    for (int i = 0; i < arr->size - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < arr->size; j++) {
            if (arr->data[j] < arr->data[minIndex]) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            int temp = arr->data[minIndex];
            arr->data[minIndex] = arr->data[i];
            arr->data[i] = temp;
        }
    }
}

int main() {
    Array arr;
    int num;

    printf("Enter the number of elements: ");
    scanf("%d", &num);

    fillArray(&arr, num);
    printf("Original array: ");
    printArray(&arr);

    selectionSort(&arr);
    printf("Sorted array: ");
    printArray(&arr);

    return 0;
}