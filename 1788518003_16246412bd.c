#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int number;
} NumberHolder;

typedef struct {
    NumberHolder* numbers;
    int count;
    int capacity;
} NumberCollection;

void initCollection(NumberCollection* collection, int initialCapacity) {
    collection->numbers = (NumberHolder*)malloc(initialCapacity * sizeof(NumberHolder));
    collection->count = 0;
    collection->capacity = initialCapacity;
}

void addNumber(NumberCollection* collection, int number) {
    if (collection->count >= collection->capacity) {
        collection->capacity *= 2;
        collection->numbers = (NumberHolder*)realloc(collection->numbers, collection->capacity * sizeof(NumberHolder));
    }
    collection->numbers[collection->count].number = number;
    collection->count++;
}

int getNumberAt(NumberCollection* collection, int index) {
    if (index < 0 || index >= collection->count) {
        return -1;
    }
    return collection->numbers[index].number;
}

void freeCollection(NumberCollection* collection) {
    free(collection->numbers);
}

int main() {
    srand(time(NULL));

    NumberCollection numbers;
    initCollection(&numbers, 5);

    for (int i = 0; i < 10; i++) {
        addNumber(&numbers, rand() % 100);
    }

    for (int i = 0; i < 10; i++) {
        printf("Number at index %d: %d\n", i, getNumberAt(&numbers, i));
    }

    freeCollection(&numbers);

    return 0;
}