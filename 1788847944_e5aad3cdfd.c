#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void shuffle(int *array, size_t n) {
    if (n > 1) {
        size_t i;
        for (i = 0; i < n - 1; i++) {
            size_t j = i + rand() / (RAND_MAX / (n - i) + 1);
            int t = array[j];
            array[j] = array[i];
            array[i] = t;
        }
    }
}

int partition(int *array, int low, int high) {
    int pivot = array[high];
    int i = (low - 1);
    for (int j = low; j <= high - 1; j++) {
        if (array[j] < pivot) {
            i++;
            int t = array[i];
            array[i] = array[j];
            array[j] = t;
        }
    }
    int t = array[i + 1];
    array[i + 1] = array[high];
    array[high] = t;
    return (i + 1);
}

void quickSort(int *array, int low, int high) {
    if (low < high) {
        int pi = partition(array, low, high);
        quickSort(array, low, pi - 1);
        quickSort(array, pi + 1, high);
    }
}

int main() {
    srand(time(0));
    int array[SIZE];
    for (int i = 0; i < SIZE; i++) {
        array[i] = i + 1;
    }
    shuffle(array, SIZE);
    quickSort(array, 0, SIZE - 1);
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", array[i]);
    }
    return 0;
}