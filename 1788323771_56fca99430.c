#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

void quicksort(int arr[], int low, int high) {
    if (low < high) {
        int pi = rand() % (high - low + 1) + low;
        int temp = arr[pi];
        arr[pi] = arr[high];
        arr[high] = temp;

        int i = (low - 1);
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
        int pi2 = i + 1;

        quicksort(arr, low, pi2 - 1);
        quicksort(arr, pi2 + 1, high);
    }
}

int main() {
    srand(time(0));
    int arr[MAX_SIZE];
    for (int i = 0; i < MAX_SIZE; i++) {
        arr[i] = rand() % 1000;
    }

    printf("Original array:\n");
    for (int i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    quicksort(arr, 0, MAX_SIZE - 1);

    printf("Sorted array:\n");
    for (int i = 0; i < MAX_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}