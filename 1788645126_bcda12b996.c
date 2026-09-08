#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *array;
    int size;
} RandomArray;

RandomArray createRandomArray() {
    RandomArray ra;
    ra.size = ARRAY_SIZE;
    ra.array = (int *)malloc(ra.size * sizeof(int));
    if (ra.array == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    srand(time(NULL));
    for (int i = 0; i < ra.size; i++) {
        ra.array[i] = rand() % 1000;
    }
    return ra;
}

void printArray(RandomArray ra) {
    for (int i = 0; i < ra.size; i++) {
        printf("%d ", ra.array[i]);
    }
    printf("\n");
}

void quicksort(int *arr, int low, int high) {
    if (low < high) {
        int pi = low + (high - low) / 2;
        int pivot = arr[pi];
        int i = low - 1, j = high + 1;
        while (1) {
            do {
                i++;
            } while (arr[i] < pivot);
            do {
                j--;
            } while (arr[j] > pivot);
            if (i >= j) break;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
        quicksort(arr, low, j);
        quicksort(arr, j + 1, high);
    }
}

int main() {
    RandomArray ra = createRandomArray();
    printArray(ra);
    quicksort(ra.array, 0, ra.size - 1);
    printArray(ra);
    free(ra.array);
    return 0;
}