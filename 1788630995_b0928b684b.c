#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int number;
} Number;

typedef struct {
    Number* numbers;
    int size;
    int capacity;
} NumberArray;

void initArray(NumberArray* array, int initialCapacity) {
    array->numbers = (Number*)malloc(initialCapacity * sizeof(Number));
    array->size = 0;
    array->capacity = initialCapacity;
}

void addNumber(NumberArray* array, int number) {
    if (array->size >= array->capacity) {
        array->capacity *= 2;
        array->numbers = (Number*)realloc(array->numbers, array->capacity * sizeof(Number));
    }
    array->numbers[array->size].number = number;
    array->size++;
}

int getSum(NumberArray* array) {
    int sum = 0;
    for (int i = 0; i < array->size; i++) {
        sum += array->numbers[i].number;
    }
    return sum;
}

int main() {
    srand(time(NULL));
    NumberArray array;
    initArray(&array, 5);

    for (int i = 0; i < 10; i++) {
        addNumber(&array, rand() % 100);
    }

    int sum = getSum(&array);
    printf("Sum of numbers: %d\n", sum);

    free(array.numbers);
    return 0;
}