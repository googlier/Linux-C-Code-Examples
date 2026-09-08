#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(ARRAY_SIZE * sizeof(int));
        if (instance == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }
        srand(time(0));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance[i] = rand() % 100;
        }
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    int* myArray = getInstance();
    printf("Random numbers in array:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", myArray[i]);
    }
    printf("\n");
    freeInstance();
    return 0;
}