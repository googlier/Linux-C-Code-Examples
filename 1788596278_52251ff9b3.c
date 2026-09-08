#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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
        instance->instance = instance;
    }
    return instance;
}

void setValue(Singleton *singleton, int value) {
    singleton->data = value;
}

int getValue(Singleton *singleton) {
    return singleton->data;
}

int main() {
    srand(time(0));
    int randomValue = rand() % 100;

    Singleton *singleton = getInstance(randomValue);
    setValue(singleton, randomValue + 50);

    printf("Singleton Data: %d\n", getValue(singleton));

    return 0;
}