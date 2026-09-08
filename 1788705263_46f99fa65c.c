#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
    int (*getValue)(struct Singleton*);
    void (*setValue)(struct Singleton*, int);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = 0;
        instance.getValue = &getValue;
        instance.setValue = &setValue;
        initialized = 1;
    }
    return &instance;
}

int getValue(Singleton* instance) {
    return instance->value;
}

void setValue(Singleton* instance, int val) {
    instance->value = val;
}

// Problem: Generate a random number between 1 and 100 and store it in a singleton instance

int main() {
    srand(time(0));
    Singleton* instance = getInstance();
    int randomValue = rand() % 100 + 1;
    instance->setValue(instance, randomValue);
    printf("Random value stored in singleton: %d\n", instance->getValue(instance));
    return 0;
}