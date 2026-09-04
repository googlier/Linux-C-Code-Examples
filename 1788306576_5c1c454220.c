#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int generateRandomNumber(int min, int max) {
    return min + rand() % (max - min + 1);
}

void swap(int* a, int* b) {
    int t = *a;
    *a = *b;
    *b = t;
}

void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                swap(&arr[j], &arr[j+1]);
            }
        }
    }
}

int main() {
    srand(time(0));
    int n = generateRandomNumber(5, 20);
    int arr[MAX];

    printf("Array size: %d\n", n);
    for (int i = 0; i < n; i++) {
        arr[i] = generateRandomNumber(1, 100);
        printf("%d ", arr[i]);
    }
    printf("\n");

    bubbleSort(arr, n);

    printf("Sorted array: \n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}