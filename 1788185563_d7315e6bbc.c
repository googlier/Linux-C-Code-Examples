#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_VALUE 100

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % MAX_VALUE;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int (*generate)(void);
} Factory;

Factory* createFactory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->generate = getInstance;
    return factory;
}

int main() {
    srand(time(0));
    Factory* factory = createFactory();
    Singleton* instance = factory->generate();
    printf("Random Value: %d\n", instance->value);
    free(factory);
    return 0;
}