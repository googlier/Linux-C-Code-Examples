#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*getRandomValue)();
} Singleton;

Singleton* singletonInstance = NULL;

Singleton* getInstance() {
    if (singletonInstance == NULL) {
        singletonInstance = (Singleton*)malloc(sizeof(Singleton));
        singletonInstance->getRandomValue = getRandomValue;
        srand(time(NULL));
    }
    return singletonInstance;
}

int getRandomValue() {
    return rand();
}

int main() {
    Singleton* instance = getInstance();
    printf("Random Value: %d\n", instance->getRandomValue());
    return 0;
}