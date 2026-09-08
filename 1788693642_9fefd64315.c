#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

// Singleton Design Pattern
static int *singletonArray = NULL;
static int singletonSize = 0;

int* getSingletonArray(int size) {
    if (singletonArray == NULL) {
        singletonArray = (int*)malloc(size * sizeof(int));
        for (int i = 0; i < size; i++) {
            singletonArray[i] = rand() % 100;
        }
        singletonSize = size;
    }
    return singletonArray;
}

// Factory Method Design Pattern
typedef int (*ArrayGenerator)(int size);

int generateRandomArray(int size) {
    int *array = (int*)malloc(size * sizeof(int));
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
    return array;
}

int main() {
    srand(time(NULL));

    ArrayGenerator factory = generateRandomArray;
    int *array = factory(ARRAY_SIZE);

    int *singleton = getSingletonArray(ARRAY_SIZE);

    printf("Random Array: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    printf("Singleton Array: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", singleton[i]);
    }
    printf("\n");

    free(array);
    free(singletonArray);

    return 0;
}