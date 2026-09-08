#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
    int (*increment)(struct Singleton*);
} Singleton;

Singleton* getSingletonInstance() {
    static Singleton instance = {0, NULL};
    if (instance.increment == NULL) {
        instance.increment = &incrementValue;
    }
    return &instance;
}

int incrementValue(Singleton* instance) {
    instance->value++;
    return instance->value;
}

int main() {
    srand(time(NULL));

    Singleton* instance = getSingletonInstance();
    int randomValue = rand() % 100;

    printf("Initial value: %d\n", randomValue);
    instance->value = randomValue;

    printf("Incremented value: %d\n", instance->increment(instance));

    return 0;
}