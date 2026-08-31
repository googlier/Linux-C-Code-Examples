#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

int* findLargest(int arr[], int size);
void swap(int* a, int* b);
void selectionSort(int arr[], int size);

int main() {
    srand(time(0));
    int arr[SIZE];
    for(int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    printf("Original array: ");
    for(int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    selectionSort(arr, SIZE);

    printf("Sorted array: ");
    for(int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    int* largest = findLargest(arr, SIZE);
    if(largest != NULL) {
        printf("Largest element is %d\n", *largest);
    } else {
        printf("Error finding largest element\n");
    }

    return 0;
}

int* findLargest(int arr[], int size) {
    if(size == 0) {
        return NULL;
    }

    int* largest = &arr[0];
    for(int i = 1; i < size; i++) {
        if(arr[i] > *largest) {
            largest = &arr[i];
        }
    }

    return largest;
}

void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void selectionSort(int arr[], int size) {
    for(int i = 0; i < size - 1; i++) {
        int* min = &arr[i];
        for(int j = i + 1; j < size; j++) {
            if(arr[j] < *min) {
                min = &arr[j];
            }
        }
        swap(&arr[i], min);
    }
}