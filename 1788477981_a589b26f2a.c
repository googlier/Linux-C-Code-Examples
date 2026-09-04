#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void bubbleSort(int arr[], int n);
int linearSearch(int arr[], int n, int x);
int generateRandomNumber(int lower, int upper);

int main() {
    int arr[SIZE];
    srand(time(0));
    printf("Original array: ");
    for (int i = 0; i < SIZE; i++) {
        arr[i] = generateRandomNumber(1, 100);
        printf("%d ", arr[i]);
    }
    bubbleSort(arr, SIZE);
    printf("\nSorted array: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", arr[i]);
    }
    int searchElement = generateRandomNumber(1, 100);
    int result = linearSearch(arr, SIZE, searchElement);
    if (result == -1) {
        printf("\nElement %d not found", searchElement);
    } else {
        printf("\nElement %d found at index %d", searchElement, result);
    }
    return 0;
}

void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int linearSearch(int arr[], int n, int x) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == x) {
            return i;
        }
    }
    return -1;
}

int generateRandomNumber(int lower, int upper) {
    return (rand() % (upper - lower + 1)) + lower;
}