#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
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

// Factory Design Pattern
typedef struct {
    void (*create)(void);
} Factory;

void createSingleton(void) {
    getInstance();
}

Factory* getFactory() {
    static Factory factory = {createSingleton};
    return &factory;
}

int main() {
    srand(time(NULL));
    Factory* factory = getFactory();
    factory->create();
    Singleton* singleton = getInstance();
    printf("Random Value: %d\n", singleton->value);
    return 0;
}