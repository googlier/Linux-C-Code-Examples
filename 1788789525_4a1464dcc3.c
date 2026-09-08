#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Factory Pattern
typedef struct {
    int (*create)();
} Factory;

int createRandomNumber() {
    return rand() % 100;
}

Factory randomFactory = {createRandomNumber};

// Singleton Pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = 0;
    }
    return instance;
}

// Decorator Pattern
typedef struct {
    int (*originalFunction)();
    int additionalValue;
} Decorator;

int decoratedFunction(int (*originalFunction)(), int additionalValue) {
    int result = originalFunction();
    return result + additionalValue;
}

// Strategy Pattern
typedef struct {
    void (*execute)();
} Strategy;

void executeRandomNumber() {
    printf("Random Number: %d\n", rand() % 100);
}

Strategy randomStrategy = {executeRandomNumber};

int main() {
    srand(time(0));

    // Factory Pattern Usage
    int randomNumber = randomFactory.create();
    printf("Factory Pattern - Random Number: %d\n", randomNumber);

    // Singleton Pattern Usage
    int* singletonInstance = getInstance();
    *singletonInstance = *singletonInstance + 1;
    printf("Singleton Pattern - Instance Value: %d\n", *singletonInstance);

    // Decorator Pattern Usage
    Decorator decorator = {getInstance, 10};
    int decoratedValue = decoratedFunction(decorator.originalFunction, decorator.additionalValue);
    printf("Decorator Pattern - Decorated Value: %d\n", decoratedValue);

    // Strategy Pattern Usage
    randomStrategy.execute();

    return 0;
}