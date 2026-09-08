#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int val) {
    static Singleton *instance[MAX_INSTANCES] = { NULL };
    if (instance[0] == NULL) {
        instance[0] = (Singleton*)malloc(sizeof(Singleton));
        instance[0]->value = val;
        instance[0]->instance = instance[0];
    }
    return instance[0];
}

void setValue(Singleton *s, int val) {
    s->value = val;
}

int getValue(Singleton *s) {
    return s->value;
}

// Problem: Generate a random number and store it in a Singleton instance. Then, display the number using another function.

int main() {
    srand(time(0));
    int randomNumber = rand() % 100;

    Singleton *singleton = getInstance(randomNumber);
    setValue(singleton, randomNumber);

    printf("Random Number: %d\n", getValue(singleton));

    free(singleton);
    return 0;
}