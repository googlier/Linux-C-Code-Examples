#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Number;

typedef struct {
    Number* numbers;
    int size;
} Array;

typedef struct {
    Array* array;
    int index;
} Iterator;

Iterator* createIterator(Array* array) {
    Iterator* iterator = (Iterator*)malloc(sizeof(Iterator));
    iterator->array = array;
    iterator->index = 0;
    return iterator;
}

int hasNext(Iterator* iterator) {
    return iterator->index < iterator->array->size;
}

int next(Iterator* iterator) {
    int value = iterator->array->numbers[iterator->index].value;
    iterator->index++;
    return value;
}

void freeIterator(Iterator* iterator) {
    free(iterator);
}

void shuffle(Array* array) {
    srand(time(NULL));
    for (int i = array->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Number temp = array->numbers[i];
        array->numbers[i] = array->numbers[j];
        array->numbers[j] = temp;
    }
}

int main() {
    Array array = {NULL, 0};
    array.size = 10;
    array.numbers = (Number*)malloc(array.size * sizeof(Number));
    for (int i = 0; i < array.size; i++) {
        array.numbers[i].value = i + 1;
    }

    shuffle(&array);

    Iterator* iterator = createIterator(&array);

    printf("Shuffled Array: ");
    while (hasNext(iterator)) {
        printf("%d ", next(iterator));
    }
    printf("\n");

    freeIterator(iterator);
    free(array.numbers);

    return 0;
}