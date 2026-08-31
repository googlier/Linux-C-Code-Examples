#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    void (*generate)(int*);
} Factory;

void generateRandomNumber(int* number) {
    *number = rand() % 100;
}

Factory* createFactory() {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    factory->generate = generateRandomNumber;
    return factory;
}

int main() {
    srand(time(0));

    // Singleton Pattern Usage
    Singleton* singletonInstance = getInstance();
    printf("Singleton Value: %d\n", singletonInstance->value);

    // Factory Pattern Usage
    Factory* factory = createFactory();
    int randomNumber;
    factory->generate(&randomNumber);
    printf("Random Number: %d\n", randomNumber);

    free(factory);
    return 0;
}