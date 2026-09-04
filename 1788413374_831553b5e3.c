#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Number;

typedef struct {
    Number* numbers;
    int size;
} NumberArray;

void initializeArray(NumberArray* array, int size) {
    array->size = size;
    array->numbers = (Number*)malloc(size * sizeof(Number));
}

void fillArray(NumberArray* array) {
    for (int i = 0; i < array->size; i++) {
        array->numbers[i].value = rand() % 100;
    }
}

void printArray(NumberArray* array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->numbers[i].value);
    }
    printf("\n");
}

void freeArray(NumberArray* array) {
    free(array->numbers);
}

int main() {
    srand(time(0));

    NumberArray array;
    initializeArray(&array, 10);

    fillArray(&array);
    printf("Original Array: ");
    printArray(&array);

    // Using Bubble Sort for demonstration
    for (int i = 0; i < array.size - 1; i++) {
        for (int j = 0; j < array.size - i - 1; j++) {
            if (array.numbers[j].value > array.numbers[j + 1].value) {
                Number temp = array.numbers[j];
                array.numbers[j] = array.numbers[j + 1];
                array.numbers[j + 1] = temp;
            }
        }
    }

    printf("Sorted Array: ");
    printArray(&array);

    freeArray(&array);

    return 0;
}