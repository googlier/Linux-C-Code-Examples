#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int generateRandomNumber(int lower, int upper) {
    srand(time(0));
    return (rand() % (upper - lower + 1)) + lower;
}

void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int linearSearch(int arr[], int n, int target) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == target) {
            return i;
        }
    }
    return -1;
}

int main() {
    int lower = 1;
    int upper = 100;
    int n = generateRandomNumber(lower, upper);
    int arr[n];
    int target = generateRandomNumber(lower, upper);

    for (int i = 0; i < n; i++) {
        arr[i] = generateRandomNumber(lower, upper);
    }

    bubbleSort(arr, n);

    int result = linearSearch(arr, n, target);

    if (result != -1) {
        printf("Element found at index %d\n", result);
    } else {
        printf("Element not found\n");
    }

    return 0;
}