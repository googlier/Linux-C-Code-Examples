#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.value = rand() % 100; // Random value between 0 and 99
        initialized = 1;
    }

    return &instance;
}

int main() {
    srand(time(NULL));

    Singleton* instance1 = getInstance();
    Singleton* instance2 = getInstance();

    printf("Value from instance1: %d\n", instance1->value);
    printf("Value from instance2: %d\n", instance2->value);

    return 0;
}