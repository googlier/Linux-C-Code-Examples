#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

int main() {
    srand(time(NULL));
    int arr[ARRAY_SIZE];
    int i, j, temp;

    for (i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 10000;
    }

    for (i = 0; i < ARRAY_SIZE - 1; i++) {
        for (j = i + 1; j < ARRAY_SIZE; j++) {
            if (arr[i] > arr[j]) {
                temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }

    printf("Sorted Array:\n");
    for (i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", arr[i]);
    }

    return 0;
}