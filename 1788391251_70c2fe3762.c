#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(Singleton));
        instance->data = data;
    }
    return instance;
}

void destroyInstance() {
    Singleton *instance = getInstance(0);
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Problem: Implement a function that generates a random number between 1 and 100 and returns it as a Singleton object

int main() {
    srand(time(0));
    int randomData = rand() % 100 + 1;
    Singleton *singletonInstance = getInstance(randomData);
    printf("Random Number: %d\n", singletonInstance->data);
    destroyInstance();
    return 0;
}