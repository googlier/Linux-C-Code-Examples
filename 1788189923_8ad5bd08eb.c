#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void bubbleSort(int arr[], int n);
int linearSearch(int arr[], int n, int key);

int main() {
    srand(time(0));
    int arr[SIZE];
    int key, index;

    for(int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 100;
    }

    printf("Original array: ");
    for(int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    bubbleSort(arr, SIZE);

    printf("Sorted array: ");
    for(int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    key = rand() % 100;
    index = linearSearch(arr, SIZE, key);

    if(index != -1) {
        printf("Element %d found at index %d\n", key, index);
    } else {
        printf("Element %d not found in array\n", key);
    }

    return 0;
}

void bubbleSort(int arr[], int n) {
    for(int i = 0; i < n-1; i++) {
        for(int j = 0; j < n-i-1; j++) {
            if(arr[j] > arr[j+1]) {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

int linearSearch(int arr[], int n, int key) {
    for(int i = 0; i < n; i++) {
        if(arr[i] == key) {
            return i;
        }
    }
    return -1;
}