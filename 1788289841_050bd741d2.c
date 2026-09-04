#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *data;
    int size;
} DynamicArray;

void initArray(DynamicArray *array) {
    array->data = (int *)malloc(ARRAY_SIZE * sizeof(int));
    array->size = 0;
}

void insertArray(DynamicArray *array, int value) {
    array->data[array->size++] = value;
}

void destroyArray(DynamicArray *array) {
    free(array->data);
}

void quickSort(int *arr, int low, int high) {
    if (low < high) {
        int pi = low + rand() % (high - low + 1);
        int temp = arr[pi];
        arr[pi] = arr[high];
        arr[high] = temp;
        int pivot = arr[high];
        int i = low - 1;
        for (int j = low; j < high; j++) {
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
        int pi2 = i + 1;
        quickSort(arr, low, pi2 - 1);
        quickSort(arr, pi2 + 1, high);
    }
}

int main() {
    srand(time(0));
    DynamicArray array;
    initArray(&array);
    for (int i = 0; i < ARRAY_SIZE; i++) {
        insertArray(&array, rand() % 1000);
    }
    quickSort(array.data, 0, array.size - 1);
    for (int i = 0; i < array.size; i++) {
        printf("%d ", array.data[i]);
    }
    printf("\n");
    destroyArray(&array);
    return 0;
}