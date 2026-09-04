#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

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

int main() {
    srand(time(NULL));
    int n = rand() % (MAX - 1) + 2;
    int arr[n];
    int i;

    printf("Array size: %d\n", n);
    for (i = 0; i < n; i++) {
        arr[i] = rand() % MAX;
        printf("%d ", arr[i]);
    }
    printf("\n");

    bubbleSort(arr, n);

    printf("Sorted array: \n");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}