#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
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
            if (arr[j].value > arr[j+1].value)
                swap(&arr[j], &arr[j+1]);
        }
    }
}

void printArray(Item arr[], int size) {
    for (int i = 0; i < size; i++)
        printf("%d ", arr[i].value);
    printf("\n");
}

int main() {
    srand(time(0));
    Item array[ARRAY_SIZE];

    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i].value = rand() % 100;
    }

    printf("Original array: \n");
    printArray(array, ARRAY_SIZE);

    bubbleSort(array, ARRAY_SIZE);

    printf("Sorted array: \n");
    printArray(array, ARRAY_SIZE);

    return 0;
}