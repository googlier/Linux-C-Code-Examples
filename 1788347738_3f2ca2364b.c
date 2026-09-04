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
    setValue(singleton, rand() % 100);
    printf("Random value: %d\n", getValue(singleton));

    return 0;
}