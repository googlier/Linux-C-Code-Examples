#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCE 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCE) {
        instance.value = rand() % 100;
        instanceCount++;
    }
    return &instance;
}

void displayValue(Singleton* instance) {
    printf("Value: %d\n", instance->value);
}

int main() {
    srand(time(NULL));

    Singleton* instance1 = getInstance();
    displayValue(instance1);

    Singleton* instance2 = getInstance();
    displayValue(instance2);

    return 0;
}