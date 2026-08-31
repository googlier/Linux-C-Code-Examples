#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Factory Design Pattern
typedef struct {
    Singleton* (*createSingleton)();
} Factory;

Factory factory = {
    .createSingleton = getInstance
};

int main() {
    srand(time(NULL));

    Singleton* singleton = factory.createSingleton();
    printf("Singleton Value: %d\n", singleton->value);

    return 0;
}