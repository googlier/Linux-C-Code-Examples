#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

int compare(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = low + rand() % (high - low + 1);
        int temp = arr[pi];
        arr[pi] = arr[high];
        arr[high] = temp;
        pi = low;
        for (int j = low; j < high; j++) {
            if (arr[j] < arr[high]) {
                temp = arr[pi];
                arr[pi] = arr[j];
                arr[j] = temp;
                pi++;
            }
        }
        temp = arr[pi];
        arr[pi] = arr[high];
        arr[high] = temp;
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int main() {
    srand(time(0));
    int arr[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand();
    }
    quickSort(arr, 0, ARRAY_SIZE - 1);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    return 0;
}