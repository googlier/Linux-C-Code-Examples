#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
static int *sharedArray = NULL;

int* getInstance() {
    if (sharedArray == NULL) {
        sharedArray = (int*)malloc(ARRAY_SIZE * sizeof(int));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            sharedArray[i] = rand() % 100;
        }
    }
    return sharedArray;
}

int main() {
    srand(time(NULL));
    int* array = getInstance();

    printf("Shared Array: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    return 0;
}