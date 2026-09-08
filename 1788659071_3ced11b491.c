#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

int compare(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

void quicksort(int arr[], int low, int high) {
    if (low < high) {
        int pi = low + (rand() % (high - low + 1));
        int temp = arr[pi];
        arr[pi] = arr[high];
        arr[high] = temp;

        int i = low - 1;
        for (int j = low; j < high; j++) {
            if (arr[j] < arr[high]) {
                i++;
                temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
        temp = arr[i + 1];
        arr[i + 1] = arr[high];
        arr[high] = temp;

        int pi_val = i + 1;
        quicksort(arr, low, pi_val - 1);
        quicksort(arr, pi_val + 1, high);
    }
}

int main() {
    srand(time(NULL));
    int arr[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    quicksort(arr, 0, ARRAY_SIZE - 1);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}