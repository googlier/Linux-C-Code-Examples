#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*increment)(struct Singleton*);
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = 0;
        instance->increment = &increment;
    }
    return instance;
}

int increment(Singleton* instance) {
    instance->value++;
    return instance->value;
}

int main() {
    srand(time(0));
    int randomValue = rand() % 100;
    Singleton* instance = getInstance();
    instance->value = randomValue;
    printf("Initial value: %d\n", instance->value);
    int newValue = instance->increment(instance);
    printf("New value after increment: %d\n", newValue);
    free(instance);
    return 0;
}