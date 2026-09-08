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
    int (*create)();
} Factory;

Factory* getFactory(int type) {
    static Factory factories[2];
    static int initialized = 0;
    if (!initialized) {
        factories[0].create = getInstance;
        factories[1].create = getInstance;
        initialized = 1;
    }
    return &factories[type];
}

int main() {
    srand(time(NULL));
    Factory* factory = getFactory(rand() % 2);
    Singleton* singleton = factory->create();
    printf("Random Value: %d\n", singleton->value);
    return 0;
}