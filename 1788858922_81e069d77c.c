#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE(class) class* getInstance()
#define SINGLETON_DELETE(class) void deleteInstance()

typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

SINGLETON_INSTANCE(Singleton) {
    if (instance == NULL) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        if (instance == NULL) {
            return NULL;
        }
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

SINGLETON_DELETE(Singleton) {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Problem: Generate a random number between 1 and 100 and store it in a Singleton instance
int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    if (singleton != NULL) {
        printf("Random number: %d\n", singleton->value);
        deleteInstance();
    }
    return 0;
}