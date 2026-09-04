#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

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
                int t = arr[i];
                arr[i] = arr[j];
                arr[j] = t;
            }
        }
        int t = arr[i + 1];
        arr[i + 1] = arr[high];
        arr[high] = t;

        int pi1 = i + 1;
        quicksort(arr, low, pi1 - 1);
        quicksort(arr, pi1 + 1, high);
    }
}

int main() {
    srand(time(0));
    int arr[MAX];
    for (int i = 0; i < MAX; i++) {
        arr[i] = rand() % MAX;
    }

    printf("Original array:\n");
    for (int i = 0; i < MAX; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    quicksort(arr, 0, MAX - 1);

    printf("Sorted array:\n");
    for (int i = 0; i < MAX; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}