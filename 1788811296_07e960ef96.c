#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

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
    int (*generate)(void);
} Factory;

int randomValue(void) {
    return rand() % 100;
}

Factory* createFactory(void) {
    static Factory factory;
    factory.generate = randomValue;
    return &factory;
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Factory* factory = createFactory();
    for (int i = 0; i < SIZE; i++) {
        printf("Random Value %d: %d\n", i, factory->generate());
    }

    return 0;
}