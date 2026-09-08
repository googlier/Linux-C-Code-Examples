#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
} Array;

typedef struct {
    Array *arr;
    int index;
} Iterator;

Iterator* createIterator(Array *array) {
    Iterator *iterator = (Iterator*)malloc(sizeof(Iterator));
    iterator->arr = array;
    iterator->index = 0;
    return iterator;
}

int hasNext(Iterator *iterator) {
    return iterator->index < SIZE;
}

int next(Iterator *iterator) {
    return iterator->arr->data[iterator->index++];
}

void shuffleArray(Array *array) {
    srand(time(NULL));
    for (int i = SIZE - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = array->data[i];
        array->data[i] = array->data[j];
        array->data[j] = temp;
    }
}

int main() {
    Array array;
    for (int i = 0; i < SIZE; i++) {
        array.data[i] = i + 1;
    }

    printf("Original array: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", array.data[i]);
    }
    printf("\n");

    shuffleArray(&array);

    printf("Shuffled array: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", array.data[i]);
    }
    printf("\n");

    Iterator *iterator = createIterator(&array);
    printf("Iterated array: ");
    while (hasNext(iterator)) {
        printf("%d ", next(iterator));
    }
    printf("\n");

    free(iterator);
    return 0;
}