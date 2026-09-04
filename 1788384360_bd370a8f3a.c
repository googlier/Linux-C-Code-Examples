#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int value;
} Box;

void swap(Box *a, Box *b) {
    Box temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSort(Box arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j].value > arr[j+1].value)
                swap(&arr[j], &arr[j+1]);
        }
    }
}

void printArray(Box arr[], int size) {
    for (int i = 0; i < size; i++)
        printf("%d ", arr[i].value);
    printf("\n");
}

int main() {
    srand(time(NULL));
    Box arr[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++)
        arr[i].value = rand() % 100;

    printf("Original array: \n");
    printArray(arr, ARRAY_SIZE);

    bubbleSort(arr, ARRAY_SIZE);

    printf("\nSorted array: \n");
    printArray(arr, ARRAY_SIZE);

    return 0;
}