#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

// Factory Design Pattern
typedef struct {
    void (*create)(int* array);
} ArrayFactory;

void ArrayFactory_init(ArrayFactory* factory, void (*create)(int* array)) {
    factory->create = create;
}

void createRandomArray(int* array) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }
}

int main() {
    srand(time(NULL));

    ArrayFactory arrayFactory;
    ArrayFactory_init(&arrayFactory, createRandomArray);

    int array[ARRAY_SIZE];
    arrayFactory.create(array);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }

    return 0;
}