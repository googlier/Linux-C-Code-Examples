#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* instance = NULL;

Singleton* getInstance(int value) {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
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
    srand(time(NULL));
    int randomValue = rand() % 100;

    Singleton* mySingleton = getInstance(randomValue);
    printf("Random Value: %d\n", mySingleton->value);

    freeInstance();

    return 0;
}