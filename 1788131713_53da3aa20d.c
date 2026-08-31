```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int array[SIZE];
} Array;

void initializeArray(Array *arr) {
    srand(time(0));
    for (int i = 0; i < SIZE; i++) {
        arr->array[i] = rand() % 100;
    }
}

int linearSearch(Array *arr, int target) {
    for (int i = 0; i < SIZE; i++) {
        if (arr->array[i] == target) {
            return i;
        }
    }
    return -1;
}

int main() {
    Array arr;
    initializeArray(&arr);
    int target = arr.array[rand() % SIZE];
    int result = linearSearch(&arr, target);
    if (result != -1) {
        printf("Element found at index %d\n", result);
    } else {
        printf("Element not found\n");
    }
    return 0;
}
```