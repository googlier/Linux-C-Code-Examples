#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*generateRandomValue)(struct Singleton*);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        srand(time(NULL));
        instance.value = rand() % 100;
        instance.generateRandomValue = &generateRandomValue;
        initialized = 1;
    }
    return &instance;
}

int generateRandomValue(Singleton* instance) {
    return rand() % 100;
}

int main() {
    Singleton* instance = getInstance();
    printf("Random Value: %d\n", instance->generateRandomValue(instance));
    return 0;
}