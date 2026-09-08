#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int value;
} Singleton;

static Singleton* instance = NULL;
static int instance_count = 0;

Singleton* getInstance(int value) {
    if (instance_count < MAX_INSTANCE) {
        if (instance == NULL) {
            instance = (Singleton*)malloc(sizeof(Singleton));
        }
        instance->value = value;
        instance_count++;
    }
    return instance;
}

void releaseInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
    instance_count = 0;
}

// Problem: Generate and display a random number between 1 and 100

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100 + 1;
    printf("Random Number: %d\n", randomNumber);

    // Using Singleton Pattern to ensure only one instance is created
    Singleton* singletonInstance = getInstance(randomNumber);
    printf("Singleton Value: %d\n", singletonInstance->value);

    releaseInstance();

    return 0;
}