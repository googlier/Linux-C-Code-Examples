#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int number;
} Number;

typedef struct {
    Number* numbers;
    int size;
} NumberArray;

typedef struct {
    void (*add)(NumberArray*, int);
    int (*get)(NumberArray*, int);
    void (*remove)(NumberArray*, int);
} NumberArrayInterface;

void numberArrayAdd(NumberArray* array, int number) {
    array->numbers = realloc(array->numbers, (array->size + 1) * sizeof(Number));
    array->numbers[array->size].number = number;
    array->size++;
}

int numberArrayGet(NumberArray* array, int index) {
    if (index >= 0 && index < array->size) {
        return array->numbers[index].number;
    }
    return -1;
}

void numberArrayRemove(NumberArray* array, int index) {
    if (index >= 0 && index < array->size) {
        for (int i = index; i < array->size - 1; i++) {
            array->numbers[i] = array->numbers[i + 1];
        }
        array->size--;
        array->numbers = realloc(array->numbers, array->size * sizeof(Number));
    }
}

NumberArrayInterface numberArrayInterface = {
    numberArrayAdd,
    numberArrayGet,
    numberArrayRemove
};

int main() {
    srand(time(NULL));
    NumberArray array = {NULL, 0};
    NumberArrayInterface* interface = &numberArrayInterface;

    for (int i = 0; i < 10; i++) {
        interface->add(&array, rand() % 100);
    }

    for (int i = 0; i < array.size; i++) {
        printf("Number at index %d: %d\n", i, interface->get(&array, i));
    }

    for (int i = 0; i < array.size / 2; i++) {
        interface->remove(&array, 0);
    }

    for (int i = 0; i < array.size; i++) {
        printf("Number at index %d: %d\n", i, interface->get(&array, i));
    }

    free(array.numbers);
    return 0;
}