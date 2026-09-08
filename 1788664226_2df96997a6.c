#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = value;
        instance->instance = NULL;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % ARRAY_SIZE;

    Singleton *singletonInstance = getInstance(randomValue);
    printf("Random value from Singleton: %d\n", singletonInstance->data);

    return 0;
}