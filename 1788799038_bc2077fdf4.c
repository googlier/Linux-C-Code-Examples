#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10000

// Singleton Design Pattern
static int* sharedArray = NULL;

int* getInstance() {
    if (sharedArray == NULL) {
        sharedArray = (int*)malloc(ARRAY_SIZE * sizeof(int));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            sharedArray[i] = rand() % 100;
        }
    }
    return sharedArray;
}

void freeInstance() {
    if (sharedArray != NULL) {
        free(sharedArray);
        sharedArray = NULL;
    }
}

int main() {
    srand(time(NULL));

    int* array = getInstance();
    
    int max = array[0];
    int min = array[0];
    for (int i = 1; i < ARRAY_SIZE; i++) {
        if (array[i] > max) {
            max = array[i];
        }
        if (array[i] < min) {
            min = array[i];
        }
    }

    printf("Max: %d\n", max);
    printf("Min: %d\n", min);

    freeInstance();

    return 0;
}