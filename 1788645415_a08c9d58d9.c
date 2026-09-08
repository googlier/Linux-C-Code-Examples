#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

void shuffle(int arr[], int n) {
    srand(time(0));
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

int* bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
    return arr;
}

int main() {
    int arr[ARRAY_SIZE] = {5, 2, 9, 1, 5, 6};
    int n = ARRAY_SIZE;
    shuffle(arr, n);
    int* sortedArr = bubbleSort(arr, n);
    for (int i = 0; i < n; i++) {
        printf("%d ", sortedArr[i]);
    }
    return 0;
}