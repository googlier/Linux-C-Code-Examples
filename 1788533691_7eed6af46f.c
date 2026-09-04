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
        instance = (Singleton*) malloc(sizeof(Singleton));
        instance->instance = instance;
    }
    return instance;
}

void setValue(Singleton *s, int v) {
    s->value = v;
}

int getValue(Singleton *s) {
    return s->value;
}

// Problem: Generate a random number and store it in the Singleton instance

int main() {
    srand(time(0));
    int randomNumber = rand() % 100;

    Singleton *singletonInstance = getInstance();
    setValue(singletonInstance, randomNumber);

    printf("Random number stored in Singleton: %d\n", getValue(singletonInstance));

    return 0;
}