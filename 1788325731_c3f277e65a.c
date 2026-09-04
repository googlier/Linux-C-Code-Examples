#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10000

int* create_random_array(int size) {
    int* arr = (int*)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 100000;
    }
    return arr;
}

void quick_sort(int* arr, int low, int high) {
    if (low < high) {
        int pi = rand() % (high - low + 1) + low;
        int temp = arr[pi];
        arr[pi] = arr[high];
        arr[high] = temp;

        int pivot = arr[high];
        int i = (low - 1);

        for (int j = low; j <= high - 1; j++) {
            if (arr[j] < pivot) {
                i++;
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
        int temp = arr[i + 1];
        arr[i + 1] = arr[high];
        arr[high] = temp;
        int pi2 = i + 1;

        quick_sort(arr, low, pi2 - 1);
        quick_sort(arr, pi2 + 1, high);
    }
}

int main() {
    srand(time(0));
    int* arr = create_random_array(ARRAY_SIZE);
    quick_sort(arr, 0, ARRAY_SIZE - 1);
    free(arr);
    return 0;
}