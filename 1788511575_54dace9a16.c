#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

int compare(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

void quick_sort(int arr[], int low, int high) {
    if (low < high) {
        int pi = rand() % (high - low + 1) + low;
        int temp = arr[pi];
        arr[pi] = arr[high];
        arr[high] = temp;

        int i = (low - 1), j;
        for (j = low; j <= high - 1; j++) {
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
        int pi1 = i + 1;

        quick_sort(arr, low, pi1 - 1);
        quick_sort(arr, pi1 + 1, high);
    }
}

int main() {
    srand(time(0));
    int arr[ARRAY_SIZE];

    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 10000;
    }

    quick_sort(arr, 0, ARRAY_SIZE - 1);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}