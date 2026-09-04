#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

void swap(int *xp, int *yp) {
    int temp = *xp;
    *xp = *yp;
    *yp = temp;
}

void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1])
                swap(&arr[j], &arr[j+1]);
        }
    }
}

int main() {
    srand(time(0));
    int arr[MAX_NUM];
    int n = 10; // Generate random numbers

    for(int i=0; i<n; i++)
        arr[i] = rand() % MAX_NUM;

    bubbleSort(arr, n);

    printf("Sorted array: \n");
    for(int i=0; i<n; i++)
        printf("%d ", arr[i]);

    return 0;
}