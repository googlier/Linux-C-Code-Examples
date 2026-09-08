#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
static int *instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int) * ARRAY_SIZE);
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance[i] = rand() % 100;
        }
    }
    return instance;
}

// Factory Method Design Pattern
typedef int (*ArrayGenerator)(int*);

int generateRandomArray(int size) {
    int *array = (int*)malloc(sizeof(int) * size);
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
    return *array;
}

int main() {
    srand(time(NULL));

    ArrayGenerator generator = getInstance;

    int *array = generator(ARRAY_SIZE);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }

    printf("\n");

    free(array);

    return 0;
}