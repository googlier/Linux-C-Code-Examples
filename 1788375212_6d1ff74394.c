#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

void displayValue(Singleton* instance) {
    printf("Value: %d\n", instance->value);
}

int main() {
    srand(time(NULL));

    Singleton* instance = getInstance();
    displayValue(instance);

    return 0;
}