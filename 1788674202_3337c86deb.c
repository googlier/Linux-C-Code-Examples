#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int val) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = val;
        instance->instance = instance;
    }
    return instance;
}

void setValue(Singleton *s, int val) {
    s->value = val;
}

int getValue(Singleton *s) {
    return s->value;
}

// Problem: Generate a random number between 1 and 100 and store it in a Singleton instance
int main() {
    srand(time(NULL));
    int randomValue = rand() % 100 + 1;

    Singleton *singleton = getInstance(randomValue);

    setValue(singleton, randomValue);
    printf("Random value stored in Singleton: %d\n", getValue(singleton));

    free(singleton);

    return 0;
}