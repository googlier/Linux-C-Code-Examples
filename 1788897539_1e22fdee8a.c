#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*getInstance)();
} Singleton;

Singleton* getInstance();

Singleton* instance = NULL;

Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->getInstance = getInstance;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    Singleton* singletonInstance = getInstance();
    singletonInstance->data = randomValue;

    printf("Random Value: %d\n", singletonInstance->data);

    return 0;
}