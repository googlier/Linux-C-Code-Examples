#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

int generateRandomNumber() {
    return rand() % MAX_NUM;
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

int main() {
    srand(time(NULL));
    int arr[MAX_NUM];
    int n = generateRandomNumber();

    for (int i = 0; i < n; i++) {
        arr[i] = generateRandomNumber();
    }

    bubbleSort(arr, n);

    printf("Sorted array:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}