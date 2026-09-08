#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int (*generate)();
} Factory;

Factory* createFactory(int (*genFunc)()) {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->generate = genFunc;
    return factory;
}

int generateRandomNumber() {
    return rand() % 100;
}

int main() {
    srand(time(NULL));

    // Using Singleton Pattern
    Singleton* singletonInstance = getInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);

    // Using Factory Pattern
    Factory* factory = createFactory(generateRandomNumber);
    int randomNumber = factory->generate();
    printf("Random Number: %d\n", randomNumber);

    free(factory);
    return 0;
}