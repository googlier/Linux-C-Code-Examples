#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
    int (*increment)(struct Singleton*);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = 0;
        instance.increment = &increment;
        initialized = 1;
    }
    return &instance;
}

int increment(Singleton* instance) {
    instance->value++;
    return instance->value;
}

int main() {
    srand(time(0));
    int randomValue = rand() % 100;
    Singleton* instance = getInstance();
    int result = instance->increment(instance);
    printf("Random Value: %d\n", randomValue);
    printf("Incremented Value: %d\n", result);
    return 0;
}