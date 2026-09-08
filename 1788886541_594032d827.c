#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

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
    int n = rand() % MAX_SIZE + 1;
    int arr[MAX_SIZE];

    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 100;
    }

    bubbleSort(arr, n);

    printf("Sorted array: \n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}