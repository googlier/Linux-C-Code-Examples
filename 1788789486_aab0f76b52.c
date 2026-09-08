#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int arraySize = rand() % 10 + 1;
    int arr[arraySize];
    int i, j;

    for (i = 0; i < arraySize; i++) {
        arr[i] = rand() % 100;
    }

    for (i = 0; i < arraySize; i++) {
        for (j = i + 1; j < arraySize; j++) {
            if (arr[i] > arr[j]) {
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }

    printf("Sorted array: ");
    for (i = 0; i < arraySize; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}