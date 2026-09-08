#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

void setValue(Singleton* instance, int v) {
    instance->value = v;
}

int getValue(Singleton* instance) {
    return instance->value;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();

    int randomValue = rand() % 100;
    setValue(singleton, randomValue);

    printf("Random Value: %d\n", getValue(singleton));

    return 0;
}