#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *data;
    int size;
} Array;

typedef struct {
    Array *array;
    int (*sort)(Array*);
} Sorter;

int bubbleSort(Array *array) {
    int i, j;
    for (i = 0; i < array->size - 1; i++) {
        for (j = 0; j < array->size - i - 1; j++) {
            if (array->data[j] > array->data[j + 1]) {
                int temp = array->data[j];
                array->data[j] = array->data[j + 1];
                array->data[j + 1] = temp;
            }
        }
    }
    return 0;
}

int quickSort(Array *array, int low, int high) {
    if (low < high) {
        int pi = partition(array, low, high);
        quickSort(array, low, pi - 1);
        quickSort(array, pi + 1, high);
    }
    return 0;
}

int partition(Array *array, int low, int high) {
    int pivot = array->data[high];
    int i = (low - 1);
    int j;
    for (j = low; j <= high - 1; j++) {
        if (array->data[j] < pivot) {
            i++;
            int temp = array->data[i];
            array->data[i] = array->data[j];
            array->data[j] = temp;
        }
    }
    int temp = array->data[i + 1];
    array->data[i + 1] = array->data[high];
    array->data[high] = temp;
    return (i + 1);
}

void sortArray(Sorter *sorter, Array *array) {
    sorter->sort(array);
}

int main() {
    srand(time(0));
    Array array;
    array.data = (int *)malloc(ARRAY_SIZE * sizeof(int));
    array.size = ARRAY_SIZE;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array.data[i] = rand() % 1000;
    }

    Sorter sorter;
    sorter.array = &array;
    sorter.sort = quickSort;

    sortArray(&sorter, sorter.array);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", sorter.array->data[i]);
    }

    free(sorter.array->data);
    return 0;
}