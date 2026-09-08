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
    void (*createInstance)(int);
} Factory;

void createInstance(int value) {
    Singleton* instance = getInstance(value);
    printf("Singleton instance with value: %d\n", instance->value);
}

Factory factory = {createInstance};

int main() {
    srand(time(0));
    int value = rand() % 100;
    factory.createInstance(value);
    return 0;
}