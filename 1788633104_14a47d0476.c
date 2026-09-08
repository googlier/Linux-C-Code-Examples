#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

typedef struct {
    int *array;
    int size;
} Array;

typedef struct {
    Array *array;
    int (*sort)(Array*, int, int);
} Sorter;

int partition(Array *array, int low, int high) {
    int pivot = array->array[high];
    int i = (low - 1);
    for (int j = low; j <= high - 1; j++) {
        if (array->array[j] < pivot) {
            i++;
            int temp = array->array[i];
            array->array[i] = array->array[j];
            array->array[j] = temp;
        }
    }
    int temp = array->array[i + 1];
    array->array[i + 1] = array->array[high];
    array->array[high] = temp;
    return (i + 1);
}

void quickSort(Array *array, int low, int high) {
    if (low < high) {
        int pi = partition(array, low, high);
        quickSort(array, low, pi - 1);
        quickSort(array, pi + 1, high);
    }
}

int quickSortSort(Array *array, int low, int high) {
    return quickSort(array, low, high);
}

void initializeSorter(Sorter *sorter, Array *array) {
    sorter->array = array;
    sorter->sort = quickSortSort;
}

int main() {
    srand(time(NULL));
    Array array = {malloc(SIZE * sizeof(int)), SIZE};
    for (int i = 0; i < SIZE; i++) {
        array.array[i] = rand() % 1000;
    }

    Sorter sorter;
    initializeSorter(&sorter, &array);

    sorter.sort(sorter.array, 0, SIZE - 1);

    for (int i = 0; i < SIZE; i++) {
        printf("%d ", array.array[i]);
    }
    printf("\n");

    free(array.array);
    return 0;
}