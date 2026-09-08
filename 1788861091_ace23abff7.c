#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int value;
} Singleton;

static Singleton* instance = NULL;

Singleton* getSingletonInstance(int value) {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
    }
    return instance;
}

int main() {
    srand(time(0));
    int randomValue = rand() % 100;

    Singleton* singleton = getSingletonInstance(randomValue);
    printf("Singleton value: %d\n", singleton->value);

    return 0;
}