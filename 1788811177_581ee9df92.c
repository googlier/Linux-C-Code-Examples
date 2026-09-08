#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Factory Pattern
typedef struct {
    void (*create)(void);
} Factory;

void createSingleton(void) {
    Singleton* instance = getInstance();
    printf("Singleton value: %d\n", instance->value);
}

Factory factory = {createSingleton};

int main() {
    srand(time(0));
    factory.create();
    return 0;
}