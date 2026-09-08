#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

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
    srand(time(0));
    int n = rand() % 10 + 1;
    int arr[MAX_NUM];
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % MAX_NUM;
    }
    bubbleSort(arr, n);
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    return 0;
}