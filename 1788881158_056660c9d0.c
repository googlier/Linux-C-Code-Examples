#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

int* randomArray(int size);
void printArray(int* array, int size);
void quickSort(int* array, int low, int high);
int partition(int* array, int low, int high);

int main() {
    srand(time(NULL));
    int* array = randomArray(ARRAY_SIZE);
    printf("Original Array:\n");
    printArray(array, ARRAY_SIZE);
    quickSort(array, 0, ARRAY_SIZE - 1);
    printf("\nSorted Array:\n");
    printArray(array, ARRAY_SIZE);
    free(array);
    return 0;
}

int* randomArray(int size) {
    int* array = (int*)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
    return array;
}

void printArray(int* array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

void quickSort(int* array, int low, int high) {
    if (low < high) {
        int pi = partition(array, low, high);
        quickSort(array, low, pi - 1);
        quickSort(array, pi + 1, high);
    }
}

int partition(int* array, int low, int high) {
    int pivot = array[high];
    int i = (low - 1);
    for (int j = low; j <= high - 1; j++) {
        if (array[j] < pivot) {
            i++;
            int temp = array[i];
            array[i] = array[j];
            array[j] = temp;
        }
    }
    int temp = array[i + 1];
    array[i + 1] = array[high];
    array[high] = temp;
    return (i + 1);
}