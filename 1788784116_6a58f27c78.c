#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int value;
} Singleton;

static Singleton* instance = NULL;

Singleton* getInstance(int value) {
    if(instance == NULL && MAX_INSTANCE > 0) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        MAX_INSTANCE--;
    }
    return instance;
}

void freeInstance() {
    if(instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    Singleton* singletonInstance = getInstance(randomValue);

    if(singletonInstance != NULL) {
        printf("Singleton instance value: %d\n", singletonInstance->value);
    } else {
        printf("Singleton instance could not be created.\n");
    }

    freeInstance();

    return 0;
}