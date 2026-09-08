#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
static int* singletonInstance = NULL;

int* getInstance() {
    if (singletonInstance == NULL) {
        singletonInstance = (int*)malloc(ARRAY_SIZE * sizeof(int));
        if (singletonInstance == NULL) {
            return NULL;
        }
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            singletonInstance[i] = rand() % 100;
        }
    }
    return singletonInstance;
}

void freeInstance() {
    if (singletonInstance != NULL) {
        free(singletonInstance);
        singletonInstance = NULL;
    }
}

int main() {
    int* instance = getInstance();
    if (instance != NULL) {
        printf("Random numbers:\n");
        for (int i = 0; i < ARRAY_SIZE; i++) {
            printf("%d ", instance[i]);
        }
        printf("\n");
        freeInstance();
    } else {
        printf("Failed to get instance.\n");
    }
    return 0;
}