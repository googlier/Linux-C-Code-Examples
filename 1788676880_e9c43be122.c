#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

int* generateRandomArray(int size) {
    int *array = (int*)malloc(size * sizeof(int));
    srand(time(0));
    for(int i = 0; i < size; i++) {
        array[i] = rand() % 1000;
    }
    return array;
}

void bubbleSort(int* arr, int size) {
    for(int i = 0; i < size-1; i++) {
        for(int j = 0; j < size-i-1; j++) {
            if(arr[j] > arr[j+1]) {
                int temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
            }
        }
    }
}

int main() {
    int size = MAX_SIZE;
    int *array = generateRandomArray(size);
    bubbleSort(array, size);
    for(int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    free(array);
    return 0;
}