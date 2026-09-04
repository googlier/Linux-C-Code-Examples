#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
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

// Factory design pattern
typedef struct {
    int (*create)()();
} Factory;

Factory* getFactory() {
    static Factory factory = {getInstance};
    return &factory;
}

int main() {
    srand(time(NULL));
    Factory* factory = getFactory();
    Singleton* instance = factory->create();
    printf("Singleton value: %d\n", instance->value);
    return 0;
}