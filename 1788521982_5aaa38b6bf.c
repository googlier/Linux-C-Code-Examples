#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
} Array;

typedef struct {
    Array array;
    int (*search)(struct Array*, int);
} Container;

int linearSearch(Array* array, int value) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        if (array->data[i] == value) {
            return i;
        }
    }
    return -1;
}

void initializeArray(Array* array) {
    srand(time(0));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array->data[i] = rand() % 100;
    }
}

int main() {
    Container container;
    initializeArray(&container.array);
    container.search = linearSearch;

    int value = rand() % 100;
    int index = container.search(&container.array, value);

    if (index != -1) {
        printf("Value %d found at index %d\n", value, index);
    } else {
        printf("Value %d not found\n", value);
    }

    return 0;
}