#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getSingletonInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    
    Singleton* singletonInstance = getSingletonInstance();
    printf("Singleton Value: %d\n", singletonInstance->value);

    return 0;
}