#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*increment)(void);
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

int increment() {
    Singleton* instance = getInstance();
    return ++(instance->value);
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        printf("Incremented value: %d\n", (*getInstance()->increment)());
    }

    return 0;
}