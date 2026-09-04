#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_VALUE 100

typedef struct {
    int value;
} Singleton;

Singleton* getSingletonInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.value = rand() % MAX_VALUE;
        initialized = 1;
    }

    return &instance;
}

int main() {
    srand(time(0));

    Singleton* instance = getSingletonInstance();
    printf("Random Value: %d\n", instance->value);

    return 0;
}