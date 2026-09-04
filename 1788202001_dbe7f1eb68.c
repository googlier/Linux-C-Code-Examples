#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int value;
    int instances;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instances < MAX_INSTANCE) {
        instance.instances++;
        instance.value = rand() % 100;
    }
    return &instance;
}

void printValue() {
    Singleton* instance = getInstance();
    printf("Value: %d\n", instance->value);
}

int main() {
    srand(time(NULL));
    printValue();
    return 0;
}