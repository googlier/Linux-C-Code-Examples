```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VALUE 100

int* generateRandomArray(int size) {
    int *array = (int*)malloc(size * sizeof(int));
    srand(time(NULL));
    for(int i = 0; i < size; i++) {
        array[i] = rand() % (MAX_VALUE + 1);
    }
    return array;
}

void bubbleSort(int *array, int size) {
    for(int i = 0; i < size - 1; i++) {
        for(int j = 0; j < size - i - 1; j++) {
            if(array[j] > array[j + 1]) {
                int temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
            }
        }
    }
}

int binarySearch(int *array, int size, int target) {
    int low = 0;
    int high = size - 1;
    while(low <= high) {
        int mid = low + (high - low) / 2;
        if(array[mid] == target) {
            return mid;
        } else if(array[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

int main() {
    int size = 10;
    int *array = generateRandomArray(size);
    bubbleSort(array, size);
    int target = array[rand() % size];
    int result = binarySearch(array, size, target);
    printf("Array: ");
    for(int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\nTarget: %d\n", target);
    printf("Result: %d\n", result);
    free(array);
    return 0;
}
```