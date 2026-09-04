#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

int main() {
    srand(time(NULL));
    int array[ARRAY_SIZE];
    int i, j, temp, pivot;

    // Generate random array
    for (i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 1000;
    }

    // Shuffle array
    for (i = ARRAY_SIZE - 1; i > 0; i--) {
        j = rand() % (i + 1);
        temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }

    // Quick sort
    int quick_sort(int arr[], int low, int high) {
        if (low < high) {
            pivot = arr[high];
            int i = (low - 1);
            for (j = low; j <= high - 1; j++) {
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
            return (i + 1);
        }
        return -1;
    }

    int partition_index = quick_sort(array, 0, ARRAY_SIZE - 1);
    if (partition_index != -1) {
        printf("Array sorted successfully\n");
    } else {
        printf("Array sorting failed\n");
    }

    return 0;
}