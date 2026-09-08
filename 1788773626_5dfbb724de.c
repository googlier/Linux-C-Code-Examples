#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*increment)(struct Singleton*);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = 0;
        instance.increment = &incrementSingleton;
        initialized = 1;
    }
    return &instance;
}

int incrementSingleton(Singleton* self) {
    self->value++;
    return self->value;
}

int main() {
    srand(time(0));

    Singleton* singletonInstance = getInstance();
    int randomValue = rand() % 100;

    printf("Original value: %d\n", singletonInstance->value);
    printf("Incremented value: %d\n", singletonInstance->increment(singletonInstance));

    return 0;
}