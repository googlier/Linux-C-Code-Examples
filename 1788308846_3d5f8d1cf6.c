#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = value;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Factory {
    void (*create)(int);
} Factory;

void createSingleton(int value) {
    getInstance(value);
}

Factory factory = {createSingleton};

int main() {
    srand(time(NULL));
    int value = rand() % 100;
    factory.create(value);
    printf("Singleton value: %d\n", getInstance(value)->value);
    return 0;
}