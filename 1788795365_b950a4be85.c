#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NUMS 100

typedef struct {
    int *arr;
    int size;
} DynamicArray;

void initArray(DynamicArray *da, int initialSize) {
    da->arr = (int *)malloc(initialSize * sizeof(int));
    da->size = initialSize;
}

void addElement(DynamicArray *da, int value) {
    if (da->arr == NULL) {
        initArray(da, 1);
    } else if (da->size == 1 && da->arr[0] != 0) {
        da->arr = (int *)realloc(da->arr, 2 * sizeof(int));
        da->arr[1] = da->arr[0];
        da->arr[0] = 0;
        da->size = 2;
    }
    da->arr[da->size - 1] = value;
    da->size++;
}

int getSum(DynamicArray *da) {
    int sum = 0;
    for (int i = 0; i < da->size; i++) {
        sum += da->arr[i];
    }
    return sum;
}

int main() {
    DynamicArray da;
    initArray(&da, 0);

    for (int i = 0; i < MAX_NUMS; i++) {
        addElement(&da, rand() % 100);
    }

    int totalSum = getSum(&da);

    printf("Total Sum: %d\n", totalSum);

    free(da.arr);
    return 0;
}