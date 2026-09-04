#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void insertionSort(int arr[], int n) {
    int i, key, j;
    for (i = 1; i < n; i++) {
        key = arr[i];
        j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

int main() {
    srand(time(0));
    int arr[10];
    for(int i=0; i<10; i++) arr[i] = rand() % 100;
    insertionSort(arr, 10);
    for(int i=0; i<10; i++) printf("%d ", arr[i]);
    return 0;
}