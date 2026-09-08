#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Pattern
static int* sharedArray = NULL;

int* getInstance() {
    if (sharedArray == NULL) {
        sharedArray = (int*)malloc(ARRAY_SIZE * sizeof(int));
        if (sharedArray == NULL) {
            exit(1);
        }
    }
    return sharedArray;
}

// Factory Pattern
typedef int (*ArrayGenerator)(int*);

int* generateRandomArray(int size) {
    int* array = (int*)malloc(size * sizeof(int));
    if (array == NULL) {
        exit(1);
    }
    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }
    return array;
}

int* generateSortedArray(int size) {
    int* array = (int*)malloc(size * sizeof(int));
    if (array == NULL) {
        exit(1);
    }
    for (int i = 0; i < size; i++) {
        array[i] = i;
    }
    return array;
}

int main() {
    srand(time(NULL));
    ArrayGenerator generators[] = {generateRandomArray, generateSortedArray};
    int numGenerators = sizeof(generators) / sizeof(generators[0]);

    for (int i = 0; i < numGenerators; i++) {
        int* array = generators[i](ARRAY_SIZE);
        int* sharedArrayInstance = getInstance();
        for (int j = 0; j < ARRAY_SIZE; j++) {
            sharedArrayInstance[j] = array[j];
        }
        free(array);
        printf("Generated and stored array instance %d\n", i + 1);
    }

    int* finalArray = getInstance();
    printf("Final array contents:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", finalArray[i]);
    }
    printf("\n");

    free(finalArray);
    return 0;
}