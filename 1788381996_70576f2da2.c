#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int size;
    int array[ARRAY_SIZE];
} RandomArray;

RandomArray generateRandomArray() {
    RandomArray ra;
    ra.size = ARRAY_SIZE;
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        ra.array[i] = rand() % 100;
    }
    return ra;
}

void printArray(RandomArray ra) {
    for (int i = 0; i < ra.size; i++) {
        printf("%d ", ra.array[i]);
    }
    printf("\n");
}

void bubbleSort(RandomArray *ra) {
    for (int i = 0; i < ra->size - 1; i++) {
        for (int j = 0; j < ra->size - i - 1; j++) {
            if (ra->array[j] > ra->array[j + 1]) {
                int temp = ra->array[j];
                ra->array[j] = ra->array[j + 1];
                ra->array[j + 1] = temp;
            }
        }
    }
}

int main() {
    RandomArray ra = generateRandomArray();
    printf("Original array:\n");
    printArray(ra);
    bubbleSort(&ra);
    printf("Sorted array:\n");
    printArray(ra);
    return 0;
}