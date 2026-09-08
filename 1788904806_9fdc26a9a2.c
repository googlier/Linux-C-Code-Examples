#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*getValue)();
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % 100;
        instance.getValue = &getValue;
        initialized = 1;
    }
    return &instance;
}

int getValue() {
    Singleton* instance = getInstance();
    return instance->data;
}

int main() {
    srand(time(0));
    Singleton* instance = getInstance();
    printf("Random number: %d\n", instance->getValue());
    return 0;
}