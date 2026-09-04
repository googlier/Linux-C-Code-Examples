#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Problem: Generate a random number and store it in a Singleton instance. Print the value of the Singleton instance after 5 seconds.

int main() {
    srand(time(NULL));

    Singleton *singletonInstance = getInstance();

    printf("Initial value: %d\n", singletonInstance->value);

    sleep(5);

    printf("Value after 5 seconds: %d\n", singletonInstance->value);

    return 0;
}