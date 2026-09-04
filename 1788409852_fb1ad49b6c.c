#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

int generateRandomNumber() {
    return rand() % SIZE;
}

void bubbleSort(int arr[], int n) {
    int i, j;
    for (i = 0; i < n-1; i++) {
        for (j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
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

int main() {
    srand(time(0));
    int arr[SIZE], key;
    for (int i = 0; i < SIZE; i++) {
        arr[i] = generateRandomNumber();
    }
    bubbleSort(arr, SIZE);
    key = generateRandomNumber();
    int result = linearSearch(arr, SIZE, key);
    if (result == -1) {
        printf("Element not found in array\n");
    } else {
        printf("Element found at index %d\n", result);
    }
    return 0;
}