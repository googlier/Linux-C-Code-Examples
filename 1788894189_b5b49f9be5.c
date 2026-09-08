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

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    Singleton* instance = getInstance();
    setValue(instance, randomValue);

    printf("Random value: %d\n", getValue(instance));

    return 0;
}