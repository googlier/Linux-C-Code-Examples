#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int id;
    int value;
} Item;

void swap(Item *a, Item *b) {
    Item temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSort(Item arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j].value > arr[j+1].value) {
                swap(&arr[j], &arr[j+1]);
            }
        }
    }
}

void printArray(Item arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i].id);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    int n = 10;
    Item arr[n];

    for (int i = 0; i < n; i++) {
        arr[i].id = i;
        arr[i].value = rand() % 100;
    }

    printf("Original array:\n");
    printArray(arr, n);

    bubbleSort(arr, n);

    printf("Sorted array:\n");
    printArray(arr, n);

    return 0;
}