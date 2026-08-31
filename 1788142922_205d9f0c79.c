```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int *array;
    int size;
} DynamicArray;

DynamicArray* createDynamicArray(int size) {
    DynamicArray *da = (DynamicArray*)malloc(sizeof(DynamicArray));
    da->array = (int*)malloc(size * sizeof(int));
    da->size = size;
    for (int i = 0; i < size; i++) {
        da->array[i] = rand() % 100;
    }
    return da;
}

void printArray(DynamicArray *da) {
    for (int i = 0; i < da->size; i++) {
        printf("%d ", da->array[i]);
    }
    printf("\n");
}

void shuffleArray(DynamicArray *da) {
    srand(time(NULL));
    for (int i = da->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = da->array[i];
        da->array[i] = da->array[j];
        da->array[j] = temp;
    }
}

int main() {
    DynamicArray *da = createDynamicArray(MAX_SIZE);
    printf("Original Array: ");
    printArray(da);

    shuffleArray(da);
    printf("Shuffled Array: ");
    printArray(da);

    free(da->array);
    free(da);

    return 0;
}
```