#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

void setValue(Singleton* instance, int value) {
    instance->value = value;
}

int getValue(Singleton* instance) {
    return instance->value;
}

int main() {
    srand(time(NULL));
    Singleton* singletonInstance = getInstance();
    setValue(singletonInstance, rand() % 100);
    printf("Singleton Value: %d\n", getValue(singletonInstance));
    return 0;
}