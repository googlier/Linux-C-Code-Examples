#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int generateRandomNumber(int range) {
    return rand() % range;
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

void printArray(int arr[], int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    int n = generateRandomNumber(10) + 5;
    int arr[n];
    int i;
    for (i = 0; i < n; i++) {
        arr[i] = generateRandomNumber(100);
    }
    bubbleSort(arr, n);
    printArray(arr, n);
    return 0;
}