```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int arr[10], i, j, min_idx, temp;

    // Fill array with random numbers
    for (i = 0; i < 10; i++) {
        arr[i] = rand() % 100;
    }

    // Bubble sort algorithm
    for (i = 0; i < 9; i++) {
        min_idx = i;
        for (j = i + 1; j < 10; j++) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        temp = arr[min_idx];
        arr[min_idx] = arr[i];
        arr[i] = temp;
    }

    // Print sorted array
    printf("Sorted array: ");
    for (i = 0; i < 10; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    return 0;
}
```