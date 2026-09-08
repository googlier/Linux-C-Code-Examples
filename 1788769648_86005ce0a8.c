#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

void displaySingletonValue() {
    Singleton* instance = getInstance();
    printf("Singleton value: %d\n", instance->value);
}

int main() {
    srand(time(NULL));
    displaySingletonValue();
    return 0;
}