#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

typedef struct {
    int* data;
    int size;
} Array;

typedef struct {
    Array array;
    int sum;
} SumCalculator;

void initArray(Array* arr, int size) {
    arr->data = (int*)malloc(size * sizeof(int));
    arr->size = size;
    srand(time(0));
    for (int i = 0; i < size; i++) {
        arr->data[i] = rand() % 100;
    }
}

void printArray(Array* arr) {
    for (int i = 0; i < arr->size; i++) {
        printf("%d ", arr->data[i]);
    }
    printf("\n");
}

void calculateSum(SumCalculator* calc) {
    calc->sum = 0;
    for (int i = 0; i < calc->array.size; i++) {
        calc->sum += calc->array.data[i];
    }
}

void cleanUp(SumCalculator* calc) {
    free(calc->array.data);
}

int main() {
    SumCalculator calc;
    initArray(&calc.array, ARRAY_SIZE);
    printArray(&calc.array);
    calculateSum(&calc);
    printf("Sum: %d\n", calc.sum);
    cleanUp(&calc);
    return 0;
}