#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int array[ARRAY_SIZE];
    int count;
} RandomArray;

void fillRandomArray(RandomArray *ra) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        ra->array[i] = rand() % 100;
    }
    ra->count = ARRAY_SIZE;
}

void printArray(RandomArray *ra) {
    for (int i = 0; i < ra->count; i++) {
        printf("%d ", ra->array[i]);
    }
    printf("\n");
}

void bubbleSort(RandomArray *ra) {
    for (int i = 0; i < ra->count - 1; i++) {
        for (int j = 0; j < ra->count - i - 1; j++) {
            if (ra->array[j] > ra->array[j + 1]) {
                int temp = ra->array[j];
                ra->array[j] = ra->array[j + 1];
                ra->array[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(0));
    RandomArray ra;
    fillRandomArray(&ra);
    printf("Unsorted array:\n");
    printArray(&ra);
    bubbleSort(&ra);
    printf("Sorted array:\n");
    printArray(&ra);
    return 0;
}