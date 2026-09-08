#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

int generateRandomNumber(int min, int max) {
    return min + rand() % (max - min + 1);
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = generateRandomNumber(low, high);
        int temp = arr[pi];
        arr[pi] = arr[high];
        arr[high] = temp;

        pi = low;
        for (int j = low; j < high; j++) {
            if (arr[j] < arr[high]) {
                temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
                i++;
            }
        }
        temp = arr[i];
        arr[i] = arr[high];
        arr[high] = temp;

        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int main() {
    srand(time(NULL));
    int n = generateRandomNumber(5, 20);
    int arr[MAX_NUM];

    for (int i = 0; i < n; i++) {
        arr[i] = generateRandomNumber(1, 1000);
    }

    printf("Original array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    quickSort(arr, 0, n - 1);

    printf("Sorted array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}