#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

void shuffle(int arr[], int n) {
    srand(time(NULL));
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

void quicksort(int arr[], int low, int high) {
    if (low < high) {
        int pi = low;
        for (int i = low + 1; i <= high; i++) {
            if (arr[i] < arr[low]) {
                pi++;
                int temp = arr[i];
                arr[i] = arr[pi];
                arr[pi] = temp;
            }
        }
        int temp = arr[low];
        arr[low] = arr[pi];
        arr[pi] = temp;
        quicksort(arr, low, pi - 1);
        quicksort(arr, pi + 1, high);
    }
}

int main() {
    int arr[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = i + 1;
    }
    shuffle(arr, ARRAY_SIZE);
    quicksort(arr, 0, ARRAY_SIZE - 1);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    return 0;
}