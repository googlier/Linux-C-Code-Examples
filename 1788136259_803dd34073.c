```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *array;
    int size;
} Array;

Array createArray(int size) {
    Array arr;
    arr.array = (int *)malloc(size * sizeof(int));
    arr.size = size;
    for (int i = 0; i < size; i++) {
        arr.array[i] = rand() % 100;
    }
    return arr;
}

void printArray(Array arr) {
    for (int i = 0; i < arr.size; i++) {
        printf("%d ", arr.array[i]);
    }
    printf("\n");
}

void sortArray(Array *arr) {
    int temp;
    for (int i = 0; i < arr->size - 1; i++) {
        for (int j = 0; j < arr->size - i - 1; j++) {
            if (arr->array[j] > arr->array[j + 1]) {
                temp = arr->array[j];
                arr->array[j] = arr->array[j + 1];
                arr->array[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(0));
    Array myArray = createArray(ARRAY_SIZE);
    printf("Original Array: ");
    printArray(myArray);
    sortArray(&myArray);
    printf("Sorted Array: ");
    printArray(myArray);
    free(myArray.array);
    return 0;
}
```