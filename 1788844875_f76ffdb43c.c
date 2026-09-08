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

void setValue(Singleton* instance, int val) {
    instance->value = val;
}

int getValue(Singleton* instance) {
    return instance->value;
}

// Problem: Generate and print a random number between 1 and 100

int main() {
    srand(time(NULL));
    Singleton* instance = getInstance();
    setValue(instance, rand() % 100 + 1);
    printf("Random number: %d\n", getValue(instance));
    return 0;
}