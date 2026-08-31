#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

void bubbleSort(int arr[], int n) {
    int i, j;
    for (i = 0; i < n-1; i++) {
        for (j = 0; j < n-i-1; j++) {
            if (arr[j] > arr[j+1]) {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

int linearSearch(int arr[], int n, int x) {
    int i;
    for (i = 0; i < n; i++) {
        if (arr[i] == x) {
            return i;
        }
    }
    return -1;
}

int main() {
    srand(time(NULL));
    int arr[ARRAY_SIZE];
    int x, result;

    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    bubbleSort(arr, ARRAY_SIZE);
    printf("Sorted array: \n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    printf("Enter a number to search: ");
    scanf("%d", &x);

    result = linearSearch(arr, ARRAY_SIZE, x);
    if (result == -1) {
        printf("Element not present in array\n");
    } else {
        printf("Element found at index %d\n", result);
    }

    return 0;
}