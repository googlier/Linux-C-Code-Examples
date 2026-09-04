#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int generateRandomNumber(int range) {
    return rand() % range + 1;
}

int compare(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = generateRandomNumber(high - low) + low;
        int temp = arr[pi];
        arr[pi] = arr[high];
        arr[high] = temp;

        int pivot = arr[high];
        int i = (low - 1);

        for (int j = low; j <= high - 1; j++) {
            if (arr[j] < pivot) {
                i++;
                temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
        temp = arr[i + 1];
        arr[i + 1] = arr[high];
        arr[high] = temp;

        int piIndex = i + 1;

        quickSort(arr, low, piIndex - 1);
        quickSort(arr, piIndex + 1, high);
    }
}

int main() {
    srand(time(NULL));

    int arr[] = {10, 7, 8, 9, 1, 5};
    int n = sizeof(arr) / sizeof(arr[0]);

    quickSort(arr, 0, n - 1);

    printf("Sorted array: \n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}