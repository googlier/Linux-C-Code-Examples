#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int numbers[MAX_NUM];
    int size;
} NumberArray;

void initializeArray(NumberArray *array) {
    array->size = rand() % MAX_NUM + 1;
    for (int i = 0; i < array->size; i++) {
        array->numbers[i] = rand() % 1000;
    }
}

void printArray(NumberArray *array) {
    printf("Array: ");
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->numbers[i]);
    }
    printf("\n");
}

void bubbleSort(NumberArray *array) {
    for (int i = 0; i < array->size - 1; i++) {
        for (int j = 0; j < array->size - i - 1; j++) {
            if (array->numbers[j] > array->numbers[j + 1]) {
                int temp = array->numbers[j];
                array->numbers[j] = array->numbers[j + 1];
                array->numbers[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(0));
    NumberArray array;
    initializeArray(&array);
    printArray(&array);
    bubbleSort(&array);
    printArray(&array);
    return 0;
}